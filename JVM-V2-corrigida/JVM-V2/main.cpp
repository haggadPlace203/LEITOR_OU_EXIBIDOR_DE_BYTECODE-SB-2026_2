/*==================================================*/
/*  Informações sobre o desenvolvedor & assinatura  */
/*   Carlos Luan Silva Pereira - Eng. Mecatrônica   */
/*       Estudante da Universidade de Brasília      */
/*           Brasília - DF - 01/12/2026             */
/*==================================================*/

#ifdef _WIN32
#include <windows.h> // console em UTF-8 e thread com pilha grande
#else
#include <pthread.h> // thread com pilha grande
#endif
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "CARREGADOR.h"
#include "LIGADOR.h"
#include "METODOS.h"
#include "BYTECODE.h"

namespace {
// Executa o frame ate o fim do metodo. Excecoes Java sao desviadas para o catch
// correspondente; sem catch, o frame termina e a excecao segue para o chamador.
void executar_frame(VMContext& ctx) {
    typedef void (*Operacao)(VMContext&);
    static Operacao tabela[256];
    static bool pronta = false;
    if (!pronta) {
        const auto& mapa = get_instruction<VMContext>();
        for (int i = 0; i < 256; ++i) {
            auto it = mapa.find(static_cast<uint8_t>(i));
            tabela[i] = (it == mapa.end()) ? nullptr : it->second;
        }
        pronta = true;
    }

    while (ctx.pc < ctx.code.size() && !ctx.erro_execucao) {
        ctx.pc_instrucao = ctx.pc;
        uint8_t opcode = ctx.code[ctx.pc++];

        if (tabela[opcode] == nullptr) {
            std::cerr << "Erro: Opcode desconhecido 0x" << std::hex
                      << static_cast<int>(opcode) << std::dec
                      << " no PC=" << (ctx.pc - 1) << "\n";
            ctx.erro_execucao = true;
            break;
        }

        tabela[opcode](ctx);

        if (ctx.excecao != 0 && !tratar_excecao(ctx)) {
            break; // sem catch neste metodo: o chamador continua a propagacao
        }
    }
}

// Mensagem de excecao nao capturada, no formato do Java (inclui as causas)
void relatar_excecao_nao_capturada(VMContext& ctx, int32_t exc) {
    std::string texto = "Exception in thread \"main\" ";
    for (int nivel = 0; exc != 0 && nivel < 8; ++nivel) {
        std::u16string t;
        ctx.excecao = 0;
        ctx.erro_execucao = false;
        if (!texto_de_referencia(ctx, exc, t)) t = mutf8_para_utf16(nome_java(nome_classe_de(exc)));
        texto += utf16_para_utf8(t) + "\n";
        int32_t causa = obter_heap_objetos()[exc].causa;
        exc = (causa != exc) ? causa : 0;
        if (exc) texto += "Caused by: ";
    }
    std::cout.flush();
    std::cerr << texto;
}
} // namespace

int executar_jvm(int argc, char* argv[]) {

    std::string entrada_usuario;
    if (argc >= 2) {
        entrada_usuario = argv[1];
    } else {
        std::getline(std::cin, entrada_usuario);
    }

    // Parte 1: extrai e fixa o diretorio antes do .class e obtem o nome inicial
    std::string nome_classe_inicial;
    configurar_diretorio_e_classe_inicial(entrada_usuario, nome_classe_inicial);

    if (nome_classe_inicial.empty()) {
        std::cout << "Diretorio fixado: "
                  << (obter_diretorio_base_fixo().empty() ? "(atual)" : obter_diretorio_base_fixo()) << "\n";
        std::cout << "Digite o nome da classe para iniciar (ex: Garagem): ";
        std::getline(std::cin, entrada_usuario);
        nome_classe_inicial = normalizar_nome_cp(entrada_usuario);
    }

    if (nome_classe_inicial.empty()) {
        std::cerr << "Erro: Nome de classe invalido.\n";
        return 1;
    }

    // Parte 2: carrega a classe inicial sobre o diretorio fixo
    ClassFile* main_class = buscar_classe(nome_classe_inicial);
    if (main_class == nullptr) {
        return 1;
    }

    const MethodInfo* metodo_main = main_class->buscar_main();
    if (metodo_main == nullptr || !metodo_main->code_attr.has_code) {
        std::cerr << "Erro: Metodo 'public static void main(String[])' nao encontrado em "
                  << main_class->this_class_name << "\n";
        return 1;
    }

    VMContext ctx_main(
        metodo_main->code_attr.max_stack,
        metodo_main->code_attr.max_locals,
        0,
        metodo_main->code_attr.code,
        main_class
    );

    // Liga o despachante de frames para subchamadas, <init>, invokestatic e <clinit>
    ctx_main.dispatcher_frame = executar_frame;
    ctx_main.tabela_excecoes = &metodo_main->code_attr.exception_table;
    ctx_main.nome_metodo = "main";

    // String[] args: os argumentos da linha de comando depois do nome da classe
    int32_t args_ref = alocar_array_heap("java/lang/String", argc > 2 ? argc - 2 : 0, false);
    for (int i = 2; i < argc; ++i) {
        obter_heap_arrays()[args_ref].dados[static_cast<size_t>(i - 2)] = alocar_string(mutf8_para_utf16(argv[i]));
    }
    ctx_main.set_local(0, args_ref);

    int codigo = 0;
    try {
        // Executa <clinit> da classe principal e superclasses antes de iniciar o main
        garantir_classe_inicializada(ctx_main, main_class);
        if (!ctx_main.parar()) {
            executar_frame(ctx_main);
        }
    } catch (const SaidaJvm& saida) { // System.exit(n)
        std::cout.flush();
        return saida.codigo;
    }

    if (ctx_main.excecao != 0) {
        relatar_excecao_nao_capturada(ctx_main, ctx_main.excecao);
        codigo = 1;
    } else if (ctx_main.erro_execucao) {
        codigo = 1;
    }
    std::cout.flush();
    return codigo;
}

// Cada frame Java consome ~1 KB da pilha do C++ (a execucao e recursiva). A pilha
// padrao (1 MB no Windows) estouraria com ~1000 chamadas; por isso a JVM roda numa
// thread com 64 MB, o que comporta com folga o LIMITE_PROFUNDIDADE.
namespace {
const size_t TAMANHO_PILHA = 64u * 1024u * 1024u;
struct Argumentos { int argc; char** argv; int codigo; };
#ifdef _WIN32
DWORD WINAPI roda_thread(LPVOID p) {
    Argumentos* a = static_cast<Argumentos*>(p);
    a->codigo = executar_jvm(a->argc, a->argv);
    return 0;
}
#else
void* roda_thread(void* p) {
    Argumentos* a = static_cast<Argumentos*>(p);
    a->codigo = executar_jvm(a->argc, a->argv);
    return nullptr;
}
#endif
}

int main(int argc, char* argv[]) {
    Argumentos a = { argc, argv, 1 };
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    HANDLE h = CreateThread(nullptr, TAMANHO_PILHA, roda_thread, &a, 0, nullptr);
    if (h == nullptr) return executar_jvm(argc, argv);
    WaitForSingleObject(h, INFINITE);
    CloseHandle(h);
#else
    pthread_attr_t attr;
    pthread_t t;
    if (pthread_attr_init(&attr) != 0 || pthread_attr_setstacksize(&attr, TAMANHO_PILHA) != 0 ||
        pthread_create(&t, &attr, roda_thread, &a) != 0) {
        return executar_jvm(argc, argv);
    }
    pthread_join(t, nullptr);
#endif
    return a.codigo;
}

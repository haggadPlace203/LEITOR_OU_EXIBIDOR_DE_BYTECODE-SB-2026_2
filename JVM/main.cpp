/*==================================================*/
/*  Informações sobre o desenvolvedor & assinatura  */
/* Carlos Luan Silva Pereira,Luiz Fernando C. Soaris*/
/* Natalia Leal e Enzo Luz -  Eng. Mecatrônica      */
/*       Estudante da Universidade da Brasília      */
/*           Brasília - DF - 05/12/2026             */
/*==================================================*/

#include <windows.h>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <ctime>

#include "CARREGADOR.h"
#include "LIGADOR.h"
#include "METODOS.h"
#include "BYTECODE.h"

// Procura, na tabela de excecoes do metodo, um catch/finally que cubra a instrucao atual
static bool desviar_para_catch(VMContext& ctx) {
    const std::string tipo = obter_objeto(ctx.excecao)->classe_nome;
    for (const ExceptionTableEntry& e : ctx.metodo->code_attr.exception_table) {
        if (ctx.pc_instrucao < e.start_pc || ctx.pc_instrucao >= e.end_pc) continue;
        if (e.catch_type != 0 && !eh_subtipo(tipo, resolver_cp_string(ctx.classe->constant_pool, e.catch_type))) continue;
        ctx.topo_pilha = -1;
        ctx.push(ctx.excecao);
        ctx.excecao = 0;
        ctx.pc = e.handler_pc;
        return true;
    }
    return false;
}

static void anunciar_metodo(const VMContext& ctx) {
    if (saida_limpa()) return;
    std::cout << "==========METODO " << ctx.classe->this_class_name << "." << ctx.metodo->name
              << ctx.metodo->descriptor << " INICIADO===========\n";
}

static void rastrear(const VMContext& ctx, uint8_t opcode) {
    if (saida_limpa()) return;
    std::cout << " PC: 0x" << std::hex << std::uppercase << std::setw(4) << std::setfill('0') << ctx.pc_instrucao
              << " | Opcode: 0x" << std::setw(2) << std::setfill('0') << static_cast<int>(opcode)
              << std::dec << std::nouppercase << std::setfill(' ') << "\n"; // volta para decimal
}

// Laco de execucao. Os frames ficam em um vetor proprio (nao na pilha do C++),
// entao recursao profunda vira StackOverflowError em vez de derrubar o programa.
bool executar(std::unique_ptr<VMContext> inicial, int64_t& retorno, int32_t& excecao) {
    static size_t frames_ativos = 0;
    static size_t aninhamento = 0;
    excecao = 0;
    retorno = 0;
    if (aninhamento >= LIMITE_ANINHAMENTO || frames_ativos >= LIMITE_FRAMES) {
        excecao = nova_excecao("java/lang/StackOverflowError", "");
        return false;
    }

    const auto& tabela_opcodes = get_instruction<VMContext>();
    std::vector<std::unique_ptr<VMContext>> frames;
    anunciar_metodo(*inicial);
    frames.push_back(std::move(inicial));
    ++frames_ativos;
    ++aninhamento;

    bool ok = false;
    while (!frames.empty()) {
        VMContext& ctx = *frames.back();

        if (!ctx.erro_execucao && !ctx.excecao && ctx.pc < ctx.code.size()) {
            ctx.pc_instrucao = ctx.pc;
            uint8_t opcode = ctx.code[ctx.pc++];
            rastrear(ctx, opcode);

            auto it = tabela_opcodes.find(opcode);
            if (it == tabela_opcodes.end()) {
                std::cerr << "Erro: Opcode desconhecido 0x" << std::hex << static_cast<int>(opcode)
                          << std::dec << " no PC=" << ctx.pc_instrucao << "\n";
                ctx.erro_execucao = true;
                continue;
            }
            it->second(ctx);

            if (ctx.chamada) {
                if (frames_ativos >= LIMITE_FRAMES) {
                    ctx.chamada.reset();
                    ctx.lancar("java/lang/StackOverflowError");
                } else {
                    std::unique_ptr<VMContext> novo = std::move(ctx.chamada);
                    anunciar_metodo(*novo);
                    frames.push_back(std::move(novo));
                    ++frames_ativos;
                }
            }
            continue;
        }

        if (ctx.erro_execucao) break;

        if (ctx.excecao) {
            if (desviar_para_catch(ctx)) continue;
            int32_t pendente = ctx.excecao;
            frames.pop_back();
            --frames_ativos;
            if (frames.empty()) excecao = pendente;
            else frames.back()->excecao = pendente;
            continue;
        }

        // Metodo terminou normalmente: entrega o retorno ao chamador
        const std::string& desc = ctx.metodo->descriptor;
        const std::string tipo = desc.substr(desc.find(')') + 1);
        const int32_t high = ctx.retorno_high, low = ctx.retorno_low;
        frames.pop_back();
        --frames_ativos;
        if (frames.empty()) {
            retorno = dois_slots(tipo)
                          ? static_cast<int64_t>((static_cast<uint64_t>(static_cast<uint32_t>(high)) << 32) |
                                                 static_cast<uint32_t>(low))
                          : static_cast<int64_t>(low);
            ok = true;
        } else if (tipo != "V") {
            if (dois_slots(tipo)) frames.back()->push(high);
            frames.back()->push(low);
        }
    }

    frames_ativos -= frames.size();
    --aninhamento;
    return ok;
}

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    std::srand(static_cast<unsigned>(std::time(nullptr))); // Math.random

    std::string entrada_usuario;
    std::string argumento_classe;
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "--limpo") saida_limpa() = true;
        else argumento_classe = argv[i];
    }
    if (!argumento_classe.empty()) {
        entrada_usuario = argumento_classe;
    } else {
        //std::cout << "Digite o caminho ou nome da classe (ex: Garagem ou C:\\Teste\\Garagem.class): ";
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

    // Parte 2: trabalha apenas com nomes da classe / Constant Pool sobre o diretorio fixo
    ClassFile* main_class = buscar_classe(nome_classe_inicial);
    if (main_class == nullptr) {
        return 1;
    }
    ajustar_raiz_pacotes(main_class);
    //exibir_info_classe(main_class);

    if (!saida_limpa()) {
        std::cout << "==========CONSTANT POOL===========\n";
        std::cout << " CP[#XXX] = TAG   IDX1   IDX2  REFKD   BYVAL        LBVAL         UTF8 \n";
        for (int m = 0; m < static_cast<int>(main_class->constant_pool.size()); m++) {
            std::cout << std::dec << " CP[#" << std::setw(3) << std::setfill('0') << m << "] = "
              << "0x" << std::hex << std::uppercase 
              << std::setw(2) << std::setfill('0') << (int)main_class->constant_pool[m].tag << " "
              << "0x" << std::setw(4) << std::setfill('0') << main_class->constant_pool[m].index1 << " "
              << "0x" << std::setw(4) << std::setfill('0') << main_class->constant_pool[m].index2 << " "
              << "0x" << std::setw(2) << std::setfill('0') << (int)main_class->constant_pool[m].ref_kind << " "
              << "0x" << std::setw(8) << std::setfill('0') << main_class->constant_pool[m].bytes_val << " "
              << "0x" << std::setw(16) << std::setfill('0') << main_class->constant_pool[m].long_bytes_val << " "
              << std::dec << '"' << main_class->constant_pool[m].utf8_str << '"'
              << "\n";
        }
        std::cout << std::nouppercase << std::setfill(' ');
    }

    const MethodInfo* metodo_main = main_class->buscar_main();
    if (metodo_main == nullptr || !metodo_main->code_attr.has_code) {
        std::cerr << "Erro: Metodo 'public static void main(String[])' nao encontrado em "
                  << main_class->this_class_name << "\n";
        return 1;
    }

    try {
        int64_t retorno = 0;
        int32_t excecao = 0;
        VMContext externo(main_class, metodo_main);
        bool ok = inicializar_classe(&externo, main_class);
        if (ok) {
            std::unique_ptr<VMContext> ctx_main(new VMContext(main_class, metodo_main));
            ctx_main->set_local(0, alocar_array("[Ljava/lang/String;", 0));
            ok = executar(std::move(ctx_main), retorno, excecao);
        } else {
            excecao = externo.excecao;
        }

        if (!ok && excecao) {
            std::cerr << "Exception in thread \"main\" " << para_utf8(texto_de(externo, excecao)) << "\n";
        }
        std::cout.flush();
        return ok ? 0 : 1;
    } catch (const std::bad_alloc&) {
        std::cerr << "Exception in thread \"main\" java.lang.OutOfMemoryError\n";
        return 1;
    }
}

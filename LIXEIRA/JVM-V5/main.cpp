/*==================================================*/
/*  Informações sobre o desenvolvedor & assinatura  */
/*   Carlos Luan Silva Pereira - Eng. Mecatrônica   */
/*       Estudante da Universidade de Brasília      */
/*           Brasília - DF - 01/12/2026             */
/*==================================================*/

#include <windows.h>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

#include "CARREGADOR.h"
#include "LIGADOR.h"
#include "METODOS.h"
#include "BYTECODE.h"

namespace {
void executar_frame(VMContext& ctx) {
    const auto& tabela_opcodes = get_instruction<VMContext>();
    std::cout << "==========METODO " << ctx.dispatcher_frame << " INICIADO===========\n";
    
    while (ctx.pc < ctx.code.size() && !ctx.erro_execucao) {
        uint8_t opcode = ctx.code[ctx.pc++];
        
        // Print do PC (antes do incremento) e do Opcode em hexadecimal
        /*std::cout << "PC: " << std::dec << std::setw(4) << std::setfill('0') << (ctx.pc - 1)
                  << " | Opcode: 0x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0') 
                  << static_cast<int>(opcode) << std::dec << " | PILHA = [";
        for (int m = 0; m < static_cast<int>(ctx.pilha.size()); m++) {
            std::cout << ctx.pilha[m] << " ";
        }
        std::cout << "] | LOCAIS = [";
        for (int m = 0; m < static_cast<int>(ctx.locais.size()); m++) {
            std::cout << ctx.locais[m] << " ";
        }
        std::cout << "] | TOPO = " << ctx.topo_pilha;
        std::cout << "\n";*/

        std::cout << " PC: 0x" << std::hex << std::uppercase << std::setw(4) << std::setfill('0') << (ctx.pc - 1)
          << " | Opcode: 0x" << std::setw(2) << std::setfill('0') << static_cast<int>(opcode) 
          << "\n";//" | PILHA = [";

        /*for (size_t m = 0; m < ctx.pilha.size(); m++) {
            std::cout << "0x" << std::setw(8) << std::setfill('0') << static_cast<uint32_t>(ctx.pilha[m])
                    << (m + 1 < ctx.pilha.size() ? ", " : "");
        }

        std::cout << "] | LOCAIS = [";

        for (size_t m = 0; m < ctx.locais.size(); m++) {
            std::cout << "0x" << std::setw(8) << std::setfill('0') << static_cast<uint32_t>(ctx.locais[m])
                    << (m + 1 < ctx.locais.size() ? ", " : "");
        }

        std::cout << "] | TOPO = " << std::dec << ctx.topo_pilha << "\n";*/


        

        auto it = tabela_opcodes.find(opcode);
        if (it == tabela_opcodes.end()) {
            std::cerr << "Erro: Opcode desconhecido 0x" << std::hex 
                      << static_cast<int>(opcode) << std::dec 
                      << " no PC=" << (ctx.pc - 1) << "\n";
            ctx.erro_execucao = true;
            break;
        }
        
        it->second(ctx);
    }
}
} // namespace

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::string entrada_usuario;
    if (argc >= 2) {
        entrada_usuario = argv[1];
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
    //exibir_info_classe(main_class);
    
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
    ctx_main.set_local(0, 1);
    ctx_main.dispatcher_frame = executar_frame;

    executar_frame(ctx_main);

    return ctx_main.erro_execucao ? 1 : 0;
}
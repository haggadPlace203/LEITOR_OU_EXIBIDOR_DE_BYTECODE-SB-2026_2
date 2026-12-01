/*==================================================*/
/*  Informações sobre o desenvolvedor & assinatura  */
/*   Carlos Luan Silva Pereira - Eng. Mecatrônica   */
/*       Estudante da Universidade de Brasília      */
/*           Brasília - DF - 19/11/2026             */
/*==================================================*/

#include <windows.h>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "CARREGADOR.h"
#include "BYTECODE.h"
#include "METODOS.h"
#include "LIGADOR.h"

#include <unordered_map>
#include <memory> // Necessário para std::unique_ptr

int main(int argc, char* argv[]) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // 1. Entrada do caminho do .class (via argumento no terminal ou digitado)
    std::string class_route;
    if (argc >= 2) {
        class_route = argv[1];
    } else {
        std::cout << "Digite o caminho do arquivo .class (ex: JAVA/TA1.class): ";
        std::getline(std::cin, class_route);
    }

    if (class_route.empty()) {
        std::cerr << "Erro: Caminho do arquivo .class vazio.\n";
        return 1;
    }

    // 1. Vetor de strings com os caminhos dos arquivos .class
    std::vector<std::string> caminhos_classes = {
        class_route,
        "Veiculo",
        "Carro",
        "Moto",
        "Caminhao"
    };

    for(const std::string& caminho : caminhos_classes){
        std::string nome_classe = std::string("JAVA/CPX/") + caminho;
        ClassFile* main_class = obter_ou_carregar_classe(nome_classe);
        if (!main_class) return 1;
    }

    return 0;
}
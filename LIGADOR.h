#ifndef LIGADOR_H
#define LIGADOR_H

#include <iostream>
#include <string>
#include <unordered_map>
#include <memory>

// Substitua pelo nome exato do seu header onde 'ClassFile' e 'carregar_classe' estão declarados
#include "CARREGADOR.h" 

// Retorna a referência única da Method Area / HEAP (compatível com C++11)
inline std::unordered_map<std::string, std::unique_ptr<ClassFile>>& obter_heap_classes() {
    static std::unordered_map<std::string, std::unique_ptr<ClassFile>> HEAP;
    return HEAP;
}

inline ClassFile* obter_ou_carregar_classe(const std::string& nome_classe) {
    auto& HEAP = obter_heap_classes();

    // 1. Verifica se a classe já está carregada na memória
    auto it = HEAP.find(nome_classe);
    if (it != HEAP.end()) {
        return it->second.get(); // Já existe: retorna o ponteiro imediatamente
    }

    // 2. Não está carregada: monta o caminho e carrega do disco
    // (Caso nome_classe já venha terminado em ".class", evita duplicar a extensão)
    std::string caminho = nome_classe;
    if (caminho.size() < 6 || caminho.substr(caminho.size() - 6) != ".class") {
        caminho += ".class";
    }

    ClassFile classe = carregar_classe(caminho);

    if (!classe.carregado) {
        std::cerr << "Erro ao carregar sob demanda: " << caminho << "\n";
        return nullptr;
    }

    std::cout << "========================================\n";
    std::cout << "Classe carregada: " << classe.this_class_name << "\n";
    std::cout << "Superclasse:      " << classe.super_class_name << "\n";
    std::cout << "Versao Java:      " << (classe.major_version - 44) << "\n";
    std::cout << "Entradas CP:      " << (classe.constant_pool_count - 1) << "\n";
    std::cout << "Metodos:          " << classe.methods.size() << "\n";
    std::cout << "========================================\n";

    // 3. Aloca o objeto na memória dinâmica e guarda no mapa
    std::unique_ptr<ClassFile> ptr(new ClassFile(std::move(classe)));
    ClassFile* ponteiro_retorno = ptr.get();

    HEAP[classe.this_class_name] = std::move(ptr);

    return ponteiro_retorno;
}

#endif // LIGADOR_H

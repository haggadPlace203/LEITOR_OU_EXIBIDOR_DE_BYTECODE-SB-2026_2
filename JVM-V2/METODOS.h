/*==================================================*/
/*  Informações sobre o desenvolvedor & assinatura  */
/*   Carlos Luan Silva Pereira - Eng. Mecatrônica   */
/*       Estudante da Universidade de Brasília      */
/*           Brasília - DF - 01/12/2026             */
/*==================================================*/

#ifndef METODOS_H
#define METODOS_H

#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct ObjetoInstancia {
    const ClassFile* classe = nullptr;
    // Mapeia "nome_campo:descritor" -> valor (para 64 bits usa chave + "_low")
    std::unordered_map<std::string, int32_t> campos;
};

struct ArrayInstancia {
    std::string tipo;
    std::vector<int32_t> dados;    // 1 slot por elemento (int, float, ref, byte, char, short)
    std::vector<uint64_t> dados64; // 1 entrada de 64 bits por elemento (long, double)
    bool is_64 = false;
};

inline std::unordered_map<int32_t, ObjetoInstancia>& obter_heap_objetos() {
    static std::unordered_map<int32_t, ObjetoInstancia> heap_objetos;
    return heap_objetos;
}

inline int32_t alocar_objeto_heap(const ClassFile* classe) {
    static int32_t proximo_id = 1; // 0 é reservado para null
    int32_t id = proximo_id++;
    ObjetoInstancia inst;
    inst.classe = classe;
    obter_heap_objetos()[id] = std::move(inst);
    return id;
}

inline std::unordered_map<int32_t, ArrayInstancia>& obter_heap_arrays() {
    static std::unordered_map<int32_t, ArrayInstancia> heap_arrays;
    return heap_arrays;
}

inline std::unordered_map<int32_t, std::string>& obter_heap_strings() {
    static std::unordered_map<int32_t, std::string> heap_strings;
    return heap_strings;
}

inline int32_t alocar_array_heap(const std::string& tipo, int32_t tamanho, bool is_64 = false) {
    static int32_t proximo_array_id = 100000; // Faixa separada de objetos para facilitar debug
    int32_t id = proximo_array_id++;
    ArrayInstancia arr;
    arr.tipo = tipo;
    arr.is_64 = is_64;
    if (is_64) {
        arr.dados64.resize(static_cast<size_t>(tamanho), 0ULL);
    } else {
        arr.dados.resize(static_cast<size_t>(tamanho), 0);
    }
    obter_heap_arrays()[id] = std::move(arr);
    return id;
}

struct VMContext {
    // 1. PILHA DE OPERANDOS: tamanho máximo N
    std::vector<int32_t> pilha;
    int32_t topo_pilha;

    // 2. VARIÁVEIS LOCAIS: tamanho máximo N
    std::vector<int32_t> locais;

    // 3. VARIÁVEIS TEMPORÁRIAS: tamanho máximo N
    std::vector<int32_t> temporarias;

    // 4. CONTROLE DO MÉTODO: Program Counter (pc) e o atributo 'code'
    uint32_t pc;
    const std::vector<uint8_t>& code;
    const ClassFile* classe;
    bool erro_execucao;

    int32_t retorno_high = 0;
    int32_t retorno_low = 0;
    bool possui_retorno = false;
    void (*dispatcher_frame)(VMContext&) = nullptr;

    VMContext(size_t max_stack, size_t max_locals, size_t max_temps, const std::vector<uint8_t>& atributo_code, const ClassFile* classe_carregada = nullptr)
        : pilha(max_stack, INT32_C(0)),
          topo_pilha(-1),
          locais(max_locals, INT32_C(0)),
          temporarias(max_temps, INT32_C(0)),
          pc(0),
          code(atributo_code),
          classe(classe_carregada),
          erro_execucao(false) {}

    void push(int32_t val) {
        if (static_cast<size_t>(topo_pilha + 1) < pilha.size()) {
            pilha[++topo_pilha] = val;
        } else {
            erro_execucao = true;
            std::cerr << "Erro: Stack overflow em VMContext (pc=" << pc << ").\n";
        }
    }

    int32_t pop() {
        if (topo_pilha >= 0) {
            return pilha[topo_pilha--];
        }
        erro_execucao = true;
        std::cerr << "Erro: Stack underflow em VMContext (pc=" << pc << ").\n";
        return INT32_C(0);
    }

    int32_t top() const {
        return (topo_pilha >= 0) ? pilha[topo_pilha] : INT32_C(0);
    }

    size_t size() const {
        return (topo_pilha >= 0) ? static_cast<size_t>(topo_pilha + 1) : 0;
    }

    bool empty() const {
        return topo_pilha < 0;
    }

    void set_local(size_t idx, int32_t val) {
        if (idx < locais.size()) {
            locais[idx] = val;
        } else {
            erro_execucao = true;
            std::cerr << "Aviso: Escrita ignorada em variavel local fora do limite (" << idx << ").\n";
        }
    }

    int32_t get_local(size_t idx) const {
        if (idx < locais.size()) {
            return locais[idx];
        }
        std::cerr << "Erro: Leitura fora dos limites em locais[" << idx << "].\n";
        return INT32_C(0);
    }
};

#endif
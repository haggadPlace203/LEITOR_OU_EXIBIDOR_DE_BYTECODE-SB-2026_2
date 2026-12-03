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
#include <unordered_set>
#include <vector>

#include "CARREGADOR.h"
#include "FORMATO.h"

struct ObjetoInstancia {
    const ClassFile* classe = nullptr;   // classe do usuario (nullptr se for da API)
    std::string nome_classe;             // nome interno, ex.: "java/lang/Object" ou "pacote/Nome"
    int32_t mensagem = 0;                // Throwable: referencia da String de getMessage() (0 = null)
    int32_t causa = 0;                   // Throwable: getCause()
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

// Todas as referencias (objetos, arrays e strings) saem do mesmo contador:
// assim um numero identifica um unico objeto e nunca e confundido com outro tipo.
inline int32_t proxima_referencia() {
    static int32_t proximo_id = 1; // 0 e reservado para null
    return proximo_id++;
}

inline int32_t alocar_objeto_heap(const ClassFile* classe, const std::string& nome = std::string()) {
    int32_t id = proxima_referencia();
    ObjetoInstancia inst;
    inst.classe = classe;
    inst.nome_classe = classe ? classe->this_class_name : nome;
    obter_heap_objetos()[id] = std::move(inst);
    return id;
}

inline std::unordered_map<int32_t, ArrayInstancia>& obter_heap_arrays() {
    static std::unordered_map<int32_t, ArrayInstancia> heap_arrays;
    return heap_arrays;
}

// String e StringBuilder/StringBuffer: texto em UTF-16, como no Java
inline std::unordered_map<int32_t, std::u16string>& obter_heap_strings() {
    static std::unordered_map<int32_t, std::u16string> heap_strings;
    return heap_strings;
}

// Ids que sao StringBuilder/StringBuffer (os demais em heap_strings sao String)
inline std::unordered_set<int32_t>& obter_ids_builder() {
    static std::unordered_set<int32_t> ids;
    return ids;
}

inline int32_t alocar_string(const std::u16string& texto) {
    int32_t id = proxima_referencia();
    obter_heap_strings()[id] = texto;
    return id;
}

inline int32_t alocar_builder(const std::u16string& texto = std::u16string()) {
    int32_t id = alocar_string(texto);
    obter_ids_builder().insert(id);
    return id;
}

// String literal (ldc): a mesma sequencia de caracteres devolve sempre a mesma referencia
inline int32_t internar_string(const std::u16string& texto) {
    static std::unordered_map<std::u16string, int32_t> internadas;
    auto it = internadas.find(texto);
    if (it != internadas.end()) return it->second;
    int32_t id = alocar_string(texto);
    internadas[texto] = id;
    return id;
}

inline bool e_string(int32_t ref) {
    return obter_heap_strings().count(ref) != 0 && obter_ids_builder().count(ref) == 0;
}

inline bool e_builder(int32_t ref) { return obter_ids_builder().count(ref) != 0; }

inline int32_t alocar_array_heap(const std::string& tipo, int32_t tamanho, bool is_64 = false) {
    int32_t id = proxima_referencia();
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
    bool erro_execucao;                 // erro da propria JVM (bytecode invalido, recurso nao suportado)

    int32_t excecao = 0;                // excecao Java em andamento (referencia; 0 = nenhuma)
    uint32_t pc_instrucao = 0;          // endereco da instrucao em execucao (para a tabela de excecoes)
    int profundidade = 0;               // quantidade de frames abaixo deste
    const std::vector<ExceptionTableEntry>* tabela_excecoes = nullptr;
    std::string nome_metodo;            // para mensagens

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

    // true se a execucao deve parar de seguir o fluxo normal
    bool parar() const { return erro_execucao || excecao != 0; }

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
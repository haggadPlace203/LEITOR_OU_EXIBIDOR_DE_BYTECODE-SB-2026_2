/*==================================================*/
/*  Informações sobre o desenvolvedor & assinatura  */
/*   Carlos Luan Silva Pereira - Eng. Mecatrônica   */
/*       Estudante da Universidade de Brasília      */
/*           Brasília - DF - 28/11/2026             */
/*==================================================*/

#ifndef METODOS_H
#define METODOS_H

#include <vector>
#include <stdint.h>
#include <unordered_map>
#include <string>

inline std::unordered_map<int32_t, std::string>& obter_buffers_stringbuilder() {
    static std::unordered_map<int32_t, std::string> buffers;
    return buffers;
}

struct ObjetoInstancia {
    const ClassFile* classe = nullptr;
    // Mapeia "nome_campo:descritor" -> valor (para 64 bits usa chave + "_low")
    std::unordered_map<std::string, int32_t> campos;
};

inline std::unordered_map<int32_t, ObjetoInstancia>& obter_heap_objetos() {
    static std::unordered_map<int32_t, ObjetoInstancia> heap_objetos;
    return heap_objetos;
}

struct SlotClasse256 {
    ClassFile* classe = nullptr;
    int32_t contador = 0; // Usado no índice 255 para armazenar quantos objetos foram alocados
};

inline SlotClasse256* obter_vetor_classes_256() {
    static SlotClasse256 vetor[256];
    return vetor;
}

inline int32_t alocar_classe_vetor_256(ClassFile* classe, bool& erro) {
    SlotClasse256* vetor = obter_vetor_classes_256();
    int32_t qtd_alocada = vetor[255].contador;

    // Índice 0 reservado para null; índices 1..254 para objetos; índice 255 é o contador
    if (qtd_alocada < 0 || qtd_alocada >= 254) {
        std::cerr << "Erro: limite do vetor de 256 posicoes atingido em 0xBB (contador="
                  << qtd_alocada << ").\n";
        erro = true;
        return -1;
    }

    int32_t indice_alocado = qtd_alocada + 1; // 1, 2, 3... (nunca 0, evitando colisão com null)
    vetor[indice_alocado].classe = classe;
    vetor[indice_alocado].contador = indice_alocado;
    vetor[255].contador = qtd_alocada + 1;

    return indice_alocado;
}


struct VMContext {
    // 1. PILHA DE OPERANDOS: tamanho máximo N
    std::vector<int32_t> pilha;
    int32_t topo_pilha;

    // 2. VARIÁVEIS LOCAIS: tamanho máximo N
    std::vector<int32_t> locais;

    // 3. VARIÁVEIS TEMPORÁRIAS: tamanho máximo N
    std::vector<int32_t> temporarias;

    // 4. CONTROLE DO MÉTODO: Program Counter (pc) e o atributo 'code' vindo do main
    uint32_t pc;
    const std::vector<uint8_t>& code;
    const ClassFile* classe;
    bool erro_execucao;

    int32_t retorno_high = 0;
    int32_t retorno_low = 0;
    bool possui_retorno = false;
    void (*dispatcher_frame)(VMContext&) = nullptr;

    // Construtor: Permite criar o frame passando os limites N e o atributo 'code' diretamente do main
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
        }else{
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
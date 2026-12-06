/*==================================================*/
/*  Informações sobre o desenvolvedor & assinatura  */
/*   Carlos Luan Silva Pereira - Eng. Mecatrônica   */
/*       Estudante da Universidade de Brasília      */
/*           Brasília - DF - 28/11/2026             */
/*==================================================*/

#ifndef METODOS_H
#define METODOS_H

#include <cstdint>
#include <iostream>
#include <memory>
#include <new>
#include <string>
#include <unordered_map>
#include <vector>

#include "CARREGADOR.h"
#include "LIGADOR.h"

/*==================================================*/
/*                      LIMITES                     */
/*==================================================*/
const size_t LIMITE_FRAMES = 10000;       // acima disso: StackOverflowError
const size_t LIMITE_ANINHAMENTO = 200;    // toString()/<clinit> chamados de dentro de uma instrucao
const size_t LIMITE_OBJETOS = 5000000;    // acima disso: OutOfMemoryError
const size_t LIMITE_ELEMENTOS = 20000000; // soma dos elementos de todos os arrays

/*==================================================*/
/*   TEXTO: o Java usa UTF-16, o arquivo usa UTF-8  */
/*==================================================*/
inline std::u16string de_utf8(const std::string& s) {
    std::u16string r;
    for (size_t i = 0; i < s.size();) {
        uint8_t c = static_cast<uint8_t>(s[i]);
        if (c < 0x80) {
            r += static_cast<char16_t>(c);
            i += 1;
        } else if ((c & 0xE0) == 0xC0 && i + 1 < s.size()) {
            r += static_cast<char16_t>(((c & 0x1F) << 6) | (s[i + 1] & 0x3F));
            i += 2;
        } else if (i + 2 < s.size()) {
            r += static_cast<char16_t>(((c & 0x0F) << 12) | ((s[i + 1] & 0x3F) << 6) | (s[i + 2] & 0x3F));
            i += 3;
        } else {
            break;
        }
    }
    return r;
}

inline std::string para_utf8(const std::u16string& s) {
    std::string r;
    for (size_t i = 0; i < s.size(); ++i) {
        uint32_t c = s[i];
        if (c >= 0xD800 && c <= 0xDBFF && i + 1 < s.size() && s[i + 1] >= 0xDC00 && s[i + 1] <= 0xDFFF) {
            c = 0x10000 + ((c - 0xD800) << 10) + (s[++i] - 0xDC00);
        } else if (c >= 0xD800 && c <= 0xDFFF) {
            c = '?';
        }
        if (c < 0x80) {
            r += static_cast<char>(c);
        } else if (c < 0x800) {
            r += static_cast<char>(0xC0 | (c >> 6));
            r += static_cast<char>(0x80 | (c & 0x3F));
        } else if (c < 0x10000) {
            r += static_cast<char>(0xE0 | (c >> 12));
            r += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
            r += static_cast<char>(0x80 | (c & 0x3F));
        } else {
            r += static_cast<char>(0xF0 | (c >> 18));
            r += static_cast<char>(0x80 | ((c >> 12) & 0x3F));
            r += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
            r += static_cast<char>(0x80 | (c & 0x3F));
        }
    }
    return r;
}

/*==================================================*/
/*   HEAP UNICA: objetos, arrays, textos e erros    */
/*   Uma referencia e o indice no vetor (0 = null)  */
/*==================================================*/
struct ObjetoHeap {
    std::string classe_nome;             // "Pessoa", "java/lang/String", "[I"...
    const ClassFile* classe = nullptr;   // nulo para classes nativas e arrays
    std::unordered_map<std::string, int64_t> campos; // "ClasseDona.campo" -> valor
    std::vector<int64_t> elementos;      // arrays
    std::u16string texto;                // String e StringBuilder
    int64_t valor = 0;                   // Integer, Long, Double...
    int32_t mensagem = 0;                // Throwable: String da mensagem
    int32_t causa = 0;                   // Throwable: causa
};

inline std::vector<std::unique_ptr<ObjetoHeap>>& obter_heap_objetos() {
    static std::vector<std::unique_ptr<ObjetoHeap>> heap(1); // posicao 0 = null
    return heap;
}

inline ObjetoHeap* obter_objeto(int32_t ref) {
    auto& heap = obter_heap_objetos();
    if (ref <= 0 || static_cast<size_t>(ref) >= heap.size()) return nullptr;
    return heap[static_cast<size_t>(ref)].get();
}

inline int32_t alocar_objeto(const std::string& classe_nome, const ClassFile* classe = nullptr) {
    auto& heap = obter_heap_objetos();
    if (heap.size() >= LIMITE_OBJETOS) throw std::bad_alloc();
    std::unique_ptr<ObjetoHeap> o(new ObjetoHeap());
    o->classe_nome = classe_nome;
    o->classe = classe;
    heap.push_back(std::move(o));
    return static_cast<int32_t>(heap.size() - 1);
}

inline int32_t alocar_array(const std::string& tipo, int32_t tamanho) {
    static size_t total = 0;
    total += static_cast<size_t>(tamanho);
    if (total > LIMITE_ELEMENTOS) throw std::bad_alloc();
    int32_t ref = alocar_objeto(tipo);
    obter_objeto(ref)->elementos.assign(static_cast<size_t>(tamanho), 0);
    return ref;
}

inline int32_t nova_string(const std::u16string& texto) {
    int32_t ref = alocar_objeto("java/lang/String");
    obter_objeto(ref)->texto = texto;
    return ref;
}

// Literais iguais ("abc" == "abc") compartilham a mesma referencia, como no Java
inline int32_t string_literal(const std::u16string& texto) {
    static std::unordered_map<std::u16string, int32_t> tabela;
    auto it = tabela.find(texto);
    if (it != tabela.end()) return it->second;
    int32_t ref = nova_string(texto);
    tabela[texto] = ref;
    return ref;
}

inline int32_t nova_excecao(const std::string& classe, const std::string& mensagem) {
    int32_t ref = alocar_objeto(classe);
    if (!mensagem.empty()) {
        int32_t msg = nova_string(de_utf8(mensagem));
        obter_objeto(ref)->mensagem = msg;
    }
    return ref;
}

/*==================================================*/
/*                  FRAME (VMContext)               */
/*==================================================*/
struct VMContext {
    std::vector<int32_t> pilha;  // pilha de operandos (long/double: high, depois low)
    int32_t topo_pilha;
    std::vector<int32_t> locais; // variaveis locais

    uint32_t pc;
    uint32_t pc_instrucao;       // inicio da instrucao atual (usado pela tabela de excecoes)
    const std::vector<uint8_t>& code;
    const ClassFile* classe;
    const MethodInfo* metodo;
    bool erro_execucao;          // erro interno do interpretador
    int32_t excecao;             // excecao Java pendente (0 = nenhuma)

    int32_t retorno_high = 0;
    int32_t retorno_low = 0;
    std::unique_ptr<VMContext> chamada; // metodo que a instrucao atual pediu para executar

    VMContext(const ClassFile* classe_dona, const MethodInfo* m)
        : pilha(m->code_attr.max_stack + 1u, INT32_C(0)), // +1: espaco para a excecao no catch
          topo_pilha(-1),
          locais(m->code_attr.max_locals, INT32_C(0)),
          pc(0),
          pc_instrucao(0),
          code(m->code_attr.code),
          classe(classe_dona),
          metodo(m),
          erro_execucao(false),
          excecao(0) {}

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

    void push2(int64_t val) {
        uint64_t u = static_cast<uint64_t>(val);
        push(static_cast<int32_t>(static_cast<uint32_t>(u >> 32)));
        push(static_cast<int32_t>(static_cast<uint32_t>(u)));
    }

    int64_t pop2valor() {
        uint32_t low = static_cast<uint32_t>(pop());
        uint32_t high = static_cast<uint32_t>(pop());
        return static_cast<int64_t>((static_cast<uint64_t>(high) << 32) | low);
    }

    int32_t top() const { return (topo_pilha >= 0) ? pilha[topo_pilha] : INT32_C(0); }
    size_t size() const { return (topo_pilha >= 0) ? static_cast<size_t>(topo_pilha + 1) : 0; }
    bool empty() const { return topo_pilha < 0; }

    void set_local(size_t idx, int32_t val) {
        if (idx < locais.size()) {
            locais[idx] = val;
        } else {
            erro_execucao = true;
            std::cerr << "Erro: Escrita em variavel local fora do limite (" << idx << ").\n";
        }
    }

    int32_t get_local(size_t idx) const {
        if (idx < locais.size()) return locais[idx];
        std::cerr << "Erro: Leitura fora dos limites em locais[" << idx << "].\n";
        return INT32_C(0);
    }

    void lancar(const std::string& classe_exc, const std::string& mensagem = std::string()) {
        excecao = nova_excecao(classe_exc, mensagem);
    }
};

// Definida em main.cpp: executa um frame (e tudo que ele chamar) ate terminar.
// Retorna false se saiu por excecao (em 'excecao') ou erro interno (excecao == 0).
bool executar(std::unique_ptr<VMContext> inicial, int64_t& retorno, int32_t& excecao);

/*==================================================*/
/*              HIERARQUIA DE CLASSES               */
/*==================================================*/

// Classes do Java implementadas dentro do interpretador: nome -> superclasse
inline const std::unordered_map<std::string, std::string>& classes_nativas() {
    static const std::unordered_map<std::string, std::string> tabela = [] {
        std::unordered_map<std::string, std::string> t;
        const char* pares[][2] = {
            {"Object", ""}, {"String", "Object"}, {"StringBuilder", "Object"}, {"StringBuffer", "Object"},
            {"Math", "Object"}, {"StrictMath", "Object"}, {"System", "Object"}, {"Class", "Object"},
            {"Enum", "Object"}, {"Number", "Object"}, {"Integer", "Number"}, {"Long", "Number"},
            {"Double", "Number"}, {"Float", "Number"}, {"Byte", "Number"}, {"Short", "Number"},
            {"Boolean", "Object"}, {"Character", "Object"},
            {"Throwable", "Object"}, {"Exception", "Throwable"}, {"Error", "Throwable"},
            {"RuntimeException", "Exception"}, {"ArithmeticException", "RuntimeException"},
            {"NullPointerException", "RuntimeException"}, {"ClassCastException", "RuntimeException"},
            {"IndexOutOfBoundsException", "RuntimeException"},
            {"ArrayIndexOutOfBoundsException", "IndexOutOfBoundsException"},
            {"StringIndexOutOfBoundsException", "IndexOutOfBoundsException"},
            {"NegativeArraySizeException", "RuntimeException"}, {"ArrayStoreException", "RuntimeException"},
            {"IllegalArgumentException", "RuntimeException"}, {"NumberFormatException", "IllegalArgumentException"},
            {"IllegalStateException", "RuntimeException"}, {"UnsupportedOperationException", "RuntimeException"},
            {"ReflectiveOperationException", "Exception"}, {"ClassNotFoundException", "ReflectiveOperationException"},
            {"CloneNotSupportedException", "Exception"}, {"InterruptedException", "Exception"},
            {"VirtualMachineError", "Error"}, {"StackOverflowError", "VirtualMachineError"},
            {"OutOfMemoryError", "VirtualMachineError"}, {"LinkageError", "Error"},
            {"IncompatibleClassChangeError", "LinkageError"}, {"NoSuchMethodError", "IncompatibleClassChangeError"},
            {"NoSuchFieldError", "IncompatibleClassChangeError"}, {"AbstractMethodError", "IncompatibleClassChangeError"},
            {"NoClassDefFoundError", "LinkageError"}, {"UnsatisfiedLinkError", "LinkageError"},
            {"ExceptionInInitializerError", "LinkageError"}, {"AssertionError", "Error"}};
        for (const auto& p : pares) {
            std::string super = p[1];
            t[std::string("java/lang/") + p[0]] = super.empty() ? std::string() : "java/lang/" + super;
        }
        t["java/io/PrintStream"] = "java/lang/Object";
        t["java/util/Objects"] = "java/lang/Object"; // o javac gera Objects.requireNonNull
        t["java/io/IOException"] = "java/lang/Exception";
        t["java/io/FileNotFoundException"] = "java/io/IOException";
        return t;
    }();
    return tabela;
}

inline bool classe_nativa(const std::string& nome) { return classes_nativas().count(nome) != 0; }

// Classe com arquivo .class (do usuario ou da pasta java/). Nulo se for nativa ou nao existir.
inline const ClassFile* classe_usuario(const std::string& nome) {
    if (nome.empty() || nome == "none" || nome[0] == '[' || classe_nativa(nome)) return nullptr;
    if (!classe_disponivel(nome)) return nullptr;
    return buscar_classe(nome);
}

inline std::string superclasse_de(const std::string& nome) {
    auto it = classes_nativas().find(nome);
    if (it != classes_nativas().end()) return it->second;
    const ClassFile* c = classe_usuario(nome);
    if (c && c->super_class_name != "none") return c->super_class_name;
    return (nome == "java/lang/Object") ? std::string() : std::string("java/lang/Object");
}

inline std::vector<std::string> interfaces_de(const ClassFile* c) {
    std::vector<std::string> nomes;
    for (uint16_t idx : c->interfaces) nomes.push_back(resolver_cp_string(c->constant_pool, idx));
    return nomes;
}

inline bool eh_subtipo(const std::string& sub, const std::string& alvo) {
    if (sub.empty()) return false;
    if (sub == alvo || alvo == "java/lang/Object") return true;

    if (sub[0] == '[') {
        if (alvo == "java/lang/Cloneable" || alvo == "java/io/Serializable") return true;
        if (alvo.empty() || alvo[0] != '[') return false;
        std::string a = sub.substr(1), b = alvo.substr(1);
        bool a_ref = !a.empty() && (a[0] == 'L' || a[0] == '[');
        bool b_ref = !b.empty() && (b[0] == 'L' || b[0] == '[');
        if (!a_ref || !b_ref) return a == b;
        if (a[0] == 'L') a = a.substr(1, a.size() - 2);
        if (b[0] == 'L') b = b.substr(1, b.size() - 2);
        return eh_subtipo(a, b);
    }

    if (sub == "java/lang/String" &&
        (alvo == "java/lang/CharSequence" || alvo == "java/lang/Comparable" || alvo == "java/io/Serializable")) return true;
    if ((sub == "java/lang/StringBuilder" || sub == "java/lang/StringBuffer") && alvo == "java/lang/CharSequence") return true;

    const ClassFile* c = classe_usuario(sub);
    if (c) {
        for (const std::string& i : interfaces_de(c)) {
            if (eh_subtipo(i, alvo)) return true;
        }
    }
    std::string super = superclasse_de(sub);
    return !super.empty() && super != sub && eh_subtipo(super, alvo);
}

/*==================================================*/
/*              BUSCA DE METODOS E CAMPOS           */
/*==================================================*/
inline const MethodInfo* metodo_declarado(const ClassFile* c, const std::string& nome, const std::string& desc) {
    for (const auto& m : c->methods) {
        if (m.name == nome && m.descriptor == desc) return &m;
    }
    return nullptr;
}

inline const MethodInfo* metodo_default(const ClassFile* c, const std::string& nome, const std::string& desc,
                                        const ClassFile*& dono) {
    for (const std::string& i : interfaces_de(c)) {
        const ClassFile* itf = classe_usuario(i);
        if (!itf) continue;
        const MethodInfo* m = metodo_declarado(itf, nome, desc);
        if (m && m->code_attr.has_code && !(m->access_flags & 0x000A)) { // nem private nem static
            dono = itf;
            return m;
        }
        m = metodo_default(itf, nome, desc, dono);
        if (m) return m;
    }
    return nullptr;
}

// Despacho dinamico: da classe real do objeto para cima, depois os metodos default
inline const MethodInfo* metodo_virtual(const ClassFile* inicio, const std::string& nome, const std::string& desc,
                                        const ClassFile*& dono) {
    for (const ClassFile* c = inicio; c; c = classe_usuario(c->super_class_name)) {
        const MethodInfo* m = metodo_declarado(c, nome, desc);
        if (m && !(m->access_flags & 0x040A)) { // ignora private, static e abstract
            dono = c;
            return m;
        }
    }
    for (const ClassFile* c = inicio; c; c = classe_usuario(c->super_class_name)) {
        const MethodInfo* m = metodo_default(c, nome, desc, dono);
        if (m) return m;
    }
    return nullptr;
}

// Qualquer metodo declarado na classe ou nas superclasses (static e invokespecial)
inline const MethodInfo* metodo_na_cadeia(const ClassFile* inicio, const std::string& nome, const std::string& desc,
                                          const ClassFile*& dono) {
    for (const ClassFile* c = inicio; c; c = classe_usuario(c->super_class_name)) {
        const MethodInfo* m = metodo_declarado(c, nome, desc);
        if (m) {
            dono = c;
            return m;
        }
    }
    return nullptr;
}

inline const ClassFile* dono_do_campo(const std::string& classe_nome, const std::string& campo) {
    const ClassFile* c = classe_usuario(classe_nome);
    if (!c) return nullptr;
    for (const auto& f : c->fields) {
        if (f.name == campo) return c;
    }
    for (const std::string& i : interfaces_de(c)) {
        const ClassFile* dono = dono_do_campo(i, campo);
        if (dono) return dono;
    }
    return dono_do_campo(c->super_class_name, campo);
}

/*==================================================*/
/*        CAMPOS ESTATICOS E INICIALIZACAO          */
/*==================================================*/
inline std::unordered_map<std::string, int64_t>& obter_estaticos() {
    static std::unordered_map<std::string, int64_t> estaticos; // "Classe.campo" -> valor
    return estaticos;
}

// Executa o <clinit> (bloco static) na primeira vez que a classe e usada
inline bool inicializar_classe(VMContext* ctx, const ClassFile* c) {
    static std::unordered_map<const ClassFile*, bool> iniciadas;
    if (!c || iniciadas.count(c)) return true;
    iniciadas[c] = true;
    if (c->this_class_name.compare(0, 5, "java/") == 0) return true;

    if (!inicializar_classe(ctx, classe_usuario(c->super_class_name))) return false;

    for (const auto& f : c->fields) { // constantes "static final"
        if (!(f.access_flags & 0x0008)) continue;
        for (const auto& a : f.attributes) {
            if (a.name != "ConstantValue" || a.info.size() < 2) continue;
            uint16_t idx = static_cast<uint16_t>((a.info[0] << 8) | a.info[1]);
            if (idx >= c->constant_pool.size()) continue;
            const ConstantPoolEntry& e = c->constant_pool[idx];
            int64_t v = 0;
            if (e.tag == 3 || e.tag == 4) v = static_cast<int32_t>(e.bytes_val);
            else if (e.tag == 5 || e.tag == 6) v = static_cast<int64_t>(e.long_bytes_val);
            else if (e.tag == 8) v = string_literal(de_utf8(resolver_cp_string(c->constant_pool, idx)));
            obter_estaticos()[c->this_class_name + "." + f.name] = v;
        }
    }

    const MethodInfo* clinit = metodo_declarado(c, "<clinit>", "()V");
    if (clinit && clinit->code_attr.has_code) {
        int64_t ret = 0;
        int32_t exc = 0;
        if (!executar(std::unique_ptr<VMContext>(new VMContext(c, clinit)), ret, exc)) {
            if (ctx) {
                if (exc == 0) ctx->erro_execucao = true;
                else if (eh_subtipo(obter_objeto(exc)->classe_nome, "java/lang/Error")) ctx->excecao = exc;
                else {
                    ctx->lancar("java/lang/ExceptionInInitializerError");
                    obter_objeto(ctx->excecao)->causa = exc;
                }
            }
            return false;
        }
    }
    return true;
}

#endif

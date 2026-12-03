/*==================================================*/
/*  Parte da API Java simulada em C++               */
/*  (String, StringBuilder, System.out, Math,       */
/*  Integer..., excecoes e hierarquia de tipos)     */
/*==================================================*/

#ifndef NATIVOS_H
#define NATIVOS_H

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "CARREGADOR.h"
#include "FORMATO.h"
#include "LIGADOR.h"
#include "METODOS.h"

// Lancada por System.exit para encerrar a JVM (tratada em main)
struct SaidaJvm {
    int codigo;
};

// Profundidade maxima de chamadas Java (cada uma usa a pilha do C++)
static const int LIMITE_PROFUNDIDADE = 9000;

// Executa um metodo ja resolvido num novo frame (definida em BYTECODE.h).
// Devolve false se houve erro da JVM ou excecao (ctx.parar()).
template <typename Context>
bool chamar_metodo(Context& ctx, const ClassFile* dona, const MethodInfo* metodo, int32_t obj_ref,
                   const std::vector<int32_t>& args_invertidos, bool tem_this, int32_t& high, int32_t& low);

/*==================================================*/
/*   1. NOMES, HIERARQUIA E TIPOS                   */
/*==================================================*/

inline std::string nome_java(std::string nome) {
    for (size_t i = 0; i < nome.size(); ++i) {
        if (nome[i] == '/') nome[i] = '.';
    }
    return nome;
}

inline const std::unordered_map<std::string, std::string>& pais_da_api() {
    static const std::unordered_map<std::string, std::string> mapa = [] {
        std::unordered_map<std::string, std::string> m;
        const char* L = "java/lang/";
        auto add = [&](const std::string& filho, const std::string& pai) { m[filho] = pai; };
        add(std::string(L) + "Throwable", "java/lang/Object");
        add(std::string(L) + "Exception", std::string(L) + "Throwable");
        add(std::string(L) + "Error", std::string(L) + "Throwable");
        add(std::string(L) + "RuntimeException", std::string(L) + "Exception");
        const char* runtime[] = {"ArithmeticException", "NullPointerException", "ClassCastException",
                                 "IllegalArgumentException", "IllegalStateException",
                                 "UnsupportedOperationException", "IndexOutOfBoundsException",
                                 "NegativeArraySizeException", "ArrayStoreException", "SecurityException"};
        for (size_t i = 0; i < sizeof(runtime) / sizeof(runtime[0]); ++i)
            add(std::string(L) + runtime[i], std::string(L) + "RuntimeException");
        add(std::string(L) + "NumberFormatException", std::string(L) + "IllegalArgumentException");
        add(std::string(L) + "ArrayIndexOutOfBoundsException", std::string(L) + "IndexOutOfBoundsException");
        add(std::string(L) + "StringIndexOutOfBoundsException", std::string(L) + "IndexOutOfBoundsException");
        add(std::string(L) + "CloneNotSupportedException", std::string(L) + "Exception");
        add(std::string(L) + "InterruptedException", std::string(L) + "Exception");
        add("java/io/IOException", std::string(L) + "Exception");
        add("java/io/FileNotFoundException", "java/io/IOException");
        add(std::string(L) + "VirtualMachineError", std::string(L) + "Error");
        add(std::string(L) + "StackOverflowError", std::string(L) + "VirtualMachineError");
        add(std::string(L) + "OutOfMemoryError", std::string(L) + "VirtualMachineError");
        add(std::string(L) + "LinkageError", std::string(L) + "Error");
        add(std::string(L) + "ExceptionInInitializerError", std::string(L) + "LinkageError");
        add(std::string(L) + "NoClassDefFoundError", std::string(L) + "LinkageError");
        add(std::string(L) + "AssertionError", std::string(L) + "Error");
        add(std::string(L) + "String", "java/lang/Object");
        add(std::string(L) + "StringBuilder", "java/lang/Object");
        add(std::string(L) + "StringBuffer", "java/lang/Object");
        return m;
    }();
    return mapa;
}

inline bool classe_da_api(const std::string& nome) {
    return nome.compare(0, 5, "java/") == 0 || nome.compare(0, 6, "javax/") == 0 || nome.compare(0, 4, "sun/") == 0;
}

// Descritor de um array a partir do nome do tipo dos elementos (ex.: "int" -> "[I")
inline std::string descritor_de_array(const std::string& elemento) {
    static const char* const N[] = {"boolean", "char", "float", "double", "byte", "short", "int", "long"};
    static const char* const D[] = {"Z", "C", "F", "D", "B", "S", "I", "J"};
    for (int i = 0; i < 8; ++i) {
        if (elemento == N[i]) return std::string("[") + D[i];
    }
    if (!elemento.empty() && elemento[0] == '[') return "[" + elemento;
    return "[L" + elemento + ";";
}

// Nome da classe do objeto referenciado ("" se a referencia for null ou invalida)
inline std::string nome_classe_de(int32_t ref) {
    if (ref == 0) return "";
    if (ref == -1 || ref == -2) return "java/io/PrintStream";
    if (e_string(ref)) return "java/lang/String";
    if (e_builder(ref)) return "java/lang/StringBuilder";
    auto& objs = obter_heap_objetos();
    auto o = objs.find(ref);
    if (o != objs.end()) return o->second.nome_classe;
    auto& arrs = obter_heap_arrays();
    auto a = arrs.find(ref);
    if (a != arrs.end()) return descritor_de_array(a->second.tipo);
    return "";
}

// true se "sub" e igual a "super" ou herda/implementa "super"
inline bool e_subtipo(const std::string& sub, const std::string& super, int nivel = 0) {
    if (sub == super || super == "java/lang/Object") return !sub.empty();
    if (nivel > 64 || sub.empty()) return false;
    if (sub[0] == '[') {
        if (super == "java/lang/Cloneable" || super == "java/io/Serializable") return true;
        if (super.empty() || super[0] != '[') return false;
        std::string a = sub.substr(1), b = super.substr(1);
        if (a[0] == 'L' && b[0] == 'L') return e_subtipo(a.substr(1, a.size() - 2), b.substr(1, b.size() - 2), nivel + 1);
        if (a[0] == '[' && b[0] == 'L') return b == "Ljava/lang/Object;";
        return a == b;
    }
    if (sub == "java/lang/String") {
        return super == "java/lang/CharSequence" || super == "java/lang/Comparable" || super == "java/io/Serializable";
    }
    if (sub == "java/lang/StringBuilder" || sub == "java/lang/StringBuffer") {
        return super == "java/lang/CharSequence" || super == "java/io/Serializable";
    }
    if (classe_da_api(sub)) {
        if (super == "java/io/Serializable" && e_subtipo(sub, "java/lang/Throwable", nivel + 1)) return true;
        auto it = pais_da_api().find(sub);
        return it != pais_da_api().end() && e_subtipo(it->second, super, nivel + 1);
    }
    ClassFile* c = buscar_classe(sub);
    if (!c) return false;
    const auto& cp = c->constant_pool;
    for (size_t i = 0; i < c->interfaces.size(); ++i) {
        if (e_subtipo(resolver_cp_string(cp, c->interfaces[i]), super, nivel + 1)) return true;
    }
    return c->super_class_name != "none" && e_subtipo(c->super_class_name, super, nivel + 1);
}

inline bool e_throwable(int32_t ref) { return e_subtipo(nome_classe_de(ref), "java/lang/Throwable"); }

/*==================================================*/
/*   2. BUSCA DE METODOS E CAMPOS                   */
/*==================================================*/

// Procura o metodo na classe, nas superclasses e (metodos default) nas interfaces
inline const MethodInfo* procurar_metodo(const ClassFile* classe, const std::string& nome,
                                         const std::string& descritor, const ClassFile*& dona, int nivel = 0) {
    if (!classe || nivel > 64) return nullptr;
    for (size_t i = 0; i < classe->methods.size(); ++i) {
        const MethodInfo& m = classe->methods[i];
        if (m.name == nome && m.descriptor == descritor && m.code_attr.has_code) {
            dona = classe;
            return &m;
        }
    }
    if (classe->super_class_name != "none" && !classe_da_api(classe->super_class_name)) {
        const MethodInfo* r = procurar_metodo(buscar_classe(classe->super_class_name), nome, descritor, dona, nivel + 1);
        if (r) return r;
    }
    for (size_t i = 0; i < classe->interfaces.size(); ++i) {
        std::string nome_if = resolver_cp_string(classe->constant_pool, classe->interfaces[i]);
        if (classe_da_api(nome_if)) continue;
        const MethodInfo* r = procurar_metodo(buscar_classe(nome_if), nome, descritor, dona, nivel + 1);
        if (r) return r;
    }
    return nullptr;
}

// Classe que declara o campo (a propria, uma superclasse ou uma interface)
inline ClassFile* achar_declarante_campo(ClassFile* classe, const std::string& nome,
                                         const std::string& descritor, int nivel = 0) {
    if (!classe || nivel > 64) return nullptr;
    for (size_t i = 0; i < classe->fields.size(); ++i) {
        if (classe->fields[i].name == nome && classe->fields[i].descriptor == descritor) return classe;
    }
    for (size_t i = 0; i < classe->interfaces.size(); ++i) {
        std::string nome_if = resolver_cp_string(classe->constant_pool, classe->interfaces[i]);
        if (classe_da_api(nome_if)) continue;
        ClassFile* r = achar_declarante_campo(buscar_classe(nome_if), nome, descritor, nivel + 1);
        if (r) return r;
    }
    if (classe->super_class_name != "none" && !classe_da_api(classe->super_class_name)) {
        return achar_declarante_campo(buscar_classe(classe->super_class_name), nome, descritor, nivel + 1);
    }
    return nullptr;
}

// Chave do campo de instancia: inclui a classe, para que campos de mesmo nome
// em classes diferentes da hierarquia nao se misturem
inline std::string chave_campo_instancia(const ClassFile* declarante, const std::string& nome,
                                         const std::string& descritor) {
    return declarante->this_class_name + "." + nome + ":" + descritor;
}

/*==================================================*/
/*   3. EXCECOES                                    */
/*==================================================*/

template <typename Context>
inline void lancar(Context& ctx, const std::string& classe) {
    int32_t id = alocar_objeto_heap(nullptr, classe);
    ctx.excecao = id;
}

template <typename Context>
inline void lancar(Context& ctx, const std::string& classe, const std::string& mensagem) {
    int32_t id = alocar_objeto_heap(nullptr, classe);
    obter_heap_objetos()[id].mensagem = alocar_string(mutf8_para_utf16(mensagem));
    ctx.excecao = id;
}

/*==================================================*/
/*   4. TEXTO DOS VALORES                           */
/*==================================================*/

inline int64_t juntar_long(int32_t high, int32_t low) {
    return static_cast<int64_t>((static_cast<uint64_t>(static_cast<uint32_t>(high)) << 32) |
                                static_cast<uint32_t>(low));
}

// Texto de um valor primitivo; 'tipo' e a letra do descritor. Para J e D use (high, low).
inline std::u16string texto_primitivo(char tipo, int32_t v1, int32_t v2 = 0) {
    switch (tipo) {
        case 'Z': return (v1 & 1) ? u"true" : u"false";
        case 'C': return std::u16string(1, static_cast<char16_t>(v1));
        case 'J': return ascii_para_utf16(std::to_string(static_cast<long long>(juntar_long(v1, v2))));
        case 'F': return ascii_para_utf16(formatar_ponto_flutuante(bits_para_float(static_cast<uint32_t>(v1)), true));
        case 'D': return ascii_para_utf16(formatar_ponto_flutuante(
                      bits_para_double(static_cast<uint64_t>(juntar_long(v1, v2))), false));
        default:  return ascii_para_utf16(std::to_string(v1)); // B, S, I
    }
}

inline std::string hexadecimal(uint32_t v) {
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%x", v);
    return buf;
}

inline int32_t codigo_hash_identidade(int32_t ref) {
    return static_cast<int32_t>((static_cast<uint32_t>(ref) * 0x9E3779B1u) & 0x7FFFFFFFu);
}

// Executa um metodo de instancia sem argumentos definido pelo usuario (ex.: toString)
template <typename Context>
inline bool chamar_do_usuario(Context& ctx, int32_t ref, const std::string& nome, const std::string& desc,
                              bool& existe, int32_t& resultado) {
    existe = false;
    auto& objs = obter_heap_objetos();
    auto it = objs.find(ref);
    if (it == objs.end() || !it->second.classe) return true;
    const ClassFile* dona = nullptr;
    const MethodInfo* m = procurar_metodo(it->second.classe, nome, desc, dona);
    if (!m) return true;
    existe = true;
    int32_t high = 0, low = 0;
    if (!chamar_metodo(ctx, dona, m, ref, std::vector<int32_t>(), true, high, low)) return false;
    resultado = low;
    return true;
}

// getMessage() de um Throwable (usa a sobrescrita do usuario, se existir)
template <typename Context>
inline bool mensagem_do_throwable(Context& ctx, int32_t ref, int32_t& msg) {
    bool existe = false;
    if (!chamar_do_usuario(ctx, ref, "getMessage", "()Ljava/lang/String;", existe, msg)) return false;
    if (!existe) msg = obter_heap_objetos()[ref].mensagem;
    return true;
}

// String.valueOf(Object) / toString() de qualquer referencia
template <typename Context>
inline bool texto_de_referencia(Context& ctx, int32_t ref, std::u16string& saida) {
    if (ref == 0) { saida = u"null"; return true; }
    auto& textos = obter_heap_strings();
    auto s = textos.find(ref);
    if (s != textos.end()) { saida = s->second; return true; }

    bool existe = false;
    int32_t resultado = 0;
    if (!chamar_do_usuario(ctx, ref, "toString", "()Ljava/lang/String;", existe, resultado)) return false;
    if (existe) {
        auto r = textos.find(resultado);
        saida = (resultado == 0 || r == textos.end()) ? std::u16string(u"null") : r->second;
        return true;
    }
    std::string nome = nome_classe_de(ref);
    if (nome.empty()) {
        ctx.erro_execucao = true;
        std::cerr << "Erro: referencia invalida (" << ref << ")\n";
        return false;
    }
    if (e_subtipo(nome, "java/lang/Throwable")) {
        int32_t msg = 0;
        if (!mensagem_do_throwable(ctx, ref, msg)) return false;
        saida = mutf8_para_utf16(nome_java(nome));
        auto m = textos.find(msg);
        if (msg != 0 && m != textos.end()) saida += u": " + m->second;
        return true;
    }
    saida = mutf8_para_utf16(nome_java(nome) + "@" + hexadecimal(static_cast<uint32_t>(codigo_hash_identidade(ref))));
    return true;
}

// Letras dos parametros de um descritor, uma por parametro ('L' para objetos e arrays)
inline std::vector<char> tipos_dos_parametros(const std::string& desc) {
    std::vector<char> t;
    size_t i = 1;
    while (i < desc.size() && desc[i] != ')') {
        char c = desc[i];
        if (c == '[') {
            while (desc[i] == '[') ++i;
            if (desc[i] == 'L') i = desc.find(';', i);
            ++i;
            t.push_back('L');
        } else if (c == 'L') {
            i = desc.find(';', i);
            ++i;
            t.push_back('L');
        } else {
            t.push_back(c);
            ++i;
        }
    }
    return t;
}

// Texto do parametro de indice 'k' (a = slots dos argumentos na ordem normal)
template <typename Context>
inline bool texto_do_parametro(Context& ctx, const std::string& desc, const std::vector<int32_t>& a, size_t k,
                               std::u16string& saida) {
    std::vector<char> tipos = tipos_dos_parametros(desc);
    size_t slot = 0;
    for (size_t i = 0; i < k && i < tipos.size(); ++i) slot += (tipos[i] == 'J' || tipos[i] == 'D') ? 2 : 1;
    if (k >= tipos.size() || slot >= a.size()) { ctx.erro_execucao = true; return false; }
    char t = tipos[k];
    if (t == 'L') {
        // char[] imprime os caracteres; qualquer outro objeto usa toString()
        if (desc.find("([C)") == 0 && k == 0) {
            auto& arrs = obter_heap_arrays();
            auto it = arrs.find(a[slot]);
            if (a[slot] == 0 || it == arrs.end()) { lancar(ctx, "java/lang/NullPointerException"); return false; }
            saida.clear();
            for (size_t i = 0; i < it->second.dados.size(); ++i) saida.push_back(static_cast<char16_t>(it->second.dados[i]));
            return true;
        }
        return texto_de_referencia(ctx, a[slot], saida);
    }
    saida = texto_primitivo(t, a[slot], slot + 1 < a.size() ? a[slot + 1] : 0);
    return true;
}

/*==================================================*/
/*   5. FUNCOES AUXILIARES DE TEXTO                 */
/*==================================================*/

inline char16_t maiuscula(char16_t c) {
    if ((c >= u'a' && c <= u'z') || (c >= 0xE0 && c <= 0xFE && c != 0xF7)) return static_cast<char16_t>(c - 32);
    return c;
}
inline char16_t minuscula(char16_t c) {
    if ((c >= u'A' && c <= u'Z') || (c >= 0xC0 && c <= 0xDE && c != 0xD7)) return static_cast<char16_t>(c + 32);
    return c;
}
inline int32_t hash_texto(const std::u16string& t) {
    uint32_t h = 0;
    for (size_t i = 0; i < t.size(); ++i) h = 31u * h + t[i];
    return static_cast<int32_t>(h);
}
inline int32_t comparar_textos(const std::u16string& a, const std::u16string& b) {
    size_t n = a.size() < b.size() ? a.size() : b.size();
    for (size_t i = 0; i < n; ++i) {
        if (a[i] != b[i]) return static_cast<int32_t>(a[i]) - static_cast<int32_t>(b[i]);
    }
    return static_cast<int32_t>(a.size()) - static_cast<int32_t>(b.size());
}
inline int32_t posicao_de(size_t p) { return p == std::u16string::npos ? -1 : static_cast<int32_t>(p); }

template <typename Context>
inline void empilhar_long(Context& ctx, int64_t v) {
    ctx.push(static_cast<int32_t>(static_cast<uint64_t>(v) >> 32));
    ctx.push(static_cast<int32_t>(static_cast<uint64_t>(v) & 0xFFFFFFFFu));
}
template <typename Context>
inline void empilhar_double(Context& ctx, double d) {
    uint64_t b = double_para_bits(d);
    ctx.push(static_cast<int32_t>(b >> 32));
    ctx.push(static_cast<int32_t>(b & 0xFFFFFFFFu));
}
template <typename Context>
inline void empilhar_float(Context& ctx, float f) { ctx.push(static_cast<int32_t>(float_para_bits(f))); }

inline int32_t real_para_int(double d) {
    if (d != d) return 0;
    if (d >= 2147483647.0) return INT32_MAX;
    if (d <= -2147483648.0) return INT32_MIN;
    return static_cast<int32_t>(d);
}
inline int64_t real_para_long(double d) {
    if (d != d) return 0;
    if (d >= 9223372036854775807.0) return INT64_MAX;
    if (d <= -9223372036854775808.0) return INT64_MIN;
    return static_cast<int64_t>(d);
}
inline double maximo(double a, double b) {
    if (a != a || b != b) return NAN;
    if (a == 0 && b == 0) return std::signbit(a) ? b : a;
    return a > b ? a : b;
}
inline double minimo(double a, double b) {
    if (a != a || b != b) return NAN;
    if (a == 0 && b == 0) return std::signbit(a) ? a : b;
    return a < b ? a : b;
}

// Integer.parseInt / Long.parseLong (base 10)
inline bool ler_inteiro(const std::u16string& t, int64_t min, int64_t max, int64_t& r) {
    size_t i = 0;
    bool negativo = false;
    if (!t.empty() && (t[0] == u'-' || t[0] == u'+')) { negativo = t[0] == u'-'; i = 1; }
    if (i >= t.size()) return false;
    uint64_t limite = negativo ? 0u - static_cast<uint64_t>(min) : static_cast<uint64_t>(max);
    uint64_t v = 0;
    for (; i < t.size(); ++i) {
        if (t[i] < u'0' || t[i] > u'9') return false;
        unsigned d = t[i] - u'0';
        if (v > (limite - d) / 10) return false;
        v = v * 10 + d;
    }
    r = static_cast<int64_t>(negativo ? 0u - v : v);
    return true;
}

inline std::u16string em_base_potencia_de_2(uint64_t v, int bits) {
    std::u16string r;
    do {
        r.insert(r.begin(), static_cast<char16_t>("0123456789abcdef"[v & ((1u << bits) - 1)]));
        v >>= bits;
    } while (v);
    return r;
}

inline int32_t comparar_reais(double a, double b) {
    if (a < b) return -1;
    if (a > b) return 1;
    const int64_t nan = 0x7ff8000000000000LL;
    int64_t x = a != a ? nan : static_cast<int64_t>(double_para_bits(a));
    int64_t y = b != b ? nan : static_cast<int64_t>(double_para_bits(b));
    return x == y ? 0 : (x < y ? -1 : 1);
}

/*==================================================*/
/*   6. METODOS DE INSTANCIA DA API                 */
/*==================================================*/

// Escreve em System.out (canal 1) ou System.err (canal 2)
inline void escrever_saida(int canal, const std::u16string& texto) {
    if (canal == 2) {
        std::cout.flush();
        std::cerr << utf16_para_utf8(texto);
        std::cerr.flush();
    } else {
        std::cout << utf16_para_utf8(texto);
    }
}

template <typename Context>
inline bool nativo_printstream(Context& ctx, int32_t obj, const std::string& nome, const std::string& desc,
                               const std::vector<int32_t>& a) {
    int canal = obj == -2 ? 2 : 1;
    if (nome == "flush" && desc == "()V") {
        (canal == 2 ? std::cerr : std::cout).flush();
        return true;
    }
    if (nome != "print" && nome != "println") return false;
    std::u16string texto;
    if (desc != "()V") {
        static const char* const aceitos[] = {"(Z)V", "(C)V", "(I)V", "(J)V", "(F)V", "(D)V",
                                              "(Ljava/lang/String;)V", "(Ljava/lang/Object;)V", "([C)V"};
        bool ok = false;
        for (size_t i = 0; i < sizeof(aceitos) / sizeof(aceitos[0]); ++i) ok = ok || desc == aceitos[i];
        if (!ok) return false;
        if (!texto_do_parametro(ctx, desc, a, 0, texto)) return true;
    }
    if (nome == "println") texto.push_back(u'\n');
    escrever_saida(canal, texto);
    return true;
}

template <typename Context>
inline bool nativo_string(Context& ctx, int32_t obj, const std::string& nome, const std::string& desc,
                          const std::vector<int32_t>& a) {
    const std::u16string S = obter_heap_strings()[obj];
    const std::string m = nome + desc;
    auto ind_fora = [&](int64_t i) {
        lancar(ctx, "java/lang/StringIndexOutOfBoundsException", "String index out of range: " + std::to_string(i));
    };
    auto texto_arg = [&](size_t i, std::u16string& t) -> bool { // argumento String/CharSequence
        auto it = obter_heap_strings().find(a[i]);
        if (a[i] == 0 || it == obter_heap_strings().end()) { lancar(ctx, "java/lang/NullPointerException"); return false; }
        t = it->second;
        return true;
    };
    std::u16string T;
    int64_t n = static_cast<int64_t>(S.size());

    if (m == "length()I") ctx.push(static_cast<int32_t>(n));
    else if (m == "isEmpty()Z") ctx.push(n == 0);
    else if (m == "charAt(I)C") {
        if (a[0] < 0 || a[0] >= n) ind_fora(a[0]);
        else ctx.push(S[static_cast<size_t>(a[0])]);
    } else if (m == "hashCode()I") ctx.push(hash_texto(S));
    else if (m == "equals(Ljava/lang/Object;)Z") {
        auto it = obter_heap_strings().find(a[0]);
        ctx.push(e_string(a[0]) && it->second == S);
    } else if (m == "equalsIgnoreCase(Ljava/lang/String;)Z") {
        auto it = obter_heap_strings().find(a[0]);
        bool igual = a[0] != 0 && it != obter_heap_strings().end() && it->second.size() == S.size();
        for (size_t i = 0; igual && i < S.size(); ++i) igual = minuscula(S[i]) == minuscula(it->second[i]);
        ctx.push(igual);
    } else if (m == "compareTo(Ljava/lang/String;)I") {
        if (texto_arg(0, T)) ctx.push(comparar_textos(S, T));
    } else if (m == "concat(Ljava/lang/String;)Ljava/lang/String;") {
        if (texto_arg(0, T)) ctx.push(alocar_string(S + T));
    } else if (m == "substring(I)Ljava/lang/String;" || m == "substring(II)Ljava/lang/String;") {
        int64_t ini = a[0], fim = desc == "(I)Ljava/lang/String;" ? n : a[1];
        if (ini < 0) ind_fora(ini);
        else if (fim > n) ind_fora(fim);
        else if (ini > fim) ind_fora(fim - ini);
        else ctx.push(alocar_string(S.substr(static_cast<size_t>(ini), static_cast<size_t>(fim - ini))));
    } else if (m == "indexOf(I)I") {
        ctx.push(posicao_de(S.find(static_cast<char16_t>(a[0]))));
    } else if (m == "indexOf(II)I") {
        size_t de = a[1] < 0 ? 0 : static_cast<size_t>(a[1]);
        ctx.push(de > S.size() ? -1 : posicao_de(S.find(static_cast<char16_t>(a[0]), de)));
    } else if (m == "lastIndexOf(I)I") {
        ctx.push(posicao_de(S.rfind(static_cast<char16_t>(a[0]))));
    } else if (m == "indexOf(Ljava/lang/String;)I") {
        if (texto_arg(0, T)) ctx.push(posicao_de(S.find(T)));
    } else if (m == "lastIndexOf(Ljava/lang/String;)I") {
        if (texto_arg(0, T)) ctx.push(posicao_de(S.rfind(T)));
    } else if (m == "contains(Ljava/lang/CharSequence;)Z") {
        if (texto_arg(0, T)) ctx.push(S.find(T) != std::u16string::npos);
    } else if (m == "startsWith(Ljava/lang/String;)Z") {
        if (texto_arg(0, T)) ctx.push(S.compare(0, T.size(), T) == 0 && S.size() >= T.size());
    } else if (m == "endsWith(Ljava/lang/String;)Z") {
        if (texto_arg(0, T)) ctx.push(S.size() >= T.size() && S.compare(S.size() - T.size(), T.size(), T) == 0);
    } else if (m == "toUpperCase()Ljava/lang/String;" || m == "toLowerCase()Ljava/lang/String;") {
        std::u16string r = S;
        for (size_t i = 0; i < r.size(); ++i) r[i] = nome == "toUpperCase" ? maiuscula(r[i]) : minuscula(r[i]);
        ctx.push(alocar_string(r));
    } else if (m == "trim()Ljava/lang/String;") {
        size_t i = 0, j = S.size();
        while (i < j && S[i] <= u' ') ++i;
        while (j > i && S[j - 1] <= u' ') --j;
        ctx.push(alocar_string(S.substr(i, j - i)));
    } else if (m == "replace(CC)Ljava/lang/String;") {
        std::u16string r = S;
        for (size_t i = 0; i < r.size(); ++i) if (r[i] == static_cast<char16_t>(a[0])) r[i] = static_cast<char16_t>(a[1]);
        ctx.push(alocar_string(r));
    } else if (m == "replace(Ljava/lang/CharSequence;Ljava/lang/CharSequence;)Ljava/lang/String;") {
        std::u16string de, para;
        if (texto_arg(0, de) && texto_arg(1, para)) {
            std::u16string r;
            if (de.empty()) {
                for (size_t i = 0; i < S.size(); ++i) { r += para; r.push_back(S[i]); }
                r += para;
            } else {
                size_t ini = 0, p;
                while ((p = S.find(de, ini)) != std::u16string::npos) { r += S.substr(ini, p - ini) + para; ini = p + de.size(); }
                r += S.substr(ini);
            }
            ctx.push(alocar_string(r));
        }
    } else if (m == "toCharArray()[C") {
        int32_t id = alocar_array_heap("char", static_cast<int32_t>(S.size()), false);
        for (size_t i = 0; i < S.size(); ++i) obter_heap_arrays()[id].dados[i] = S[i];
        ctx.push(id);
    } else if (m == "intern()Ljava/lang/String;") {
        ctx.push(internar_string(S));
    } else if (m == "toString()Ljava/lang/String;") {
        ctx.push(obj);
    } else {
        return false;
    }
    return true;
}

template <typename Context>
inline bool nativo_builder(Context& ctx, int32_t obj, const std::string& nome, const std::string& desc,
                           const std::vector<int32_t>& a) {
    std::u16string& B = obter_heap_strings()[obj];
    const std::string m = nome + desc;
    std::u16string T;
    int64_t n = static_cast<int64_t>(B.size());
    auto fora = [&](int64_t i) {
        lancar(ctx, "java/lang/StringIndexOutOfBoundsException", "index " + std::to_string(i) + ",length " + std::to_string(n));
    };

    if (nome == "append" && desc.find(")Ljava/lang/StringBuilder;") != std::string::npos) {
        if (!texto_do_parametro(ctx, desc, a, 0, T)) return true;
        obter_heap_strings()[obj] += T; // (a referencia B pode ter sido invalidada pela chamada acima)
        ctx.push(obj);
    } else if (nome == "append" && desc.find(")Ljava/lang/StringBuffer;") != std::string::npos) {
        if (!texto_do_parametro(ctx, desc, a, 0, T)) return true;
        obter_heap_strings()[obj] += T;
        ctx.push(obj);
    } else if (m == "toString()Ljava/lang/String;") {
        ctx.push(alocar_string(obter_heap_strings()[obj]));
    } else if (m == "length()I") ctx.push(static_cast<int32_t>(n));
    else if (m == "isEmpty()Z") ctx.push(n == 0);
    else if (m == "charAt(I)C") {
        if (a[0] < 0 || a[0] >= n) fora(a[0]);
        else ctx.push(B[static_cast<size_t>(a[0])]);
    } else if (m == "setCharAt(IC)V") {
        if (a[0] < 0 || a[0] >= n) fora(a[0]);
        else B[static_cast<size_t>(a[0])] = static_cast<char16_t>(a[1]);
    } else if (m == "reverse()Ljava/lang/StringBuilder;" || m == "reverse()Ljava/lang/StringBuffer;") {
        B = std::u16string(B.rbegin(), B.rend());
        ctx.push(obj);
    } else if (m == "deleteCharAt(I)Ljava/lang/StringBuilder;" || m == "deleteCharAt(I)Ljava/lang/StringBuffer;") {
        if (a[0] < 0 || a[0] >= n) fora(a[0]);
        else { B.erase(static_cast<size_t>(a[0]), 1); ctx.push(obj); }
    } else if (m == "setLength(I)V") {
        if (a[0] < 0) fora(a[0]);
        else B.resize(static_cast<size_t>(a[0]), u'\0');
    } else if (nome == "insert" && desc.size() > 2 && desc[1] == 'I') {
        if (!texto_do_parametro(ctx, desc, a, 1, T)) return true;
        std::u16string& B2 = obter_heap_strings()[obj];
        if (a[0] < 0 || a[0] > static_cast<int64_t>(B2.size())) fora(a[0]);
        else { B2.insert(static_cast<size_t>(a[0]), T); ctx.push(obj); }
    } else if (m == "indexOf(Ljava/lang/String;)I") {
        auto it = obter_heap_strings().find(a[0]);
        if (a[0] == 0 || it == obter_heap_strings().end()) lancar(ctx, "java/lang/NullPointerException");
        else ctx.push(posicao_de(B.find(it->second)));
    } else {
        return false;
    }
    return true;
}

template <typename Context>
inline bool nativo_throwable(Context& ctx, int32_t obj, const std::string& nome, const std::string& desc,
                             const std::vector<int32_t>& a) {
    (void)a;
    const std::string m = nome + desc;
    if (m == "getMessage()Ljava/lang/String;" || m == "getLocalizedMessage()Ljava/lang/String;") {
        ctx.push(obter_heap_objetos()[obj].mensagem);
    } else if (m == "getCause()Ljava/lang/Throwable;") {
        ctx.push(obter_heap_objetos()[obj].causa);
    } else if (m == "initCause(Ljava/lang/Throwable;)Ljava/lang/Throwable;") {
        obter_heap_objetos()[obj].causa = a[0];
        ctx.push(obj);
    } else if (m == "printStackTrace()V") {
        std::u16string t;
        if (!texto_de_referencia(ctx, obj, t)) return true;
        escrever_saida(2, t + u"\n");
    } else {
        return false;
    }
    return true;
}

// Metodos de Object (qualquer receptor) e clone() de arrays
template <typename Context>
inline bool nativo_objeto(Context& ctx, int32_t obj, const std::string& nome, const std::string& desc,
                          const std::vector<int32_t>& a) {
    const std::string m = nome + desc;
    if (m == "toString()Ljava/lang/String;") {
        std::u16string t;
        if (!texto_de_referencia(ctx, obj, t)) return true;
        ctx.push(alocar_string(t));
    } else if (m == "hashCode()I") {
        ctx.push(codigo_hash_identidade(obj));
    } else if (m == "equals(Ljava/lang/Object;)Z") {
        ctx.push(obj == a[0]);
    } else if (m == "clone()Ljava/lang/Object;") {
        auto& arrs = obter_heap_arrays();
        auto it = arrs.find(obj);
        if (it == arrs.end()) { lancar(ctx, "java/lang/CloneNotSupportedException", nome_classe_de(obj)); return true; }
        int32_t id = proxima_referencia();
        ArrayInstancia copia = it->second;
        arrs[id] = copia;
        ctx.push(id);
    } else {
        return false;
    }
    return true;
}

// Construtores (<init>) de classes da API, chamados com invokespecial
template <typename Context>
inline bool nativo_construtor(Context& ctx, int32_t obj, const std::string& classe, const std::string& desc,
                              const std::vector<int32_t>& a) {
    if (classe == "java/lang/Object") return desc == "()V";
    if (classe == "java/lang/String" || classe == "java/lang/StringBuilder" || classe == "java/lang/StringBuffer") {
        std::u16string& B = obter_heap_strings()[obj];
        B.clear();
        if (desc == "()V" || desc == "(I)V") return true;
        std::u16string T;
        if (desc == "(Ljava/lang/String;)V" || desc == "(Ljava/lang/CharSequence;)V" || desc == "([C)V") {
            if (!texto_do_parametro(ctx, desc, a, 0, T)) return true;
            obter_heap_strings()[obj] = T;
            return true;
        }
        if (desc == "([CII)V") {
            auto& arrs = obter_heap_arrays();
            auto it = arrs.find(a[0]);
            if (a[0] == 0 || it == arrs.end()) { lancar(ctx, "java/lang/NullPointerException"); return true; }
            int64_t ini = a[1], q = a[2], tam = static_cast<int64_t>(it->second.dados.size());
            if (ini < 0 || q < 0 || ini + q > tam) {
                lancar(ctx, "java/lang/StringIndexOutOfBoundsException", "offset " + std::to_string(ini) +
                       ", count " + std::to_string(q) + ", length " + std::to_string(tam));
                return true;
            }
            for (int64_t i = ini; i < ini + q; ++i) T.push_back(static_cast<char16_t>(it->second.dados[static_cast<size_t>(i)]));
            obter_heap_strings()[obj] = T;
            return true;
        }
        return false;
    }
    if (e_subtipo(classe, "java/lang/Throwable")) {
        ObjetoInstancia& o = obter_heap_objetos()[obj];
        if (desc == "()V") return true;
        if (desc == "(Ljava/lang/String;)V") { o.mensagem = a[0]; return true; }
        if (desc == "(Ljava/lang/String;Ljava/lang/Throwable;)V") { o.mensagem = a[0]; o.causa = a[1]; return true; }
        if (desc == "(Ljava/lang/Throwable;)V") {
            o.causa = a[0];
            if (a[0] != 0) {
                std::u16string t;
                if (!texto_de_referencia(ctx, a[0], t)) return true;
                o.mensagem = alocar_string(t); // Java usa causa.toString()
            }
            return true;
        }
        return false;
    }
    return false;
}

// Escolhe o tratamento nativo conforme o tipo do receptor
template <typename Context>
inline bool nativo_de_instancia(Context& ctx, int32_t obj, const std::string& nome, const std::string& desc,
                                const std::vector<int32_t>& a) {
    if (obj == -1 || obj == -2) return nativo_printstream(ctx, obj, nome, desc, a);
    if (e_string(obj)) return nativo_string(ctx, obj, nome, desc, a) || nativo_objeto(ctx, obj, nome, desc, a);
    if (e_builder(obj)) return nativo_builder(ctx, obj, nome, desc, a) || nativo_objeto(ctx, obj, nome, desc, a);
    if (e_throwable(obj) && nativo_throwable(ctx, obj, nome, desc, a)) return true;
    return nativo_objeto(ctx, obj, nome, desc, a);
}

/*==================================================*/
/*   7. METODOS ESTATICOS DA API                    */
/*==================================================*/

template <typename Context>
inline bool nativo_estatico(Context& ctx, const std::string& api, const std::string& nome, const std::string& desc,
                            const std::vector<int32_t>& a) {
    const std::string m = nome + desc;
    auto ad = [&](size_t i) { return bits_para_double(static_cast<uint64_t>(juntar_long(a[i], a[i + 1]))); };
    auto af = [&](size_t i) { return bits_para_float(static_cast<uint32_t>(a[i])); };

    if (api == "java/lang/Math" || api == "java/lang/StrictMath") {
        if (m == "abs(I)I") ctx.push(a[0] < 0 ? static_cast<int32_t>(0u - static_cast<uint32_t>(a[0])) : a[0]);
        else if (m == "abs(J)J") {
            int64_t v = juntar_long(a[0], a[1]);
            empilhar_long(ctx, v < 0 ? static_cast<int64_t>(0u - static_cast<uint64_t>(v)) : v);
        } else if (m == "abs(F)F") empilhar_float(ctx, std::fabs(af(0)));
        else if (m == "abs(D)D") empilhar_double(ctx, std::fabs(ad(0)));
        else if (m == "max(II)I") ctx.push(a[0] > a[1] ? a[0] : a[1]);
        else if (m == "min(II)I") ctx.push(a[0] < a[1] ? a[0] : a[1]);
        else if (m == "max(JJ)J") empilhar_long(ctx, std::max(juntar_long(a[0], a[1]), juntar_long(a[2], a[3])));
        else if (m == "min(JJ)J") empilhar_long(ctx, std::min(juntar_long(a[0], a[1]), juntar_long(a[2], a[3])));
        else if (m == "max(FF)F") empilhar_float(ctx, static_cast<float>(maximo(af(0), af(1))));
        else if (m == "min(FF)F") empilhar_float(ctx, static_cast<float>(minimo(af(0), af(1))));
        else if (m == "max(DD)D") empilhar_double(ctx, maximo(ad(0), ad(2)));
        else if (m == "min(DD)D") empilhar_double(ctx, minimo(ad(0), ad(2)));
        else if (m == "pow(DD)D") {
            double b = ad(0), e = ad(2);
            empilhar_double(ctx, (std::fabs(b) == 1.0 && !std::isfinite(e)) ? NAN : std::pow(b, e));
        } else if (m == "round(F)I") ctx.push(real_para_int(std::floor(static_cast<double>(af(0)) + 0.5)));
        else if (m == "round(D)J") {
            double d = ad(0), r = std::floor(d);
            if (d - r >= 0.5) r += 1.0;
            empilhar_long(ctx, real_para_long(r));
        } else if (m == "random()D") empilhar_double(ctx, std::rand() / (RAND_MAX + 1.0));
        else if (desc == "(D)D") {
            double x = ad(0), r;
            if (nome == "sqrt") r = std::sqrt(x);
            else if (nome == "floor") r = std::floor(x);
            else if (nome == "ceil") r = std::ceil(x);
            else if (nome == "sin") r = std::sin(x);
            else if (nome == "cos") r = std::cos(x);
            else if (nome == "tan") r = std::tan(x);
            else if (nome == "log") r = std::log(x);
            else if (nome == "log10") r = std::log10(x);
            else if (nome == "exp") r = std::exp(x);
            else return false;
            empilhar_double(ctx, r);
        } else return false;
        return true;
    }

    if (api == "java/lang/System") {
        if (m == "currentTimeMillis()J") {
            empilhar_long(ctx, std::chrono::duration_cast<std::chrono::milliseconds>(
                                   std::chrono::system_clock::now().time_since_epoch()).count());
        } else if (m == "nanoTime()J") {
            empilhar_long(ctx, std::chrono::duration_cast<std::chrono::nanoseconds>(
                                   std::chrono::steady_clock::now().time_since_epoch()).count());
        } else if (m == "exit(I)V") {
            SaidaJvm s;
            s.codigo = a[0];
            throw s;
        } else if (m == "identityHashCode(Ljava/lang/Object;)I") {
            ctx.push(a[0] == 0 ? 0 : codigo_hash_identidade(a[0]));
        } else if (m == "arraycopy(Ljava/lang/Object;ILjava/lang/Object;II)V") {
            auto& arrs = obter_heap_arrays();
            auto de = arrs.find(a[0]), para = arrs.find(a[2]);
            if (a[0] == 0 || a[2] == 0) { lancar(ctx, "java/lang/NullPointerException"); return true; }
            if (de == arrs.end() || para == arrs.end() || de->second.is_64 != para->second.is_64) {
                lancar(ctx, "java/lang/ArrayStoreException", "arraycopy: tipos incompativeis");
                return true;
            }
            int64_t i = a[1], j = a[3], q = a[4];
            size_t tam_de = de->second.is_64 ? de->second.dados64.size() : de->second.dados.size();
            size_t tam_para = para->second.is_64 ? para->second.dados64.size() : para->second.dados.size();
            if (i < 0 || j < 0 || q < 0 || i + q > static_cast<int64_t>(tam_de) || j + q > static_cast<int64_t>(tam_para)) {
                lancar(ctx, "java/lang/ArrayIndexOutOfBoundsException", "arraycopy: fora dos limites");
                return true;
            }
            if (de->second.is_64) {
                std::vector<uint64_t> c(de->second.dados64.begin() + i, de->second.dados64.begin() + i + q);
                for (int64_t k = 0; k < q; ++k) para->second.dados64[static_cast<size_t>(j + k)] = c[static_cast<size_t>(k)];
            } else {
                std::vector<int32_t> c(de->second.dados.begin() + i, de->second.dados.begin() + i + q);
                for (int64_t k = 0; k < q; ++k) para->second.dados[static_cast<size_t>(j + k)] = c[static_cast<size_t>(k)];
            }
        } else return false;
        return true;
    }

    if (api == "java/lang/String" && nome == "valueOf") {
        std::u16string t;
        static const char* const aceitos[] = {"(Z)", "(C)", "(I)", "(J)", "(F)", "(D)", "(Ljava/lang/Object;)", "([C)"};
        bool ok = false;
        for (size_t i = 0; i < sizeof(aceitos) / sizeof(aceitos[0]); ++i) ok = ok || desc.compare(0, std::string(aceitos[i]).size(), aceitos[i]) == 0;
        if (!ok) return false;
        if (texto_do_parametro(ctx, desc, a, 0, t)) ctx.push(alocar_string(t));
        return true;
    }

    if (api == "java/lang/Integer" || api == "java/lang/Long" || api == "java/lang/Double" ||
        api == "java/lang/Float" || api == "java/lang/Boolean" || api == "java/lang/Character") {
        std::u16string t;
        if ((m == "toString(I)Ljava/lang/String;" || m == "toString(J)Ljava/lang/String;" ||
             m == "toString(D)Ljava/lang/String;" || m == "toString(F)Ljava/lang/String;" ||
             m == "toString(Z)Ljava/lang/String;" || m == "toString(C)Ljava/lang/String;")) {
            ctx.push(alocar_string(texto_primitivo(desc[1], a[0], a.size() > 1 ? a[1] : 0)));
        } else if (m == "compare(II)I") ctx.push(a[0] < a[1] ? -1 : a[0] > a[1]);
        else if (m == "compare(CC)I") ctx.push(a[0] - a[1]);
        else if (m == "compare(JJ)I") {
            int64_t x = juntar_long(a[0], a[1]), y = juntar_long(a[2], a[3]);
            ctx.push(x < y ? -1 : x > y);
        } else if (m == "compare(DD)I") ctx.push(comparar_reais(ad(0), ad(2)));
        else if (m == "compare(FF)I") ctx.push(comparar_reais(af(0), af(1)));
        else if (m == "isNaN(D)Z") ctx.push(std::isnan(ad(0)));
        else if (m == "isNaN(F)Z") ctx.push(std::isnan(af(0)));
        else if (m == "isInfinite(D)Z") ctx.push(std::isinf(ad(0)));
        else if (m == "isInfinite(F)Z") ctx.push(std::isinf(af(0)));
        else if (m == "doubleToLongBits(D)J") {
            double d = ad(0);
            empilhar_long(ctx, d != d ? 0x7ff8000000000000LL : juntar_long(a[0], a[1]));
        } else if (m == "doubleToRawLongBits(D)J" || m == "longBitsToDouble(J)D") { ctx.push(a[0]); ctx.push(a[1]); }
        else if (m == "floatToIntBits(F)I") ctx.push(std::isnan(af(0)) ? 0x7fc00000 : a[0]);
        else if (m == "floatToRawIntBits(F)I" || m == "intBitsToFloat(I)F") ctx.push(a[0]);
        else if (api == "java/lang/Integer" && (m == "max(II)I" || m == "min(II)I")) {
            ctx.push((nome == "max") == (a[0] > a[1]) ? a[0] : a[1]);
        } else if (api == "java/lang/Integer" && m == "sum(II)I") {
            ctx.push(static_cast<int32_t>(static_cast<uint32_t>(a[0]) + static_cast<uint32_t>(a[1])));
        } else if ((nome == "toBinaryString" || nome == "toOctalString" || nome == "toHexString") &&
                   (desc == "(I)Ljava/lang/String;" || desc == "(J)Ljava/lang/String;")) {
            uint64_t x = desc[1] == 'J' ? static_cast<uint64_t>(juntar_long(a[0], a[1])) : static_cast<uint32_t>(a[0]);
            ctx.push(alocar_string(em_base_potencia_de_2(x, nome == "toBinaryString" ? 1 : nome == "toOctalString" ? 3 : 4)));
        } else if (api == "java/lang/Character" && (desc == "(C)Z" || desc == "(C)C")) {
            char16_t c = static_cast<char16_t>(a[0]);
            bool digito = c >= u'0' && c <= u'9';
            bool maius = maiuscula(c) == c && minuscula(c) != c;
            bool minus = minuscula(c) == c && maiuscula(c) != c;
            if (m == "isDigit(C)Z") ctx.push(digito);
            else if (m == "isLetter(C)Z") ctx.push(maius || minus);
            else if (m == "isLetterOrDigit(C)Z") ctx.push(maius || minus || digito);
            else if (m == "isUpperCase(C)Z") ctx.push(maius);
            else if (m == "isLowerCase(C)Z") ctx.push(minus);
            else if (m == "isWhitespace(C)Z") ctx.push(c == u' ' || (c >= 9 && c <= 13) || (c >= 28 && c <= 31));
            else if (m == "toUpperCase(C)C") ctx.push(maiuscula(c));
            else if (m == "toLowerCase(C)C") ctx.push(minuscula(c));
            else return false;
        } else if (m == "parseInt(Ljava/lang/String;)I" || m == "parseLong(Ljava/lang/String;)J" ||
                   m == "parseDouble(Ljava/lang/String;)D" || m == "parseFloat(Ljava/lang/String;)F") {
            auto it = obter_heap_strings().find(a[0]);
            bool real = nome == "parseDouble" || nome == "parseFloat";
            if (a[0] == 0 || it == obter_heap_strings().end()) {
                if (real) lancar(ctx, "java/lang/NullPointerException");
                else lancar(ctx, "java/lang/NumberFormatException", "null");
                return true;
            }
            const std::u16string s = it->second;
            std::string erro = "For input string: \"" + utf16_para_utf8(s) + "\"";
            if (real) {
                std::string x = utf16_para_utf8(s);
                while (!x.empty() && static_cast<unsigned char>(x.back()) <= 0x20) x.pop_back();
                size_t ini = 0;
                while (ini < x.size() && static_cast<unsigned char>(x[ini]) <= 0x20) ++ini;
                x = x.substr(ini);
                if (x.empty()) { lancar(ctx, "java/lang/NumberFormatException", "empty String"); return true; }
                std::string corpo = x;
                if (!corpo.empty() && (corpo.back() == 'd' || corpo.back() == 'D' || corpo.back() == 'f' || corpo.back() == 'F')) corpo.pop_back();
                bool valido = !corpo.empty();
                for (size_t i = 0; i < corpo.size(); ++i) {
                    char c = corpo[i];
                    valido = valido && ((c >= '0' && c <= '9') || c == '+' || c == '-' || c == '.' || c == 'e' || c == 'E');
                }
                double d = 0;
                if (x == "NaN") d = NAN, valido = true;
                else if (x == "Infinity" || x == "+Infinity") d = INFINITY, valido = true;
                else if (x == "-Infinity") d = -INFINITY, valido = true;
                else if (valido) {
                    char* fim = nullptr;
                    d = std::strtod(corpo.c_str(), &fim);
                    valido = fim && *fim == '\0' && fim != corpo.c_str();
                }
                if (!valido) { lancar(ctx, "java/lang/NumberFormatException", erro); return true; }
                if (nome == "parseFloat") empilhar_float(ctx, static_cast<float>(std::strtof(corpo.c_str(), nullptr)));
                else empilhar_double(ctx, d);
                return true;
            }
            bool inteiro = nome == "parseInt";
            int64_t v = 0;
            if (!ler_inteiro(s, inteiro ? INT32_MIN : INT64_MIN, inteiro ? INT32_MAX : INT64_MAX, v)) {
                lancar(ctx, "java/lang/NumberFormatException", erro);
            } else if (inteiro) ctx.push(static_cast<int32_t>(v));
            else empilhar_long(ctx, v);
        } else {
            return false;
        }
        return true;
    }
    return false;
}

/*==================================================*/
/*   8. CONCATENACAO DE STRINGS (invokedynamic)     */
/*==================================================*/

// StringConcatFactory.makeConcatWithConstants / makeConcat (javac 9 ou superior)
template <typename Context>
inline void invocar_dinamico(Context& ctx, uint16_t idx) {
    const auto& cp = ctx.classe->constant_pool;
    if (idx == 0 || idx >= cp.size() || cp[idx].tag != 18 || cp[idx].index2 >= cp.size()) {
        std::cerr << "Erro: entrada invalida de invokedynamic\n";
        ctx.erro_execucao = true;
        return;
    }
    std::string desc = resolver_cp_string(cp, cp[cp[idx].index2].index2);
    std::string nome_din = resolver_cp_string(cp, cp[cp[idx].index2].index1);

    // Localiza o metodo de bootstrap no atributo BootstrapMethods da classe
    uint16_t mh = 0;
    std::vector<uint16_t> estaticos;
    for (size_t i = 0; i < ctx.classe->attributes.size(); ++i) {
        if (ctx.classe->attributes[i].name != "BootstrapMethods") continue;
        const std::vector<uint8_t>& d = ctx.classe->attributes[i].info;
        size_t p = 0;
        auto u2 = [&](uint16_t& v) { if (p + 2 > d.size()) return false; v = static_cast<uint16_t>((d[p] << 8) | d[p + 1]); p += 2; return true; };
        uint16_t qtd = 0;
        if (!u2(qtd)) break;
        for (uint16_t b = 0; b < qtd; ++b) {
            uint16_t ref = 0, nargs = 0;
            if (!u2(ref) || !u2(nargs)) break;
            std::vector<uint16_t> lidos;
            for (uint16_t k = 0; k < nargs; ++k) { uint16_t x = 0; if (!u2(x)) break; lidos.push_back(x); }
            if (b == cp[idx].index1) { mh = ref; estaticos = lidos; break; }
        }
    }
    std::string fabrica;
    if (mh > 0 && mh < cp.size() && cp[mh].tag == 15 && cp[mh].index1 < cp.size()) {
        fabrica = resolver_cp_string(cp, cp[cp[mh].index1].index1);
    }
    if (fabrica != "java/lang/invoke/StringConcatFactory") {
        std::cerr << "Erro: invokedynamic nao suportado (lambdas e referencias a metodos): " << nome_din << desc << "\n";
        ctx.erro_execucao = true;
        return;
    }
    size_t total_slots = 0;
    std::vector<char> tipos = tipos_dos_parametros(desc);
    for (size_t i = 0; i < tipos.size(); ++i) total_slots += (tipos[i] == 'J' || tipos[i] == 'D') ? 2 : 1;
    if (ctx.size() < total_slots) {
        std::cerr << "Erro: pilha insuficiente em invokedynamic\n";
        ctx.erro_execucao = true;
        return;
    }
    std::vector<int32_t> a(total_slots);
    for (size_t i = total_slots; i > 0; --i) a[i - 1] = ctx.pop();

    auto constante = [&](uint16_t k) -> std::u16string {
        if (k == 0 || k >= cp.size()) return u"";
        if (cp[k].tag == 8) return mutf8_para_utf16(resolver_cp_string(cp, cp[k].index1));
        if (cp[k].tag == 1) return mutf8_para_utf16(cp[k].utf8_str);
        if (cp[k].tag == 3) return texto_primitivo('I', static_cast<int32_t>(cp[k].bytes_val));
        if (cp[k].tag == 4) return texto_primitivo('F', static_cast<int32_t>(cp[k].bytes_val));
        if (cp[k].tag == 5) return texto_primitivo('J', static_cast<int32_t>(cp[k].long_bytes_val >> 32), static_cast<int32_t>(cp[k].long_bytes_val));
        if (cp[k].tag == 6) return texto_primitivo('D', static_cast<int32_t>(cp[k].long_bytes_val >> 32), static_cast<int32_t>(cp[k].long_bytes_val));
        return u"";
    };

    std::u16string receita;
    size_t prox_constante = 0;
    if (nome_din == "makeConcatWithConstants" && !estaticos.empty()) {
        receita = constante(estaticos[0]);
        prox_constante = 1;
    } else {
        receita.assign(tipos.size(), u'\1');
    }
    std::u16string r;
    size_t arg = 0;
    for (size_t k = 0; k < receita.size(); ++k) {
        if (receita[k] == u'\1' && arg < tipos.size()) {
            std::u16string t;
            if (!texto_do_parametro(ctx, desc, a, arg, t)) return;
            r += t;
            ++arg;
        } else if (receita[k] == u'\2' && prox_constante < estaticos.size()) {
            r += constante(estaticos[prox_constante++]);
        } else {
            r.push_back(receita[k]);
        }
    }
    ctx.push(alocar_string(r));
}

#endif

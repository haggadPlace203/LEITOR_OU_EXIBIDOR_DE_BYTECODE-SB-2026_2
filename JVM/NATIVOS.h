/*==================================================*/
/*  Informações sobre o desenvolvedor & assinatura  */
/* Carlos Luan Silva Pereira,Luiz Fernando C. Soaris*/
/* Natalia Leal e Enzo Luz -  Eng. Mecatrônica      */
/*       Estudante da Universidade da Brasília      */
/*           Brasília - DF - 01/12/2026             */
/*==================================================*/

/*==================================================*/
/*   Metodos do Java implementados em C++           */
/*   (Object, String, StringBuilder, Math, erros,   */
/*    System.out e classes de Integer, Long etc.)   */
/*   Dispensa os .class da pasta java/lang          */
/*==================================================*/

#ifndef NATIVOS_H
#define NATIVOS_H

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <string>
#include <vector>

#include "METODOS.h"

/*==================================================*/
/*          CONVERSOES ENTRE BITS E NUMEROS         */
/*==================================================*/
inline double bits_para_double(int64_t b) { double d; std::memcpy(&d, &b, sizeof d); return d; }
inline int64_t double_para_bits(double d) { int64_t b; std::memcpy(&b, &d, sizeof b); return b; }
inline float bits_para_float(int64_t b) {
    int32_t i = static_cast<int32_t>(b);
    float f;
    std::memcpy(&f, &i, sizeof f);
    return f;
}
inline int64_t float_para_bits(float f) { int32_t i; std::memcpy(&i, &f, sizeof i); return i; }

// Conversao do Java: NaN vira 0 e valores fora da faixa ficam no limite
inline int32_t java_d2i(double d) {
    if (std::isnan(d)) return 0;
    if (d >= 2147483647.0) return INT32_MAX;
    if (d <= -2147483648.0) return INT32_MIN;
    return static_cast<int32_t>(d);
}
inline int64_t java_d2l(double d) {
    if (std::isnan(d)) return 0;
    if (d >= 9223372036854775807.0) return INT64_MAX;
    if (d <= -9223372036854775808.0) return INT64_MIN;
    return static_cast<int64_t>(d);
}

// Menor numero de digitos que volta ao mesmo valor, no formato do Double.toString
inline std::string formatar_real(double v, bool simples) {
    if (std::isnan(v)) return "NaN";
    if (std::isinf(v)) return v > 0 ? "Infinity" : "-Infinity";
    if (v == 0) return std::signbit(v) ? "-0.0" : "0.0";

    char buf[64];
    const int maximo = simples ? 9 : 17;
    for (int p = 2; p <= maximo; ++p) {
        std::snprintf(buf, sizeof buf, "%.*e", p - 1, v);
        if (simples ? (std::strtof(buf, nullptr) == static_cast<float>(v)) : (std::strtod(buf, nullptr) == v)) break;
    }

    std::string s = buf, sinal, digitos;
    if (s[0] == '-') { sinal = "-"; s.erase(0, 1); }
    size_t pos_e = s.find('e');
    int expoente = std::atoi(s.c_str() + pos_e + 1);
    for (size_t i = 0; i < pos_e; ++i) {
        if (s[i] >= '0' && s[i] <= '9') digitos += s[i];
    }
    while (digitos.size() > 1 && digitos.back() == '0') digitos.pop_back();

    double a = std::fabs(v);
    bool decimal = simples ? (static_cast<float>(a) >= 1e-3f && static_cast<float>(a) < 1e7f) : (a >= 1e-3 && a < 1e7);
    if (decimal) {
        if (expoente < 0) return sinal + "0." + std::string(static_cast<size_t>(-expoente - 1), '0') + digitos;
        size_t inteiros = static_cast<size_t>(expoente) + 1;
        if (digitos.size() <= inteiros) return sinal + digitos + std::string(inteiros - digitos.size(), '0') + ".0";
        return sinal + digitos.substr(0, inteiros) + "." + digitos.substr(inteiros);
    }
    std::string resto = digitos.size() > 1 ? digitos.substr(1) : "0";
    return sinal + digitos.substr(0, 1) + "." + resto + "E" + std::to_string(expoente);
}

inline std::u16string ascii(const std::string& s) { return std::u16string(s.begin(), s.end()); }

inline std::string nome_java(std::string nome) {
    for (char& c : nome) {
        if (c == '/') c = '.';
    }
    return nome;
}

inline std::string hexadecimal(uint32_t v) {
    char buf[16];
    std::snprintf(buf, sizeof buf, "%x", static_cast<unsigned>(v));
    return buf;
}

inline int32_t hash_texto(const std::u16string& s) {
    uint32_t h = 0;
    for (char16_t c : s) h = 31u * h + c;
    return static_cast<int32_t>(h);
}

inline std::u16string texto_de(VMContext& ctx, int32_t ref);

// Chama um metodo sem argumentos (ou com um) sobrescrito pelo usuario. false = nao existe.
inline bool chamar_sobrescrito(VMContext& ctx, int32_t ref, const std::string& nome, const std::string& desc,
                               const std::vector<int32_t>& args, int64_t& retorno) {
    ObjetoHeap* o = obter_objeto(ref);
    if (!o || !o->classe) return false;
    const ClassFile* dono = nullptr;
    const MethodInfo* m = metodo_virtual(o->classe, nome, desc, dono);
    if (!m || !m->code_attr.has_code) return false;

    std::unique_ptr<VMContext> frame(new VMContext(dono, m));
    frame->set_local(0, ref);
    for (size_t i = 0; i < args.size(); ++i) frame->set_local(i + 1, args[i]);
    int32_t exc = 0;
    if (!executar(std::move(frame), retorno, exc)) {
        if (exc) ctx.excecao = exc;
        else ctx.erro_execucao = true;
    }
    return true;
}

inline std::u16string mensagem_de(VMContext& ctx, int32_t ref, bool& nula) {
    int64_t r = 0;
    int32_t msg = 0;
    if (chamar_sobrescrito(ctx, ref, "getLocalizedMessage", "()Ljava/lang/String;", {}, r) ||
        chamar_sobrescrito(ctx, ref, "getMessage", "()Ljava/lang/String;", {}, r)) {
        msg = static_cast<int32_t>(r);
    } else {
        msg = obter_objeto(ref)->mensagem;
    }
    ObjetoHeap* o = obter_objeto(msg);
    nula = (o == nullptr);
    return nula ? std::u16string() : o->texto;
}

// Texto padrao (sem consultar toString() do usuario)
inline std::u16string texto_padrao(VMContext& ctx, int32_t ref) {
    ObjetoHeap* o = obter_objeto(ref);
    if (!o) return u"null";
    const std::string& c = o->classe_nome;
    if (c == "java/lang/String" || c == "java/lang/StringBuilder" || c == "java/lang/StringBuffer") return o->texto;
    if (c == "java/lang/Integer" || c == "java/lang/Short" || c == "java/lang/Byte" || c == "java/lang/Long")
        return ascii(std::to_string(static_cast<long long>(o->valor)));
    if (c == "java/lang/Boolean") return o->valor ? u"true" : u"false";
    if (c == "java/lang/Character") return std::u16string(1, static_cast<char16_t>(o->valor));
    if (c == "java/lang/Double") return ascii(formatar_real(bits_para_double(o->valor), false));
    if (c == "java/lang/Float") return ascii(formatar_real(bits_para_float(o->valor), true));
    if (c == "java/lang/Class") return ascii("class " + nome_java(para_utf8(o->texto)));
    if (eh_subtipo(c, "java/lang/Throwable")) {
        bool nula = true;
        std::u16string msg = mensagem_de(ctx, ref, nula);
        std::u16string r = ascii(nome_java(c));
        if (!nula) r += u": " + msg;
        return r;
    }
    if (eh_subtipo(c, "java/lang/Enum")) {
        ObjetoHeap* nome = obter_objeto(static_cast<int32_t>(o->campos["java/lang/Enum.name"]));
        if (nome) return nome->texto;
    }
    return ascii(nome_java(c) + "@" + hexadecimal(static_cast<uint32_t>(ref)));
}

// String.valueOf(objeto)
inline std::u16string texto_de(VMContext& ctx, int32_t ref) {
    int64_t r = 0;
    if (chamar_sobrescrito(ctx, ref, "toString", "()Ljava/lang/String;", {}, r)) {
        ObjetoHeap* s = obter_objeto(static_cast<int32_t>(r));
        return s ? s->texto : u"null";
    }
    return texto_padrao(ctx, ref);
}

// Converte um valor para texto conforme o tipo do descritor (println, append, concatenacao)
inline std::u16string valor_para_texto(VMContext& ctx, const std::string& tipo, int64_t v) {
    switch (tipo[0]) {
        case 'Z': return (v & 1) ? u"true" : u"false";
        case 'C': return std::u16string(1, static_cast<char16_t>(v));
        case 'B': case 'S': case 'I': return ascii(std::to_string(static_cast<int32_t>(v)));
        case 'J': return ascii(std::to_string(static_cast<long long>(v)));
        case 'F': return ascii(formatar_real(bits_para_float(v), true));
        case 'D': return ascii(formatar_real(bits_para_double(v), false));
        case '[': {
            ObjetoHeap* o = obter_objeto(static_cast<int32_t>(v));
            if (tipo == "[C" && o) {
                std::u16string r;
                for (int64_t e : o->elementos) r += static_cast<char16_t>(e);
                return r;
            }
            return texto_de(ctx, static_cast<int32_t>(v));
        }
        default: return texto_de(ctx, static_cast<int32_t>(v));
    }
}

inline void imprimir(const std::u16string& texto, bool nova_linha, bool erro) {
    std::ostream& out = erro ? std::cerr : std::cout;
    if (saida_limpa()) {
        out << para_utf8(texto);
        if (nova_linha) out << "\n";
    } else {
        out << (erro ? "System.err => {" : "System.out => {") << para_utf8(texto)
            << (nova_linha ? "@0X0A@}\n" : "}");
    }
    out.flush();
}

inline int32_t objeto_stream(bool erro) {
    static int32_t out = 0, err = 0;
    if (!out) {
        out = alocar_objeto("java/io/PrintStream");
        err = alocar_objeto("java/io/PrintStream");
        obter_objeto(err)->valor = 1;
    }
    return erro ? err : out;
}

// Objetos Integer, Long...: o Java reaproveita os valores de -128 a 127
inline int32_t encaixotar(const std::string& classe, int64_t v) {
    static std::unordered_map<std::string, int32_t> cache;
    bool usa_cache = classe == "java/lang/Boolean" ||
                     (classe != "java/lang/Float" && classe != "java/lang/Double" && v >= -128 && v <= 127);
    std::string chave = classe + "#" + std::to_string(static_cast<long long>(v));
    if (usa_cache) {
        auto it = cache.find(chave);
        if (it != cache.end()) return it->second;
    }
    int32_t ref = alocar_objeto(classe);
    obter_objeto(ref)->valor = v;
    if (usa_cache) cache[chave] = ref;
    return ref;
}

inline int32_t objeto_classe(const std::string& nome) {
    static std::unordered_map<std::string, int32_t> tabela;
    auto it = tabela.find(nome);
    if (it != tabela.end()) return it->second;
    int32_t ref = alocar_objeto("java/lang/Class");
    obter_objeto(ref)->texto = de_utf8(nome);
    tabela[nome] = ref;
    return ref;
}

inline bool analisar_inteiro(const std::u16string& s, int64_t minimo, int64_t maximo, int64_t& out) {
    size_t i = 0;
    bool neg = false;
    if (!s.empty() && (s[0] == u'-' || s[0] == u'+')) { neg = s[0] == u'-'; i = 1; }
    if (i >= s.size()) return false;
    uint64_t limite = neg ? static_cast<uint64_t>(-(minimo + 1)) + 1u : static_cast<uint64_t>(maximo);
    uint64_t v = 0;
    for (; i < s.size(); ++i) {
        if (s[i] < u'0' || s[i] > u'9') return false;
        uint64_t d = static_cast<uint64_t>(s[i] - u'0');
        if (v > (limite - d) / 10u) return false;
        v = v * 10u + d;
    }
    out = neg ? static_cast<int64_t>(0u - v) : static_cast<int64_t>(v);
    return true;
}

inline char16_t maiuscula(char16_t c) {
    if ((c >= u'a' && c <= u'z') || (c >= 0xE0 && c <= 0xFE && c != 0xF7)) return static_cast<char16_t>(c - 32);
    return c;
}
inline char16_t minuscula(char16_t c) {
    if ((c >= u'A' && c <= u'Z') || (c >= 0xC0 && c <= 0xDE && c != 0xD7)) return static_cast<char16_t>(c + 32);
    return c;
}

/*==================================================*/
/*                      MATH                        */
/*==================================================*/
inline bool nativo_math(VMContext& ctx, const std::string& nome, const std::string& desc, const std::vector<int64_t>& a,
                        int64_t& ret) {
    if ((nome == "floorDiv" || nome == "floorMod") && (desc == "(II)I" || desc == "(JJ)J")) {
        int64_t x = a[0], y = a[1];
        if (y == 0) { ctx.lancar("java/lang/ArithmeticException", "/ by zero"); return true; }
        int64_t q = (y == -1) ? static_cast<int64_t>(0u - static_cast<uint64_t>(x)) : x / y;
        int64_t r = (y == -1) ? 0 : x % y;
        if (r != 0 && ((r < 0) != (y < 0))) { --q; r += y; }
        ret = (nome == "floorDiv") ? q : r;
        if (desc == "(II)I") ret = static_cast<int32_t>(ret);
        return true;
    }
    if (nome == "abs") {
        if (desc == "(I)I") { int32_t v = static_cast<int32_t>(a[0]); ret = v < 0 ? static_cast<int32_t>(0u - static_cast<uint32_t>(v)) : v; return true; }
        if (desc == "(J)J") { ret = a[0] < 0 ? static_cast<int64_t>(0u - static_cast<uint64_t>(a[0])) : a[0]; return true; }
        if (desc == "(F)F") { ret = float_para_bits(std::fabs(bits_para_float(a[0]))); return true; }
        if (desc == "(D)D") { ret = double_para_bits(std::fabs(bits_para_double(a[0]))); return true; }
    }
    if (nome == "max" || nome == "min") {
        bool max = nome == "max";
        if (desc == "(II)I") {
            int32_t x = static_cast<int32_t>(a[0]), y = static_cast<int32_t>(a[1]);
            ret = (max ? x > y : x < y) ? x : y;
            return true;
        }
        if (desc == "(JJ)J") { ret = (max ? a[0] > a[1] : a[0] < a[1]) ? a[0] : a[1]; return true; }
        if (desc == "(FF)F" || desc == "(DD)D") {
            bool f = desc == "(FF)F";
            double x = f ? bits_para_float(a[0]) : bits_para_double(a[0]);
            double y = f ? bits_para_float(a[1]) : bits_para_double(a[1]);
            double r;
            if (std::isnan(x) || std::isnan(y)) r = std::numeric_limits<double>::quiet_NaN();
            else if (x == y) r = (std::signbit(x) == max) ? y : x; // -0.0 < 0.0
            else r = (max ? x > y : x < y) ? x : y;
            ret = f ? float_para_bits(static_cast<float>(r)) : double_para_bits(r);
            return true;
        }
    }
    if (desc == "(D)D") {
        double x = bits_para_double(a[0]), r;
        if (nome == "sqrt") r = std::sqrt(x);
        else if (nome == "cbrt") r = std::cbrt(x);
        else if (nome == "floor") r = std::floor(x);
        else if (nome == "ceil") r = std::ceil(x);
        else if (nome == "rint") r = std::nearbyint(x);
        else if (nome == "sin") r = std::sin(x);
        else if (nome == "cos") r = std::cos(x);
        else if (nome == "tan") r = std::tan(x);
        else if (nome == "asin") r = std::asin(x);
        else if (nome == "acos") r = std::acos(x);
        else if (nome == "atan") r = std::atan(x);
        else if (nome == "exp") r = std::exp(x);
        else if (nome == "log") r = std::log(x);
        else if (nome == "log10") r = std::log10(x);
        else if (nome == "signum") r = (x > 0) ? 1.0 : (x < 0 ? -1.0 : x);
        else if (nome == "toRadians") r = x / 180.0 * 3.14159265358979323846;
        else if (nome == "toDegrees") r = x * 180.0 / 3.14159265358979323846;
        else return false;
        ret = double_para_bits(r);
        return true;
    }
    if (desc == "(DD)D") {
        double x = bits_para_double(a[0]), y = bits_para_double(a[1]), r;
        if (nome == "pow") {
            r = (std::isnan(y) || (std::fabs(x) == 1.0 && std::isinf(y))) ? std::numeric_limits<double>::quiet_NaN()
                                                                          : std::pow(x, y);
        } else if (nome == "atan2") r = std::atan2(x, y);
        else if (nome == "hypot") r = std::hypot(x, y);
        else return false;
        ret = double_para_bits(r);
        return true;
    }
    if (nome == "round") {
        double x = (desc == "(F)I") ? bits_para_float(a[0]) : bits_para_double(a[0]);
        double r = std::floor(x);
        if (x - r >= 0.5) r += 1.0;
        ret = (desc == "(F)I") ? java_d2i(r) : java_d2l(r);
        return true;
    }
    if (nome == "random" && desc == "()D") {
        ret = double_para_bits(std::rand() / (static_cast<double>(RAND_MAX) + 1.0));
        return true;
    }
    return false;
}

/*==================================================*/
/*           STRING e STRINGBUILDER                 */
/*==================================================*/
inline bool indice_invalido(VMContext& ctx, int64_t i, int64_t limite) {
    if (i >= 0 && i < limite) return false;
    ctx.lancar("java/lang/StringIndexOutOfBoundsException",
               "Index " + std::to_string(i) + " out of bounds for length " + std::to_string(limite));
    return true;
}

// Metodos de leitura comuns a String e StringBuilder
inline bool nativo_leitura_texto(VMContext& ctx, const std::u16string s, const std::string& nome,
                                 const std::string& desc, const std::vector<int64_t>& a, int64_t& ret) {
    const int64_t n = static_cast<int64_t>(s.size());
    auto texto_arg = [&](size_t k, std::u16string& out) {
        ObjetoHeap* o = obter_objeto(static_cast<int32_t>(a[k]));
        if (!o) { ctx.lancar("java/lang/NullPointerException"); return false; }
        out = o->texto;
        return true;
    };
    std::u16string t;

    if (nome == "length") { ret = n; return true; }
    if (nome == "isEmpty") { ret = s.empty(); return true; }
    if (nome == "charAt") {
        if (!indice_invalido(ctx, a[0], n)) ret = s[static_cast<size_t>(a[0])];
        return true;
    }
    if (nome == "substring" || nome == "subSequence") {
        int64_t ini = a[0], fim = (a.size() > 1) ? a[1] : n;
        if (ini < 0 || fim > n || ini > fim) {
            ctx.lancar("java/lang/StringIndexOutOfBoundsException",
                       "begin " + std::to_string(ini) + ", end " + std::to_string(fim) + ", length " + std::to_string(n));
            return true;
        }
        ret = nova_string(s.substr(static_cast<size_t>(ini), static_cast<size_t>(fim - ini)));
        return true;
    }
    if (nome == "indexOf" || nome == "lastIndexOf") {
        bool ultimo = nome == "lastIndexOf";
        if (desc[1] == 'I') t = std::u16string(1, static_cast<char16_t>(a[0]));
        else if (!texto_arg(0, t)) return true;
        int64_t de = (a.size() > 1) ? a[1] : (ultimo ? n : 0);
        size_t pos;
        if (ultimo) pos = de < 0 ? std::u16string::npos : s.rfind(t, static_cast<size_t>(de));
        else pos = s.find(t, de < 0 ? 0 : static_cast<size_t>(de));
        ret = (pos == std::u16string::npos) ? -1 : static_cast<int64_t>(pos);
        return true;
    }
    return false;
}

inline bool nativo_string(VMContext& ctx, int32_t recv, const std::string& nome, const std::string& desc,
                          const std::vector<std::string>& tipos, const std::vector<int64_t>& a, int64_t& ret) {
    ObjetoHeap* eu = obter_objeto(recv);
    if (nome == "<init>") {
        if (desc == "()V") return true;
        if (desc == "([C)V" || desc == "(Ljava/lang/String;)V" || desc == "(Ljava/lang/StringBuilder;)V") {
            if (!obter_objeto(static_cast<int32_t>(a[0]))) ctx.lancar("java/lang/NullPointerException");
            else eu->texto = valor_para_texto(ctx, tipos[0], a[0]);
            return true;
        }
        return false;
    }
    const std::u16string s = eu->texto;
    if (nativo_leitura_texto(ctx, s, nome, desc, a, ret)) return true;

    ObjetoHeap* outro = a.empty() ? nullptr : obter_objeto(static_cast<int32_t>(a[0]));
    if (nome == "equals") { ret = outro && outro->classe_nome == "java/lang/String" && outro->texto == s; return true; }
    if (nome == "hashCode") { ret = hash_texto(s); return true; }
    if (nome == "toString" || nome == "intern") {
        ret = (nome == "intern") ? string_literal(s) : recv;
        return true;
    }
    if (nome == "toUpperCase" || nome == "toLowerCase") {
        std::u16string r = s;
        for (char16_t& c : r) c = (nome == "toUpperCase") ? maiuscula(c) : minuscula(c);
        ret = nova_string(r);
        return true;
    }
    if (nome == "trim") {
        size_t i = 0, f = s.size();
        while (i < f && s[i] <= u' ') ++i;
        while (f > i && s[f - 1] <= u' ') --f;
        ret = nova_string(s.substr(i, f - i));
        return true;
    }
    if (nome == "toCharArray") {
        int32_t arr = alocar_array("[C", static_cast<int32_t>(s.size()));
        for (size_t i = 0; i < s.size(); ++i) obter_objeto(arr)->elementos[i] = s[i];
        ret = arr;
        return true;
    }
    if (nome == "replace" && desc == "(CC)Ljava/lang/String;") {
        std::u16string r = s;
        for (char16_t& c : r) {
            if (c == static_cast<char16_t>(a[0])) c = static_cast<char16_t>(a[1]);
        }
        ret = nova_string(r);
        return true;
    }
    if (nome == "compareTo" || nome == "equalsIgnoreCase" || nome == "concat" || nome == "contains" ||
        nome == "startsWith" || nome == "endsWith") {
        if (!outro) {
            if (nome == "equalsIgnoreCase") ret = 0;
            else ctx.lancar("java/lang/NullPointerException");
            return true;
        }
        const std::u16string t = outro->texto;
        if (nome == "concat") ret = nova_string(s + t);
        else if (nome == "contains") ret = s.find(t) != std::u16string::npos;
        else if (nome == "startsWith") {
            size_t de = a.size() > 1 ? static_cast<size_t>(a[1]) : 0;
            ret = de <= s.size() && s.compare(de, t.size(), t) == 0;
        } else if (nome == "endsWith") ret = t.size() <= s.size() && s.compare(s.size() - t.size(), t.size(), t) == 0;
        else if (nome == "equalsIgnoreCase") {
            ret = s.size() == t.size();
            for (size_t i = 0; ret && i < s.size(); ++i) ret = minuscula(maiuscula(s[i])) == minuscula(maiuscula(t[i]));
        } else {
            size_t i = 0;
            while (i < s.size() && i < t.size() && s[i] == t[i]) ++i;
            if (i < s.size() && i < t.size()) ret = static_cast<int32_t>(s[i]) - static_cast<int32_t>(t[i]);
            else ret = static_cast<int32_t>(s.size()) - static_cast<int32_t>(t.size());
        }
        return true;
    }
    return false;
}

inline bool nativo_builder(VMContext& ctx, int32_t recv, const std::string& nome, const std::string& desc,
                           const std::vector<std::string>& tipos, const std::vector<int64_t>& a, int64_t& ret) {
    ObjetoHeap* eu = obter_objeto(recv);
    if (nome == "<init>") {
        if (desc == "()V" || desc == "(I)V") return true;
        if (!obter_objeto(static_cast<int32_t>(a[0]))) ctx.lancar("java/lang/NullPointerException");
        else eu->texto = texto_de(ctx, static_cast<int32_t>(a[0]));
        return true;
    }
    if (nome == "append" && a.size() == 1) {
        std::u16string t = valor_para_texto(ctx, tipos[0], a[0]);
        eu->texto += t;
        if (eu->texto.size() > LIMITE_ELEMENTOS) throw std::bad_alloc();
        ret = recv;
        return true;
    }
    if (nome == "toString") { ret = nova_string(eu->texto); return true; }
    if (nativo_leitura_texto(ctx, eu->texto, nome, desc, a, ret)) return true;

    const int64_t n = static_cast<int64_t>(eu->texto.size());
    if (nome == "reverse") {
        std::u16string r(eu->texto.rbegin(), eu->texto.rend());
        for (size_t i = 0; i + 1 < r.size(); ++i) { // mantem pares substitutos
            if (r[i] >= 0xDC00 && r[i] <= 0xDFFF && r[i + 1] >= 0xD800 && r[i + 1] <= 0xDBFF) std::swap(r[i], r[i + 1]);
        }
        eu->texto = r;
        ret = recv;
        return true;
    }
    if (nome == "insert" && a.size() == 2) {
        if (indice_invalido(ctx, a[0], n + 1)) return true;
        std::u16string t = valor_para_texto(ctx, tipos[1], a[1]);
        eu->texto.insert(static_cast<size_t>(a[0]), t);
        ret = recv;
        return true;
    }
    if (nome == "deleteCharAt") {
        if (indice_invalido(ctx, a[0], n)) return true;
        eu->texto.erase(static_cast<size_t>(a[0]), 1);
        ret = recv;
        return true;
    }
    if (nome == "delete") {
        int64_t fim = a[1] > n ? n : a[1];
        if (a[0] < 0 || a[0] > fim) { indice_invalido(ctx, a[0], n); return true; }
        eu->texto.erase(static_cast<size_t>(a[0]), static_cast<size_t>(fim - a[0]));
        ret = recv;
        return true;
    }
    if (nome == "setCharAt") {
        if (!indice_invalido(ctx, a[0], n)) eu->texto[static_cast<size_t>(a[0])] = static_cast<char16_t>(a[1]);
        return true;
    }
    return false;
}

/*==================================================*/
/*        Integer, Long, Double, Character...       */
/*==================================================*/
inline bool nativo_wrapper_estatico(VMContext& ctx, const std::string& classe, const std::string& nome,
                                    const std::string& desc, const std::vector<std::string>& tipos,
                                    const std::vector<int64_t>& a, int64_t& ret) {
    const std::string curto = classe.substr(10); // depois de "java/lang/"
    const char tipo = curto == "Integer" ? 'I' : curto == "Long" ? 'J' : curto == "Double" ? 'D' :
                      curto == "Float" ? 'F' : curto == "Boolean" ? 'Z' : curto == "Character" ? 'C' :
                      curto == "Byte" ? 'B' : 'S';

    if (nome == "valueOf" && tipos.size() == 1 && tipos[0][0] == tipo) { ret = encaixotar(classe, a[0]); return true; }

    bool parse = nome.compare(0, 5, "parse") == 0 || (nome == "valueOf" && desc.compare(0, 19, "(Ljava/lang/String;") == 0);
    if (parse && tipos.size() == 1) {
        ObjetoHeap* s = obter_objeto(static_cast<int32_t>(a[0]));
        int64_t v = 0;
        bool ok = false;
        if (tipo == 'Z') {
            ok = true;
            v = s && s->texto.size() == 4 && minuscula(s->texto[0]) == u't' && minuscula(s->texto[1]) == u'r' &&
                minuscula(s->texto[2]) == u'u' && minuscula(s->texto[3]) == u'e';
        } else if (!s) {
            ctx.lancar(tipo == 'D' || tipo == 'F' ? "java/lang/NullPointerException" : "java/lang/NumberFormatException",
                       "Cannot parse null string: null");
            return true;
        } else if (tipo == 'D' || tipo == 'F') {
            std::string t = para_utf8(s->texto);
            char* fim = nullptr;
            double d = std::strtod(t.c_str(), &fim);
            ok = !t.empty() && fim != t.c_str() && *fim == '\0';
            v = tipo == 'D' ? double_para_bits(d) : float_para_bits(std::strtof(t.c_str(), nullptr));
        } else {
            int64_t minimo = tipo == 'I' ? INT32_MIN : tipo == 'J' ? INT64_MIN : tipo == 'B' ? -128 : -32768;
            int64_t maximo = tipo == 'I' ? INT32_MAX : tipo == 'J' ? INT64_MAX : tipo == 'B' ? 127 : 32767;
            ok = analisar_inteiro(s->texto, minimo, maximo, v);
        }
        if (!ok) {
            ctx.lancar("java/lang/NumberFormatException", "For input string: \"" + para_utf8(s->texto) + "\"");
            return true;
        }
        ret = (nome == "valueOf") ? encaixotar(classe, v) : v;
        return true;
    }

    if (nome == "toString" && tipos.size() == 1) { ret = nova_string(valor_para_texto(ctx, tipos[0], a[0])); return true; }
    if (nome == "compare" && a.size() == 2) {
        if (tipo == 'D' || tipo == 'F') {
            double x = tipo == 'D' ? bits_para_double(a[0]) : bits_para_float(a[0]);
            double y = tipo == 'D' ? bits_para_double(a[1]) : bits_para_float(a[1]);
            ret = x < y ? -1 : x > y ? 1 : 0;
        } else {
            ret = a[0] < a[1] ? -1 : a[0] > a[1] ? 1 : 0;
        }
        return true;
    }
    if ((curto == "Integer" || curto == "Long") && (nome == "sum" || nome == "max" || nome == "min") && a.size() == 2) {
        if (nome == "sum") ret = static_cast<int64_t>(static_cast<uint64_t>(a[0]) + static_cast<uint64_t>(a[1]));
        else ret = ((nome == "max") == (a[0] > a[1])) ? a[0] : a[1];
        if (tipo == 'I') ret = static_cast<int32_t>(ret);
        return true;
    }
    if ((curto == "Integer" || curto == "Long") && (nome == "toHexString" || nome == "toBinaryString")) {
        uint64_t u = tipo == 'I' ? static_cast<uint32_t>(a[0]) : static_cast<uint64_t>(a[0]);
        unsigned base = nome == "toHexString" ? 16u : 2u;
        std::string r;
        do { r.insert(r.begin(), "0123456789abcdef"[u % base]); u /= base; } while (u);
        ret = nova_string(ascii(r));
        return true;
    }
    if ((curto == "Double" || curto == "Float") && a.size() == 1) {
        double x = tipo == 'D' ? bits_para_double(a[0]) : bits_para_float(a[0]);
        if (nome == "isNaN") { ret = std::isnan(x); return true; }
        if (nome == "isInfinite") { ret = std::isinf(x); return true; }
    }
    if (curto == "Character" && a.size() == 1) {
        char16_t c = static_cast<char16_t>(a[0]);
        bool digito = c >= u'0' && c <= u'9';
        bool letra = maiuscula(c) != c || minuscula(c) != c;
        if (nome == "isDigit") { ret = digito; return true; }
        if (nome == "isLetter") { ret = letra; return true; }
        if (nome == "isLetterOrDigit") { ret = letra || digito; return true; }
        if (nome == "isUpperCase") { ret = minuscula(c) != c; return true; }
        if (nome == "isLowerCase") { ret = maiuscula(c) != c; return true; }
        if (nome == "isWhitespace") { ret = c == u' ' || (c >= 9 && c <= 13); return true; }
        if (nome == "toUpperCase") { ret = maiuscula(c); return true; }
        if (nome == "toLowerCase") { ret = minuscula(c); return true; }
    }
    return false;
}

/*==================================================*/
/*              DESPACHO DOS NATIVOS                */
/*   recv == 0 em metodos static                    */
/*   Retorna false se o metodo nao e suportado      */
/*==================================================*/
inline bool chamar_nativo(VMContext& ctx, const std::string& classe, const std::string& nome, const std::string& desc,
                          const std::vector<std::string>& tipos, int32_t recv, const std::vector<int64_t>& a,
                          int64_t& ret) {
    ret = 0;
    if (recv == 0) {
        if (classe == "java/lang/Math" || classe == "java/lang/StrictMath") return nativo_math(ctx, nome, desc, a, ret);
        if (classe == "java/util/Objects") {
            if (nome == "requireNonNull" && a.size() == 1) {
                if (!a[0]) ctx.lancar("java/lang/NullPointerException");
                ret = a[0];
                return true;
            }
            if (nome == "isNull" || nome == "nonNull") { ret = (a[0] == 0) == (nome == "isNull"); return true; }
            return false;
        }
        if (classe == "java/lang/System") {
            if (nome == "currentTimeMillis" || nome == "nanoTime") {
                auto t = std::chrono::system_clock::now().time_since_epoch();
                ret = nome == "nanoTime" ? std::chrono::duration_cast<std::chrono::nanoseconds>(t).count()
                                         : std::chrono::duration_cast<std::chrono::milliseconds>(t).count();
                return true;
            }
            if (nome == "exit") {
                std::cout.flush();
                std::exit(static_cast<int>(a[0]));
            }
            if (nome == "identityHashCode") { ret = static_cast<int32_t>(a[0]); return true; }
            if (nome == "arraycopy") {
                ObjetoHeap* de = obter_objeto(static_cast<int32_t>(a[0]));
                ObjetoHeap* para = obter_objeto(static_cast<int32_t>(a[2]));
                if (!de || !para) { ctx.lancar("java/lang/NullPointerException"); return true; }
                if (de->classe_nome[0] != '[' || para->classe_nome[0] != '[') {
                    ctx.lancar("java/lang/ArrayStoreException");
                    return true;
                }
                int64_t i = a[1], j = a[3], n = a[4];
                if (i < 0 || j < 0 || n < 0 || i + n > static_cast<int64_t>(de->elementos.size()) ||
                    j + n > static_cast<int64_t>(para->elementos.size())) {
                    ctx.lancar("java/lang/ArrayIndexOutOfBoundsException", "arraycopy: out of bounds");
                    return true;
                }
                std::vector<int64_t> tmp(de->elementos.begin() + i, de->elementos.begin() + i + n);
                for (int64_t k = 0; k < n; ++k) para->elementos[static_cast<size_t>(j + k)] = tmp[static_cast<size_t>(k)];
                return true;
            }
            return false;
        }
        if (classe == "java/lang/Enum" && nome == "valueOf" && a.size() == 2) {
            ObjetoHeap* tipo_enum = obter_objeto(static_cast<int32_t>(a[0]));
            ObjetoHeap* pedido = obter_objeto(static_cast<int32_t>(a[1]));
            if (!tipo_enum || !pedido) { ctx.lancar("java/lang/NullPointerException"); return true; }
            const std::string dono = para_utf8(tipo_enum->texto), constante = para_utf8(pedido->texto);
            const ClassFile* c = classe_usuario(dono);
            if (c && inicializar_classe(&ctx, c)) {
                for (const auto& f : c->fields) {
                    if ((f.access_flags & 0x4000) && f.name == constante) { // ACC_ENUM
                        ret = obter_estaticos()[c->this_class_name + "." + constante];
                        return true;
                    }
                }
            }
            if (!ctx.excecao) {
                ctx.lancar("java/lang/IllegalArgumentException", "No enum constant " + nome_java(dono) + "." + constante);
            }
            return true;
        }
        if (classe == "java/lang/String") {
            if (nome == "valueOf" && tipos.size() == 1) {
                ret = nova_string(valor_para_texto(ctx, tipos[0], a[0]));
                return true;
            }
            return false;
        }
        if (classe == "java/lang/Integer" || classe == "java/lang/Long" || classe == "java/lang/Double" ||
            classe == "java/lang/Float" || classe == "java/lang/Boolean" || classe == "java/lang/Character" ||
            classe == "java/lang/Byte" || classe == "java/lang/Short") {
            return nativo_wrapper_estatico(ctx, classe, nome, desc, tipos, a, ret);
        }
        return false;
    }

    ObjetoHeap* eu = obter_objeto(recv);
    if (!eu) return false;
    const std::string tipo = eu->classe_nome;

    if (tipo == "java/io/PrintStream") {
        if (nome == "println" || nome == "print") {
            std::u16string t = tipos.empty() ? std::u16string() : valor_para_texto(ctx, tipos[0], a[0]);
            if (!ctx.excecao && !ctx.erro_execucao) imprimir(t, nome == "println", eu->valor != 0);
            return true;
        }
        if (nome == "flush") return true;
        return false;
    }
    if (tipo == "java/lang/String") {
        if (nativo_string(ctx, recv, nome, desc, tipos, a, ret)) return true;
    } else if (tipo == "java/lang/StringBuilder" || tipo == "java/lang/StringBuffer") {
        if (nativo_builder(ctx, recv, nome, desc, tipos, a, ret)) return true;
    } else if (tipo.compare(0, 10, "java/lang/") == 0 &&
               (eh_subtipo(tipo, "java/lang/Number") || tipo == "java/lang/Boolean" || tipo == "java/lang/Character")) {
        if (nome == "<init>" && a.size() == 1) { eu->valor = a[0]; return true; }
        char meu = tipo == "java/lang/Double" ? 'D' : tipo == "java/lang/Float" ? 'F' : 'I';
        double d = meu == 'D' ? bits_para_double(eu->valor) : meu == 'F' ? bits_para_float(eu->valor)
                                                                          : static_cast<double>(eu->valor);
        if (nome == "intValue") { ret = meu == 'I' ? static_cast<int32_t>(eu->valor) : java_d2i(d); return true; }
        if (nome == "longValue") { ret = meu == 'I' ? eu->valor : java_d2l(d); return true; }
        if (nome == "shortValue") { ret = static_cast<int16_t>(meu == 'I' ? eu->valor : java_d2i(d)); return true; }
        if (nome == "byteValue") { ret = static_cast<int8_t>(meu == 'I' ? eu->valor : java_d2i(d)); return true; }
        if (nome == "doubleValue") { ret = double_para_bits(d); return true; }
        if (nome == "floatValue") { ret = float_para_bits(static_cast<float>(d)); return true; }
        if (nome == "booleanValue" || nome == "charValue") { ret = eu->valor; return true; }
        ObjetoHeap* o = a.empty() ? nullptr : obter_objeto(static_cast<int32_t>(a[0]));
        if (nome == "equals") { ret = o && o->classe_nome == tipo && o->valor == eu->valor; return true; }
        if (nome == "compareTo") {
            if (!o) { ctx.lancar("java/lang/NullPointerException"); return true; }
            double e = meu == 'D' ? bits_para_double(o->valor) : meu == 'F' ? bits_para_float(o->valor)
                                                                              : static_cast<double>(o->valor);
            ret = d < e ? -1 : d > e ? 1 : 0;
            return true;
        }
        if (nome == "hashCode") {
            if (tipo == "java/lang/Boolean") ret = eu->valor ? 1231 : 1237;
            else if (tipo == "java/lang/Long" || tipo == "java/lang/Double")
                ret = static_cast<int32_t>(static_cast<uint64_t>(eu->valor) ^ (static_cast<uint64_t>(eu->valor) >> 32));
            else ret = static_cast<int32_t>(eu->valor);
            return true;
        }
    } else if (tipo == "java/lang/Class") {
        const std::string n = para_utf8(eu->texto);
        if (nome == "getName") { ret = nova_string(de_utf8(nome_java(n))); return true; }
        if (nome == "getSimpleName") {
            size_t p = n.find_last_of("/$");
            ret = nova_string(de_utf8(p == std::string::npos ? n : n.substr(p + 1)));
            return true;
        }
        if (nome == "desiredAssertionStatus") return true;
    } else if (eh_subtipo(tipo, "java/lang/Throwable")) {
        if (nome == "<init>") {
            size_t k = 0;
            if (k < tipos.size() && (tipos[k] == "Ljava/lang/String;" || tipos[k] == "Ljava/lang/Object;")) {
                if (tipos[k] == "Ljava/lang/Object;") eu->mensagem = nova_string(texto_de(ctx, static_cast<int32_t>(a[k])));
                else eu->mensagem = static_cast<int32_t>(a[k]);
                ++k;
            }
            if (k < tipos.size() && tipos[k] == "Ljava/lang/Throwable;") {
                eu->causa = static_cast<int32_t>(a[k]);
                if (k == 0 && eu->causa) eu->mensagem = nova_string(texto_de(ctx, eu->causa));
            }
            return true;
        }
        if (nome == "getMessage") { ret = eu->mensagem; return true; }
        if (nome == "getLocalizedMessage") {
            if (!chamar_sobrescrito(ctx, recv, "getMessage", "()Ljava/lang/String;", {}, ret)) ret = eu->mensagem;
            return true;
        }
        if (nome == "getCause") { ret = eu->causa; return true; }
        if (nome == "printStackTrace" && a.empty()) {
            std::cerr << para_utf8(texto_de(ctx, recv)) << "\n";
            return true;
        }
    } else if (eh_subtipo(tipo, "java/lang/Enum")) {
        if (nome == "<init>" && a.size() == 2) {
            eu->campos["java/lang/Enum.name"] = a[0];
            eu->campos["java/lang/Enum.ordinal"] = a[1];
            return true;
        }
        if (nome == "ordinal") { ret = eu->campos["java/lang/Enum.ordinal"]; return true; }
        if (nome == "name") { ret = eu->campos["java/lang/Enum.name"]; return true; }
        if (nome == "compareTo") {
            ObjetoHeap* o = obter_objeto(static_cast<int32_t>(a[0]));
            if (!o) { ctx.lancar("java/lang/NullPointerException"); return true; }
            ret = eu->campos["java/lang/Enum.ordinal"] - o->campos["java/lang/Enum.ordinal"];
            return true;
        }
    }

    // Metodos herdados de Object
    if (nome == "<init>") return classe == "java/lang/Object";
    if (nome == "hashCode") { ret = recv; return true; }
    if (nome == "equals" && a.size() == 1) { ret = recv == a[0]; return true; }
    if (nome == "toString" && a.empty()) { ret = nova_string(texto_padrao(ctx, recv)); return true; }
    if (nome == "getClass") { ret = objeto_classe(tipo); return true; }
    if (nome == "clone" && tipo[0] == '[') {
        int32_t copia = alocar_array(tipo, static_cast<int32_t>(eu->elementos.size()));
        obter_objeto(copia)->elementos = obter_objeto(recv)->elementos;
        ret = copia;
        return true;
    }
    return false;
}

#endif

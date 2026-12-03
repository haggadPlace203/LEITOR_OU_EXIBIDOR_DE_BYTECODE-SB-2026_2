#ifndef FORMATO_H
#define FORMATO_H

/* Conversoes de texto (UTF-8 modificado da JVM <-> UTF-16 <-> UTF-8) e
   formatacao de numeros no mesmo estilo do Java. */

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

// UTF-8 modificado (Constant Pool) para UTF-16 (representacao de String em Java)
inline std::u16string mutf8_para_utf16(const std::string& s) {
    std::u16string r;
    size_t i = 0, n = s.size();
    while (i < n) {
        uint8_t a = static_cast<uint8_t>(s[i]);
        if (a < 0x80) {
            r.push_back(a);
            i += 1;
        } else if ((a & 0xE0) == 0xC0 && i + 1 < n) {
            r.push_back(static_cast<char16_t>(((a & 0x1F) << 6) | (static_cast<uint8_t>(s[i + 1]) & 0x3F)));
            i += 2;
        } else if ((a & 0xF0) == 0xE0 && i + 2 < n) {
            r.push_back(static_cast<char16_t>(((a & 0x0F) << 12) |
                        ((static_cast<uint8_t>(s[i + 1]) & 0x3F) << 6) |
                         (static_cast<uint8_t>(s[i + 2]) & 0x3F)));
            i += 3;
        } else {
            r.push_back(0xFFFD);
            i += 1;
        }
    }
    return r;
}

// UTF-16 para UTF-8 (saida no terminal); surrogate sem par vira '?', como no Java
inline std::string utf16_para_utf8(const std::u16string& s) {
    std::string r;
    for (size_t i = 0; i < s.size(); ++i) {
        uint32_t c = s[i];
        if (c >= 0xD800 && c <= 0xDBFF && i + 1 < s.size() && s[i + 1] >= 0xDC00 && s[i + 1] <= 0xDFFF) {
            c = 0x10000 + ((c - 0xD800) << 10) + (s[i + 1] - 0xDC00);
            ++i;
        } else if (c >= 0xD800 && c <= 0xDFFF) {
            c = '?';
        }
        if (c < 0x80) {
            r.push_back(static_cast<char>(c));
        } else if (c < 0x800) {
            r.push_back(static_cast<char>(0xC0 | (c >> 6)));
            r.push_back(static_cast<char>(0x80 | (c & 0x3F)));
        } else if (c < 0x10000) {
            r.push_back(static_cast<char>(0xE0 | (c >> 12)));
            r.push_back(static_cast<char>(0x80 | ((c >> 6) & 0x3F)));
            r.push_back(static_cast<char>(0x80 | (c & 0x3F)));
        } else {
            r.push_back(static_cast<char>(0xF0 | (c >> 18)));
            r.push_back(static_cast<char>(0x80 | ((c >> 12) & 0x3F)));
            r.push_back(static_cast<char>(0x80 | ((c >> 6) & 0x3F)));
            r.push_back(static_cast<char>(0x80 | (c & 0x3F)));
        }
    }
    return r;
}

inline std::u16string ascii_para_utf16(const std::string& s) {
    return std::u16string(s.begin(), s.end());
}

/* Double.toString e Float.toString do Java 8 (algoritmo de
   sun.misc.FloatingDecimal). Ele nem sempre produz a menor quantidade de
   digitos, por isso printf/strtod nao bastam. Usa um inteiro grande minimo. */

struct InteiroGrande {
    std::vector<uint32_t> p; // palavras de 32 bits, da menos para a mais significativa

    explicit InteiroGrande(uint64_t v = 0) {
        while (v) { p.push_back(static_cast<uint32_t>(v)); v >>= 32; }
    }
    void multiplicar(uint32_t k) {
        uint64_t vai = 0;
        for (size_t i = 0; i < p.size(); ++i) {
            uint64_t r = static_cast<uint64_t>(p[i]) * k + vai;
            p[i] = static_cast<uint32_t>(r);
            vai = r >> 32;
        }
        if (vai) p.push_back(static_cast<uint32_t>(vai));
    }
    void potencias(int cinco, int dois) {
        for (int i = 0; i < cinco; ++i) multiplicar(5);
        for (int i = 0; i < dois; ++i) multiplicar(2);
    }
    InteiroGrande soma(const InteiroGrande& o) const {
        InteiroGrande r;
        uint64_t vai = 0;
        for (size_t i = 0; i < p.size() || i < o.p.size() || vai; ++i) {
            uint64_t s = vai + (i < p.size() ? p[i] : 0) + static_cast<uint64_t>(i < o.p.size() ? o.p[i] : 0);
            r.p.push_back(static_cast<uint32_t>(s));
            vai = s >> 32;
        }
        return r;
    }
    void subtrair(const InteiroGrande& o) { // exige *this >= o
        int64_t empresta = 0;
        for (size_t i = 0; i < p.size(); ++i) {
            int64_t d = static_cast<int64_t>(p[i]) - (i < o.p.size() ? o.p[i] : 0) - empresta;
            empresta = d < 0;
            p[i] = static_cast<uint32_t>(d);
        }
        while (!p.empty() && p.back() == 0) p.pop_back();
    }
    int comparar(const InteiroGrande& o) const {
        if (p.size() != o.p.size()) return p.size() < o.p.size() ? -1 : 1;
        for (size_t i = p.size(); i > 0; --i) {
            if (p[i - 1] != o.p[i - 1]) return p[i - 1] < o.p[i - 1] ? -1 : 1;
        }
        return 0;
    }
};

// Digitos decimais de um valor finito, positivo e diferente de zero:
// valor = 0.d1d2d3... * 10^expoente
inline void digitos_java(uint64_t fracao, int exp_binario, int bits_significativos,
                         std::string& digitos, int& expoente) {
    // 'fracao' tem o bit implicito na posicao 52
    int zeros = 0;
    while (!((fracao >> zeros) & 1)) ++zeros;
    const int bits_fracao = 53 - zeros;
    const int bits_pequenos = bits_fracao - exp_binario - 1 > 0 ? bits_fracao - exp_binario - 1 : 0;

    // Atalho para valores inteiros que cabem em 64 bits
    if (exp_binario <= 62 && exp_binario >= -21 && bits_pequenos == 0) {
        int insignificantes = 0;
        int sobra = exp_binario - bits_significativos - 1;
        if (exp_binario > bits_significativos && sobra > 1) {
            insignificantes = static_cast<int>(sobra * 0.30102999566398120);
        }
        uint64_t v = exp_binario >= 52 ? fracao << (exp_binario - 52) : fracao >> (52 - exp_binario);
        int deslocamento = 0;
        if (insignificantes) {
            uint64_t pot = 1;
            for (int i = 0; i < insignificantes; ++i) pot *= 10;
            uint64_t resto = v % pot;
            v /= pot;
            deslocamento = insignificantes;
            if (resto >= (pot >> 1)) ++v;
        }
        std::string s = std::to_string(static_cast<unsigned long long>(v));
        expoente = deslocamento + static_cast<int>(s.size());
        while (s.size() > 1 && s[s.size() - 1] == '0') s.erase(s.size() - 1);
        digitos = s;
        return;
    }

    // Estimativa do expoente decimal
    double d2 = 0;
    uint64_t um = (static_cast<uint64_t>(0x3FF) << 52) | (fracao & 0x000FFFFFFFFFFFFFULL);
    std::memcpy(&d2, &um, sizeof(d2));
    int exp_dec = static_cast<int>(std::floor((d2 - 1.5) * 0.289529654 + 0.176091259 +
                                              exp_binario * 0.301029995663981));

    int b5 = exp_dec < 0 ? -exp_dec : 0, b2 = b5 + bits_pequenos + exp_binario;
    int s5 = exp_dec > 0 ? exp_dec : 0, s2 = s5 + bits_pequenos;
    int m5 = b5, m2 = b2 - bits_significativos;
    fracao >>= zeros;
    b2 -= bits_fracao - 1;
    int comum = b2 < s2 ? b2 : s2;
    b2 -= comum; s2 -= comum; m2 -= comum;
    if (bits_fracao == 1) m2 -= 1;
    if (m2 < 0) { b2 -= m2; s2 -= m2; m2 = 0; }

    InteiroGrande b(fracao), s(1), m(1);
    b.potencias(b5, b2);
    s.potencias(s5, s2);
    m.potencias(m5, m2);
    InteiroGrande dez_s = s;
    dez_s.multiplicar(10);

    // O Java 8 usa inteiros de 32 bits, de 64 bits ou um inteiro grande, conforme o
    // tamanho dos operandos. Nos dois primeiros casos "b + m" e "m" podem estourar,
    // e o resultado impresso depende disso; reproduzimos o mesmo comportamento.
    auto bits_de_5 = [](int n) { return n < 27 ? static_cast<int>(std::ceil(n * 2.321928094887362)) : n * 3; };
    const int bits_b = bits_fracao + b2 + bits_de_5(b5), bits_s = s2 + 1 + bits_de_5(s5 + 1);
    const int largura = (bits_b < 32 && bits_s < 32) ? 32 : (bits_b < 64 && bits_s < 64) ? 64 : 0;
    const InteiroGrande limite(largura ? static_cast<uint64_t>(1) << (largura - 1) : 0);
    // true se x, truncado em 'largura' bits com sinal, for negativo
    auto negativo = [&](const InteiroGrande& x) -> bool {
        uint64_t v = (x.p.empty() ? 0 : x.p[0]) | (x.p.size() > 1 ? static_cast<uint64_t>(x.p[1]) << 32 : 0);
        return ((v >> (largura - 1)) & 1) != 0;
    };

    bool baixo = false, alto = false;
    auto proximo = [&]() -> int { // q = b / s;  b = 10 * (b % s);  m *= 10
        int q = 0;
        while (b.comparar(s) >= 0) { b.subtrair(s); ++q; }
        b.multiplicar(10);
        m.multiplicar(10);
        if (largura == 0) {
            baixo = b.comparar(m) < 0;
            alto = b.soma(m).comparar(dez_s) >= 0;
        } else {
            baixo = b.comparar(m) < 0;
            InteiroGrande total = b.soma(m);
            alto = !negativo(total) && total.comparar(dez_s) > 0;
        }
        return q;
    };
    digitos.clear();
    int q = proximo();
    if (q == 0 && !alto) --exp_dec;
    else digitos.push_back(static_cast<char>('0' + q));
    if (exp_dec < -3 || exp_dec >= 8) baixo = alto = false; // ao menos 2 digitos
    while (!baixo && !alto) {
        q = proximo();
        if (largura && m.comparar(limite) >= 0) { // como o Java: encerra se "m" deixou de ser > 0
            uint64_t v = (m.p.empty() ? 0 : m.p[0]) | (m.p.size() > 1 ? static_cast<uint64_t>(m.p[1]) << 32 : 0);
            if (largura == 32) v &= 0xFFFFFFFFu;
            if (v == 0 || negativo(m)) baixo = alto = true;
        }
        digitos.push_back(static_cast<char>('0' + q));
    }
    expoente = exp_dec + 1;
    if (alto) {
        int metade = b.soma(b).comparar(dez_s);
        if (!baixo || metade > 0 || (metade == 0 && (digitos[digitos.size() - 1] - '0') % 2 != 0)) {
            size_t i = digitos.size() - 1; // arredonda para cima
            while (digitos[i] == '9' && i > 0) { digitos[i] = '0'; --i; }
            if (digitos[i] == '9') { ++expoente; digitos[0] = '1'; }
            else ++digitos[i];
        }
    }
}

inline std::string formatar_ponto_flutuante(double v, bool eh_float) {
    if (std::isnan(v)) return "NaN";
    if (std::isinf(v)) return v > 0 ? "Infinity" : "-Infinity";
    if (v == 0.0) return std::signbit(v) ? "-0.0" : "0.0";

    uint64_t fracao;
    int exp_binario, bits_significativos;
    if (eh_float) {
        float f = static_cast<float>(v);
        uint32_t bits;
        std::memcpy(&bits, &f, sizeof(bits));
        uint32_t frac = bits & 0x007FFFFF;
        int e = static_cast<int>((bits >> 23) & 0xFF);
        if (e == 0) { // subnormal: normaliza
            bits_significativos = 0;
            while (frac >> bits_significativos) ++bits_significativos;
            e = 1;
            while (!(frac & 0x00800000)) { frac <<= 1; --e; }
        } else {
            frac |= 0x00800000;
            bits_significativos = 24;
        }
        fracao = static_cast<uint64_t>(frac) << 29;
        exp_binario = e - 127;
    } else {
        uint64_t bits;
        std::memcpy(&bits, &v, sizeof(bits));
        fracao = bits & 0x000FFFFFFFFFFFFFULL;
        int e = static_cast<int>((bits >> 52) & 0x7FF);
        if (e == 0) {
            bits_significativos = 0;
            while (fracao >> bits_significativos) ++bits_significativos;
            e = 1;
            while (!(fracao & (1ULL << 52))) { fracao <<= 1; --e; }
        } else {
            fracao |= 1ULL << 52;
            bits_significativos = 53;
        }
        exp_binario = e - 1023;
    }

    std::string d;
    int expoente = 0;
    digitos_java(fracao, exp_binario, bits_significativos, d, expoente);

    std::string r = std::signbit(v) ? "-" : "";
    int n = static_cast<int>(d.size());
    if (expoente > 0 && expoente < 8) {
        if (n <= expoente) r += d + std::string(expoente - n, '0') + ".0";
        else r += d.substr(0, expoente) + "." + d.substr(expoente);
    } else if (expoente <= 0 && expoente > -3) {
        r += "0." + std::string(-expoente, '0') + d;
    } else {
        r += d.substr(0, 1) + "." + (n > 1 ? d.substr(1) : "0") + "E" + std::to_string(expoente - 1);
    }
    return r;
}

inline float bits_para_float(uint32_t b) { float f; std::memcpy(&f, &b, sizeof(f)); return f; }
inline double bits_para_double(uint64_t b) { double d; std::memcpy(&d, &b, sizeof(d)); return d; }
inline uint32_t float_para_bits(float f) { uint32_t b; std::memcpy(&b, &f, sizeof(b)); return b; }
inline uint64_t double_para_bits(double d) { uint64_t b; std::memcpy(&b, &d, sizeof(b)); return b; }

#endif

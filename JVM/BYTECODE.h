/*==================================================*/
/*  Informações sobre o desenvolvedor & assinatura  */
/* Carlos Luan Silva Pereira,Luiz Fernando C. Soaris*/
/* Natalia Leal e Enzo Luz -  Eng. Mecatrônica      */
/*       Estudante da Universidade da Brasília      */
/*           Brasília - DF - 28/11/2026             */
/*==================================================*/

#ifndef BYTECODE_H
#define BYTECODE_H

#include <unordered_map>
#include <stdint.h>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <iostream>

#include "NATIVOS.h"

/*========Funções otimizadas para execução do bytecode JVM ===========*/

// Byte 0x00: Num faz nada
template <typename Context>
inline void nop(Context& ctx){
    (void)ctx;
    int nop = 0;
    (void)nop;
}
// Byte 0x01: se vc leu é G**
template <typename Context>
inline void aconst_null(Context& ctx){
    ctx.push(INT32_C(0));
}
// Byte 0x02: Empilha -1 no topo da pilha
template <typename Context>
inline void iconst_m1(Context& ctx){
    ctx.push(INT32_C(-1));
}


// Byte 0x03: Empilha 0 no topo da pilha
template <typename Context>
inline void iconst_0(Context& ctx){
    ctx.push(INT32_C(0));
}
// Byte 0x04: Empilha 1 no topo da pilha
template <typename Context>
inline void iconst_1(Context& ctx){
    ctx.push(INT32_C(1));
}
// Byte 0x05: Empilha 2 no topo da pilha
template <typename Context>
inline void iconst_2(Context& ctx){
    ctx.push(INT32_C(2));
}
// Byte 0x06: Empilha 3 no topo da pilha
template <typename Context>
inline void iconst_3(Context& ctx){
    ctx.push(INT32_C(3));
}
// Byte 0x07: Empilha 4 no topo da pilha
template <typename Context>
inline void iconst_4(Context& ctx){
    ctx.push(INT32_C(4));
}
// Byte 0x08: Empilha 5 no topo da pilha
template <typename Context>
inline void iconst_5(Context& ctx){
    ctx.push(INT32_C(5));
}
// Byte 0x09: Empilha long 0L no topo da pilha (64 bits -> 2 slots)
template <typename Context>
inline void lconst_0(Context& ctx){
    ctx.push(INT32_C(0));
    ctx.push(INT32_C(0));
}
// Byte 0x0A: Empilha long 1L no topo da pilha (64 bits -> 2 slots)
template <typename Context>
inline void lconst_1(Context& ctx){
    ctx.push(INT32_C(0));
    ctx.push(INT32_C(1));
}
// Byte 0x0B: Empilha float 0.0f no topo da pilha (IEEE 754: 0x00000000)
template <typename Context>
inline void fconst_0(Context& ctx){
    ctx.push(INT32_C(0x00000000));
}
// Byte 0x0C: Empilha float 1.0f no topo da pilha (IEEE 754: 0x3F800000)
template <typename Context>
inline void fconst_1(Context& ctx){
    ctx.push(INT32_C(0x3F800000));
}
// Byte 0x0D: Empilha float 2.0f no topo da pilha (IEEE 754: 0x40000000)
template <typename Context>
inline void fconst_2(Context& ctx){
    ctx.push(INT32_C(0x40000000));
}
// Byte 0x0E: Empilha double 0.0 no topo da pilha (IEEE 754: 0x0000000000000000)
template <typename Context>
inline void dconst_0(Context& ctx){
    ctx.push(INT32_C(0x00000000));
    ctx.push(INT32_C(0x00000000));
}
// Byte 0x0F: Empilha double 1.0 no topo da pilha (IEEE 754: 0x3FF0000000000000)
template <typename Context>
inline void dconst_1(Context& ctx){
    ctx.push(INT32_C(0x3FF00000));
    ctx.push(INT32_C(0x00000000));
}
// Byte 0x10: pegar 1 byte apos extende e guarda no topo da pilha
template <typename Context>
inline void bipush(Context& ctx){
    uint8_t b1 = ctx.code[ctx.pc];
    ctx.pc++;
    ctx.push(static_cast<int32_t>(static_cast<int8_t>(b1)));
}
// Byte 0x11: pegar 2 bytes apos extende e guarda no topo da pilha
template <typename Context>
inline void sipush(Context& ctx){
    uint8_t b1 = ctx.code[ctx.pc];
    ctx.pc++;
    uint8_t b2 = ctx.code[ctx.pc];
    ctx.pc++;
    uint16_t b3 = static_cast<uint16_t>((static_cast<uint16_t>(b1) << 8) + static_cast<uint16_t>(b2));
    ctx.push(static_cast<int32_t>(static_cast<int16_t>(b3)));
}

template <typename Context>
inline void ldc_resolver_1slot(Context& ctx, uint16_t cp_index, const char* mnemonico) {
    if (!ctx.classe || cp_index == 0 || cp_index >= ctx.classe->constant_pool.size()) {
        std::cerr << "Erro: indice invalido no Constant Pool em " << mnemonico
                  << " (#" << cp_index << ") no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    const auto& cp = ctx.classe->constant_pool;
    const auto& entry = cp[cp_index];

    switch (entry.tag) {
        case 3: { // CONSTANT_Integer (32 bits)
            ctx.push(static_cast<int32_t>(entry.bytes_val));
            break;
        }
        case 4: { // CONSTANT_Float (32 bits IEEE 754)
            ctx.push(static_cast<int32_t>(entry.bytes_val));
            break;
        }
        case 7: { // CONSTANT_Class (ex.: MinhaClasse.class)
            ctx.push(objeto_classe(resolver_cp_string(cp, entry.index1)));
            break;
        }
        case 8: { // CONSTANT_String -> objeto String na heap (vale em qualquer classe)
            ctx.push(string_literal(de_utf8(resolver_cp_string(cp, entry.index1))));
            break;
        }
        default: {
            std::cerr << "Erro: tag nao suportada em " << mnemonico
                      << " (#" << cp_index << ", tag=" << static_cast<int>(entry.tag) << ")\n";
            ctx.erro_execucao = true;
            break;
        }
    }
}

// Byte 0x12: ldc - Carrega constante de 1 slot do Constant Pool (indice de 1 byte)
template <typename Context>
inline void ldc(Context& ctx) {
    if (ctx.pc >= ctx.code.size()) {
        std::cerr << "Erro: ldc sem operando no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    uint8_t b1 = ctx.code[ctx.pc++];
    ldc_resolver_1slot(ctx, static_cast<uint16_t>(b1), "ldc");
}

// Byte 0x13: ldc_w - Carrega constante de 1 slot do Constant Pool (indice de 2 bytes)
template <typename Context>
inline void ldc_w(Context& ctx) {
    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size()) {
        std::cerr << "Erro: ldc_w sem operandos suficientes no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    uint16_t high = static_cast<uint16_t>(ctx.code[ctx.pc++]);
    uint16_t low  = static_cast<uint16_t>(ctx.code[ctx.pc++]);
    uint16_t cp_index = static_cast<uint16_t>((high << 8) | low);
    ldc_resolver_1slot(ctx, cp_index, "ldc_w");
}

// Byte 0x14: ldc2_w - Carrega constante de 64 bits (2 slots: long ou double) do Constant Pool
template <typename Context>
inline void ldc2_w(Context& ctx) {
    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size()) {
        std::cerr << "Erro: ldc2_w sem operandos suficientes no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    uint16_t high_idx = static_cast<uint16_t>(ctx.code[ctx.pc++]);
    uint16_t low_idx  = static_cast<uint16_t>(ctx.code[ctx.pc++]);
    uint16_t cp_index = static_cast<uint16_t>((high_idx << 8) | low_idx);

    if (!ctx.classe || cp_index == 0 || cp_index >= ctx.classe->constant_pool.size()) {
        std::cerr << "Erro: indice invalido no Constant Pool em ldc2_w (#" << cp_index
                  << ") no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    const auto& entry = ctx.classe->constant_pool[cp_index];

    if (entry.tag == 5 || entry.tag == 6) { // CONSTANT_Long (5) ou CONSTANT_Double (6)
        uint64_t val = entry.long_bytes_val;
        int32_t high_word = static_cast<int32_t>(static_cast<uint32_t>(val >> 32));
        int32_t low_word  = static_cast<int32_t>(static_cast<uint32_t>(val & 0xFFFFFFFFULL));
        ctx.push(high_word);
        ctx.push(low_word);
    } else {
        std::cerr << "Erro: tag invalida em ldc2_w (#" << cp_index
                  << ", tag=" << static_cast<int>(entry.tag)
                  << "; esperado 5 para long ou 6 para double)\n";
        ctx.erro_execucao = true;
    }
}

// Byte 0x15: pega Variável Local e coloca na pilha
template <typename Context>
inline void iload(Context& ctx){
    uint8_t b1 = ctx.code[ctx.pc];
    ctx.pc++;
    ctx.push(ctx.get_local(static_cast<uint32_t>(b1)));
}
// Byte 0x16: pega Variável Local e coloca na pilha
template <typename Context>
inline void lload(Context& ctx){
    uint8_t b1 = ctx.code[ctx.pc];
    ctx.pc++;
    ctx.push(ctx.get_local(static_cast<uint32_t>(b1)));
    ctx.push(ctx.get_local(static_cast<uint32_t>(b1) + 1));
}
// Byte 0x17: pega Variável Local e coloca na pilha
template <typename Context>
inline void fload(Context& ctx){
    uint8_t b1 = ctx.code[ctx.pc];
    ctx.pc++;
    ctx.push(ctx.get_local(static_cast<uint32_t>(b1)));
}
// Byte 0x18: pega Variável Local e coloca na pilha
template <typename Context>
inline void dload(Context& ctx){
    uint8_t b1 = ctx.code[ctx.pc];
    ctx.pc++;
    ctx.push(ctx.get_local(static_cast<uint32_t>(b1)));
    ctx.push(ctx.get_local(static_cast<uint32_t>(b1) + 1));
}
// Byte 0x19: pega Variável Local e coloca na pilha
template <typename Context>
inline void aload(Context& ctx){
    uint8_t b1 = ctx.code[ctx.pc];
    ctx.pc++;
    ctx.push(ctx.get_local(static_cast<uint32_t>(b1)));
}
// Byte 0x1A: pega Variável Local[0] (int) e coloca na pilha
template <typename Context>
inline void iload_0(Context& ctx) {
    ctx.push(ctx.get_local(0));
}
// Byte 0x1B: pega Variável Local[1] (int) e coloca na pilha
template <typename Context>
inline void iload_1(Context& ctx) {
    ctx.push(ctx.get_local(1));
}
// Byte 0x1C: pega Variável Local[2] (int) e coloca na pilha
template <typename Context>
inline void iload_2(Context& ctx) {
    ctx.push(ctx.get_local(2));
}
// Byte 0x1D: pega Variável Local[3] (int) e coloca na pilha
template <typename Context>
inline void iload_3(Context& ctx) {
    ctx.push(ctx.get_local(3));
}
// Byte 0x1E: pega Variável Local (long nos slots 0 e 1) e coloca na pilha
template <typename Context>
inline void lload_0(Context& ctx) {
    ctx.push(ctx.get_local(0));
    ctx.push(ctx.get_local(1));
}
// Byte 0x1F: pega Variável Local (long nos slots 1 e 2) e coloca na pilha
template <typename Context>
inline void lload_1(Context& ctx) {
    ctx.push(ctx.get_local(1));
    ctx.push(ctx.get_local(2));
}
// Byte 0x20: pega Variável Local (long nos slots 2 e 3) e coloca na pilha
template <typename Context>
inline void lload_2(Context& ctx) {
    ctx.push(ctx.get_local(2));
    ctx.push(ctx.get_local(3));
}
// Byte 0x21: pega Variável Local (long nos slots 3 e 4) e coloca na pilha
template <typename Context>
inline void lload_3(Context& ctx) {
    ctx.push(ctx.get_local(3));
    ctx.push(ctx.get_local(4));
}
// Byte 0x22: pega Variável Local (float) e coloca na pilha
template <typename Context>
inline void fload_0(Context& ctx) {
    ctx.push(ctx.get_local(0));
}
// Byte 0x23: pega Variável Local (float) e coloca na pilha
template <typename Context>
inline void fload_1(Context& ctx) {
    ctx.push(ctx.get_local(1));
}
// Byte 0x24: pega Variável Local (float) e coloca na pilha
template <typename Context>
inline void fload_2(Context& ctx) {
    ctx.push(ctx.get_local(2));
}
// Byte 0x25: pega Variável Local (float) e coloca na pilha
template <typename Context>
inline void fload_3(Context& ctx) {
    ctx.push(ctx.get_local(3));
}
// Byte 0x26: pega Variável Local (double nos slots 0 e 1) e coloca na pilha
template <typename Context>
inline void dload_0(Context& ctx) {
    ctx.push(ctx.get_local(0));
    ctx.push(ctx.get_local(1));
}
// Byte 0x27: pega Variável Local (double nos slots 1 e 2) e coloca na pilha
template <typename Context>
inline void dload_1(Context& ctx) {
    ctx.push(ctx.get_local(1));
    ctx.push(ctx.get_local(2));
}
// Byte 0x28: pega Variável Local (double nos slots 2 e 3) e coloca na pilha
template <typename Context>
inline void dload_2(Context& ctx) {
    ctx.push(ctx.get_local(2));
    ctx.push(ctx.get_local(3));
}
// Byte 0x29: pega Variável Local (double nos slots 3 e 4) e coloca na pilha
template <typename Context>
inline void dload_3(Context& ctx) {
    ctx.push(ctx.get_local(3));
    ctx.push(ctx.get_local(4));
}
// Byte 0x2A: pega Variável Local (referência no slot 0) e coloca na pilha
template <typename Context>
inline void aload_0(Context& ctx) {
    ctx.push(ctx.get_local(0));
}
// Byte 0x2B: pega Variável Local (referência no slot 1) e coloca na pilha
template <typename Context>
inline void aload_1(Context& ctx) {
    ctx.push(ctx.get_local(1));
}
// Byte 0x2C: pega Variável Local (referência no slot 2) e coloca na pilha
template <typename Context>
inline void aload_2(Context& ctx) {
    ctx.push(ctx.get_local(2));
}
// Byte 0x2D: pega Variável Local (referência no slot 3) e coloca na pilha
template <typename Context>
inline void aload_3(Context& ctx) {
    ctx.push(ctx.get_local(3));
}

// Valida arrayref e indice, lancando a excecao Java correspondente
template <typename Context>
inline ObjetoHeap* acessar_array(Context& ctx, int32_t arrayref, int32_t index) {
    ObjetoHeap* a = obter_objeto(arrayref);
    if (!a) {
        ctx.lancar("java/lang/NullPointerException");
        return nullptr;
    }
    if (index < 0 || static_cast<size_t>(index) >= a->elementos.size()) {
        ctx.lancar("java/lang/ArrayIndexOutOfBoundsException",
                   "Index " + std::to_string(index) + " out of bounds for length " + std::to_string(a->elementos.size()));
        return nullptr;
    }
    return a;
}

template <typename Context>
inline void carregar_1slot(Context& ctx) {
    int32_t index = ctx.pop();
    int32_t arrayref = ctx.pop();
    ObjetoHeap* a = acessar_array(ctx, arrayref, index);
    if (a) ctx.push(static_cast<int32_t>(a->elementos[static_cast<size_t>(index)]));
}

template <typename Context>
inline void carregar_2slots(Context& ctx) {
    int32_t index = ctx.pop();
    int32_t arrayref = ctx.pop();
    ObjetoHeap* a = acessar_array(ctx, arrayref, index);
    if (a) ctx.push2(a->elementos[static_cast<size_t>(index)]);
}

// Byte 0x2E..0x35: leitura de elementos (o valor ja foi truncado ao tipo na gravacao)
template <typename Context> inline void iaload(Context& ctx) { carregar_1slot(ctx); }
template <typename Context> inline void laload(Context& ctx) { carregar_2slots(ctx); }
template <typename Context> inline void faload(Context& ctx) { carregar_1slot(ctx); }
template <typename Context> inline void daload(Context& ctx) { carregar_2slots(ctx); }
template <typename Context> inline void aaload(Context& ctx) { carregar_1slot(ctx); }
template <typename Context> inline void baload(Context& ctx) { carregar_1slot(ctx); }
template <typename Context> inline void caload(Context& ctx) { carregar_1slot(ctx); }
template <typename Context> inline void saload(Context& ctx) { carregar_1slot(ctx); }

// Byte 0x36: desempilha int e guarda na Variável Local[b1]
template <typename Context>
inline void istore(Context& ctx) {
    uint8_t b1 = ctx.code[ctx.pc];
    ctx.pc++;
    ctx.set_local(static_cast<uint32_t>(b1), ctx.pop());
}
// Byte 0x37: desempilha long (2 slots) e guarda nas Variáveis Locais[b1] e [b1 + 1]
template <typename Context>
inline void lstore(Context& ctx) {
    uint8_t b1 = ctx.code[ctx.pc];
    ctx.pc++;
    ctx.set_local(static_cast<uint32_t>(b1) + 1, ctx.pop());
    ctx.set_local(static_cast<uint32_t>(b1), ctx.pop());
}
// Byte 0x38: desempilha float e guarda na Variável Local[b1]
template <typename Context>
inline void fstore(Context& ctx) {
    uint8_t b1 = ctx.code[ctx.pc];
    ctx.pc++;
    ctx.set_local(static_cast<uint32_t>(b1), ctx.pop());
}
// Byte 0x39: desempilha double (2 slots) e guarda nas Variáveis Locais[b1] e [b1 + 1]
template <typename Context>
inline void dstore(Context& ctx) {
    uint8_t b1 = ctx.code[ctx.pc];
    ctx.pc++;
    ctx.set_local(static_cast<uint32_t>(b1) + 1, ctx.pop());
    ctx.set_local(static_cast<uint32_t>(b1), ctx.pop());
}
// Byte 0x3A: desempilha referência e guarda na Variável Local[b1]
template <typename Context>
inline void astore(Context& ctx) {
    uint8_t b1 = ctx.code[ctx.pc];
    ctx.pc++;
    ctx.set_local(static_cast<uint32_t>(b1), ctx.pop());
}
// Byte 0x3B: desempilha int e guarda na Variável Local[0]
template <typename Context>
inline void istore_0(Context& ctx) {
    ctx.set_local(0, ctx.pop());
}
// Byte 0x3C: desempilha int e guarda na Variável Local[1]
template <typename Context>
inline void istore_1(Context& ctx) {
    ctx.set_local(1, ctx.pop());
}
// Byte 0x3D: desempilha int e guarda na Variável Local[2]
template <typename Context>
inline void istore_2(Context& ctx) {
    ctx.set_local(2, ctx.pop());
}
// Byte 0x3E: desempilha int e guarda na Variável Local[3]
template <typename Context>
inline void istore_3(Context& ctx) {
    ctx.set_local(3, ctx.pop());
}
// Byte 0x3F: desempilha long e guarda nas Variáveis Locais[0] e [1]
template <typename Context>
inline void lstore_0(Context& ctx) {
    ctx.set_local(1, ctx.pop());
    ctx.set_local(0, ctx.pop());
}
// Byte 0x40: desempilha long e guarda nas Variáveis Locais[1] e [2]
template <typename Context>
inline void lstore_1(Context& ctx) {
    ctx.set_local(2, ctx.pop());
    ctx.set_local(1, ctx.pop());
}
// Byte 0x41: desempilha long e guarda nas Variáveis Locais[2] e [3]
template <typename Context>
inline void lstore_2(Context& ctx) {
    ctx.set_local(3, ctx.pop());
    ctx.set_local(2, ctx.pop());
}
// Byte 0x42: desempilha long e guarda nas Variáveis Locais[3] e [4]
template <typename Context>
inline void lstore_3(Context& ctx) {
    ctx.set_local(4, ctx.pop());
    ctx.set_local(3, ctx.pop());
}
// Byte 0x43: desempilha float e guarda na Variável Local[0]
template <typename Context>
inline void fstore_0(Context& ctx) {
    ctx.set_local(0, ctx.pop());
}
// Byte 0x44: desempilha float e guarda na Variável Local[1]
template <typename Context>
inline void fstore_1(Context& ctx) {
    ctx.set_local(1, ctx.pop());
}
// Byte 0x45: desempilha float e guarda na Variável Local[2]
template <typename Context>
inline void fstore_2(Context& ctx) {
    ctx.set_local(2, ctx.pop());
}
// Byte 0x46: desempilha float e guarda na Variável Local[3]
template <typename Context>
inline void fstore_3(Context& ctx) {
    ctx.set_local(3, ctx.pop());
}
// Byte 0x47: desempilha double e guarda nas Variáveis Locais[0] e [1]
template <typename Context>
inline void dstore_0(Context& ctx) {
    ctx.set_local(1, ctx.pop());
    ctx.set_local(0, ctx.pop());
}
// Byte 0x48: desempilha double e guarda nas Variáveis Locais[1] e [2]
template <typename Context>
inline void dstore_1(Context& ctx) {
    ctx.set_local(2, ctx.pop());
    ctx.set_local(1, ctx.pop());
}
// Byte 0x49: desempilha double e guarda nas Variáveis Locais[2] e [3]
template <typename Context>
inline void dstore_2(Context& ctx) {
    ctx.set_local(3, ctx.pop());
    ctx.set_local(2, ctx.pop());
}
// Byte 0x4A: desempilha double e guarda nas Variáveis Locais[3] e [4]
template <typename Context>
inline void dstore_3(Context& ctx) {
    ctx.set_local(4, ctx.pop());
    ctx.set_local(3, ctx.pop());
}
// Byte 0x4B: desempilha referência e guarda na Variável Local[0]
template <typename Context>
inline void astore_0(Context& ctx) {
    ctx.set_local(0, ctx.pop());
}
// Byte 0x4C: desempilha referência e guarda na Variável Local[1]
template <typename Context>
inline void astore_1(Context& ctx) {
    ctx.set_local(1, ctx.pop());
}
// Byte 0x4D: desempilha referência e guarda na Variável Local[2]
template <typename Context>
inline void astore_2(Context& ctx) {
    ctx.set_local(2, ctx.pop());
}
// Byte 0x4E: desempilha referência e guarda na Variável Local[3]
template <typename Context>
inline void astore_3(Context& ctx) {
    ctx.set_local(3, ctx.pop());
}

template <typename Context>
inline void gravar_elemento(Context& ctx, int32_t arrayref, int32_t index, int64_t valor) {
    ObjetoHeap* a = acessar_array(ctx, arrayref, index);
    if (a) a->elementos[static_cast<size_t>(index)] = valor;
}

// Byte 0x4F: iastore
template <typename Context>
inline void iastore(Context& ctx) {
    int32_t value = ctx.pop(), index = ctx.pop(), arrayref = ctx.pop();
    gravar_elemento(ctx, arrayref, index, value);
}
// Byte 0x50: lastore
template <typename Context>
inline void lastore(Context& ctx) {
    int64_t value = ctx.pop2valor();
    int32_t index = ctx.pop(), arrayref = ctx.pop();
    gravar_elemento(ctx, arrayref, index, value);
}
// Byte 0x51: fastore
template <typename Context> inline void fastore(Context& ctx) { iastore(ctx); }
// Byte 0x52: dastore
template <typename Context> inline void dastore(Context& ctx) { lastore(ctx); }
// Byte 0x53: aastore - confere se o objeto cabe no tipo do array
template <typename Context>
inline void aastore(Context& ctx) {
    int32_t value = ctx.pop(), index = ctx.pop(), arrayref = ctx.pop();
    ObjetoHeap* a = acessar_array(ctx, arrayref, index);
    if (!a) return;
    ObjetoHeap* v = obter_objeto(value);
    if (v) {
        std::string elemento = a->classe_nome.substr(1);
        if (!elemento.empty() && elemento[0] == 'L') elemento = elemento.substr(1, elemento.size() - 2);
        if (!eh_subtipo(v->classe_nome, elemento)) {
            ctx.lancar("java/lang/ArrayStoreException", nome_java(v->classe_nome));
            return;
        }
    }
    a->elementos[static_cast<size_t>(index)] = value;
}
// Byte 0x54: bastore - byte ou boolean
template <typename Context>
inline void bastore(Context& ctx) {
    int32_t value = ctx.pop(), index = ctx.pop(), arrayref = ctx.pop();
    ObjetoHeap* a = obter_objeto(arrayref);
    int32_t v = (a && a->classe_nome == "[Z") ? (value & 1) : static_cast<int8_t>(value & 0xFF);
    gravar_elemento(ctx, arrayref, index, v);
}
// Byte 0x55: castore
template <typename Context>
inline void castore(Context& ctx) {
    int32_t value = ctx.pop(), index = ctx.pop(), arrayref = ctx.pop();
    gravar_elemento(ctx, arrayref, index, static_cast<uint16_t>(value & 0xFFFF));
}
// Byte 0x56: sastore
template <typename Context>
inline void sastore(Context& ctx) {
    int32_t value = ctx.pop(), index = ctx.pop(), arrayref = ctx.pop();
    gravar_elemento(ctx, arrayref, index, static_cast<int16_t>(value & 0xFFFF));
}

// Byte 0x57: desempilha 1 slot do topo
template <typename Context>
inline void pop(Context& ctx) {
    ctx.pop();
}
// Byte 0x58: desempilha 2 slots do topo (dois de 32 bits ou um de 64 bits)
template <typename Context>
inline void pop2(Context& ctx) {
    ctx.pop();
    ctx.pop();
}
// Byte 0x59: duplica o slot do topo [..., v1] -> [..., v1, v1]
template <typename Context>
inline void dup(Context& ctx) {
    auto v1 = ctx.top(); ctx.pop();
    ctx.push(v1);
    ctx.push(v1);
}
// Byte 0x5A: duplica o topo e insere 1 slot abaixo [..., v2, v1] -> [..., v1, v2, v1]
template <typename Context>
inline void dup_x1(Context& ctx) {
    auto v1 = ctx.top(); ctx.pop();
    auto v2 = ctx.top(); ctx.pop();
    ctx.push(v1);
    ctx.push(v2);
    ctx.push(v1);
}
// Byte 0x5B: duplica o topo e insere 2 slots abaixo [..., v3, v2, v1] -> [..., v1, v3, v2, v1]
template <typename Context>
inline void dup_x2(Context& ctx) {
    auto v1 = ctx.top(); ctx.pop();
    auto v2 = ctx.top(); ctx.pop();
    auto v3 = ctx.top(); ctx.pop();
    ctx.push(v1);
    ctx.push(v3);
    ctx.push(v2);
    ctx.push(v1);
}
// Byte 0x5C: duplica os 2 slots do topo [..., v2, v1] -> [..., v2, v1, v2, v1]
template <typename Context>
inline void dup2(Context& ctx) {
    auto v1 = ctx.top(); ctx.pop();
    auto v2 = ctx.top(); ctx.pop();
    ctx.push(v2);
    ctx.push(v1);
    ctx.push(v2);
    ctx.push(v1);
}
// Byte 0x5D: duplica os 2 slots do topo e insere 1 slot abaixo [..., v3, v2, v1] -> [..., v2, v1, v3, v2, v1]
template <typename Context>
inline void dup2_x1(Context& ctx) {
    auto v1 = ctx.top(); ctx.pop();
    auto v2 = ctx.top(); ctx.pop();
    auto v3 = ctx.top(); ctx.pop();
    ctx.push(v2);
    ctx.push(v1);
    ctx.push(v3);
    ctx.push(v2);
    ctx.push(v1);
}
// Byte 0x5E: duplica os 2 slots do topo e insere 2 slots abaixo [..., v4, v3, v2, v1] -> [..., v2, v1, v4, v3, v2, v1]
template <typename Context>
inline void dup2_x2(Context& ctx) {
    auto v1 = ctx.top(); ctx.pop();
    auto v2 = ctx.top(); ctx.pop();
    auto v3 = ctx.top(); ctx.pop();
    auto v4 = ctx.top(); ctx.pop();
    ctx.push(v2);
    ctx.push(v1);
    ctx.push(v4);
    ctx.push(v3);
    ctx.push(v2);
    ctx.push(v1);
}
// Byte 0x5F: inverte os 2 slots do topo [..., v2, v1] -> [..., v1, v2]
template <typename Context>
inline void swap(Context& ctx) {
    auto v1 = ctx.top(); ctx.pop();
    auto v2 = ctx.top(); ctx.pop();
    ctx.push(v1);
    ctx.push(v2);
}
// Byte 0x60: iadd - Soma dois int (32-bit, consome 2 slots de 1 slot cada)
template <typename Context>
inline void iadd(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        ctx.push(static_cast<int32_t>(static_cast<uint32_t>(val2) + static_cast<uint32_t>(val1)));
    }
}
// Byte 0x61: ladd - Soma dois long (64-bit, consome 4 slots na pilha de 32 bits: 2 para val1, 2 para val2)
template <typename Context>
inline void ladd(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);

        int64_t result = static_cast<int64_t>(static_cast<uint64_t>(val2) + static_cast<uint64_t>(val1));

        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}
// Byte 0x62: fadd - Soma dois float (32-bit, 1 slot cada)
template <typename Context>
inline void fadd(Context& ctx) {
    if (ctx.size() >= 2) {
        float val1, val2;
        uint32_t raw1 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t raw2 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val1, &raw1, sizeof(float));
        std::memcpy(&val2, &raw2, sizeof(float));

        float res = val2 + val1;
        uint32_t raw_res;
        std::memcpy(&raw_res, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw_res));
    }
}
// Byte 0x63: dadd - Soma dois double (64-bit, consome 4 slots na pilha de 32 bits)
template <typename Context>
inline void dadd(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v1 = (static_cast<uint64_t>(v1_high) << 32) | v1_low;
        double val1;
        std::memcpy(&val1, &raw_v1, sizeof(double));

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v2 = (static_cast<uint64_t>(v2_high) << 32) | v2_low;
        double val2;
        std::memcpy(&val2, &raw_v2, sizeof(double));

        double result = val2 + val1;
        uint64_t raw_res;
        std::memcpy(&raw_res, &result, sizeof(uint64_t));

        ctx.push(static_cast<int32_t>(raw_res >> 32));
        ctx.push(static_cast<int32_t>(raw_res & 0xFFFFFFFFULL));
    }
}
// Byte 0x64: isub - Subtrai dois int (val2 - val1)
template <typename Context>
inline void isub(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        ctx.push(static_cast<int32_t>(static_cast<uint32_t>(val2) - static_cast<uint32_t>(val1)));
    }
}
// Byte 0x65: lsub - Subtrai dois long (64-bit, consome 4 slots)
template <typename Context>
inline void lsub(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);

        int64_t result = static_cast<int64_t>(static_cast<uint64_t>(val2) - static_cast<uint64_t>(val1));

        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}
// Byte 0x66: fsub - Subtrai dois float (val2 - val1)
template <typename Context>
inline void fsub(Context& ctx) {
    if (ctx.size() >= 2) {
        float val1, val2;
        uint32_t raw1 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t raw2 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val1, &raw1, sizeof(float));
        std::memcpy(&val2, &raw2, sizeof(float));

        float res = val2 - val1;
        uint32_t raw_res;
        std::memcpy(&raw_res, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw_res));
    }
}
// Byte 0x67: dsub - Subtrai dois double (64-bit, val2 - val1)
template <typename Context>
inline void dsub(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v1 = (static_cast<uint64_t>(v1_high) << 32) | v1_low;
        double val1; std::memcpy(&val1, &raw_v1, sizeof(double));

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v2 = (static_cast<uint64_t>(v2_high) << 32) | v2_low;
        double val2; std::memcpy(&val2, &raw_v2, sizeof(double));

        double result = val2 - val1;
        uint64_t raw_res; std::memcpy(&raw_res, &result, sizeof(uint64_t));

        ctx.push(static_cast<int32_t>(raw_res >> 32));
        ctx.push(static_cast<int32_t>(raw_res & 0xFFFFFFFFULL));
    }
}
// Byte 0x68: imul - Multiplica dois int
template <typename Context>
inline void imul(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        ctx.push(static_cast<int32_t>(static_cast<uint32_t>(val2) * static_cast<uint32_t>(val1)));
    }
}
// Byte 0x69: lmul - Multiplica dois long (64-bit, consome 4 slots)
template <typename Context>
inline void lmul(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);

        int64_t result = static_cast<int64_t>(static_cast<uint64_t>(val2) * static_cast<uint64_t>(val1));

        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}
// Byte 0x6A: fmul - Multiplica dois float
template <typename Context>
inline void fmul(Context& ctx) {
    if (ctx.size() >= 2) {
        float val1, val2;
        uint32_t raw1 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t raw2 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val1, &raw1, sizeof(float));
        std::memcpy(&val2, &raw2, sizeof(float));

        float res = val2 * val1;
        uint32_t raw_res; std::memcpy(&raw_res, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw_res));
    }
}
// Byte 0x6B: dmul - Multiplica dois double (64-bit, consome 4 slots)
template <typename Context>
inline void dmul(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v1 = (static_cast<uint64_t>(v1_high) << 32) | v1_low;
        double val1; std::memcpy(&val1, &raw_v1, sizeof(double));

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v2 = (static_cast<uint64_t>(v2_high) << 32) | v2_low;
        double val2; std::memcpy(&val2, &raw_v2, sizeof(double));

        double result = val2 * val1;
        uint64_t raw_res; std::memcpy(&raw_res, &result, sizeof(uint64_t));

        ctx.push(static_cast<int32_t>(raw_res >> 32));
        ctx.push(static_cast<int32_t>(raw_res & 0xFFFFFFFFULL));
    }
}
// Byte 0x6C: idiv - Divide dois int (val2 / val1)
template <typename Context>
inline void idiv(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        if (val1 == 0) {
            ctx.lancar("java/lang/ArithmeticException", "/ by zero");
            return;
        }
        // MIN_VALUE / -1 derrubaria o processo em C++; no Java o resultado e MIN_VALUE
        ctx.push(val1 == -1 ? static_cast<int32_t>(0u - static_cast<uint32_t>(val2)) : val2 / val1);
    }
}
// Byte 0x6D: ldiv - Divide dois long (64-bit, consome 4 slots)
template <typename Context>
inline void ldiv_JVM(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);

        if (val1 == 0) {
            ctx.lancar("java/lang/ArithmeticException", "/ by zero");
            return;
        }

        int64_t result = (val1 == -1) ? static_cast<int64_t>(0u - static_cast<uint64_t>(val2)) : val2 / val1;

        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}
// Byte 0x6E: fdiv - Divide dois float (val2 / val1)
template <typename Context>
inline void fdiv_JVM(Context& ctx) {
    if (ctx.size() >= 2) {
        float val1, val2;
        uint32_t raw1 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t raw2 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val1, &raw1, sizeof(float));
        std::memcpy(&val2, &raw2, sizeof(float));

        float res = val2 / val1;
        uint32_t raw_res; std::memcpy(&raw_res, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw_res));
    }
}
// Byte 0x6F: ddiv - Divide dois double (64-bit, consome 4 slots)
template <typename Context>
inline void ddiv(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v1 = (static_cast<uint64_t>(v1_high) << 32) | v1_low;
        double val1; std::memcpy(&val1, &raw_v1, sizeof(double));

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v2 = (static_cast<uint64_t>(v2_high) << 32) | v2_low;
        double val2; std::memcpy(&val2, &raw_v2, sizeof(double));

        double result = val2 / val1;
        uint64_t raw_res; std::memcpy(&raw_res, &result, sizeof(uint64_t));

        ctx.push(static_cast<int32_t>(raw_res >> 32));
        ctx.push(static_cast<int32_t>(raw_res & 0xFFFFFFFFULL));
    }
}
// Byte 0x70: irem - Resto da divisão de dois int (val2 % val1)
template <typename Context>
inline void irem(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        if (val1 == 0) {
            ctx.lancar("java/lang/ArithmeticException", "/ by zero");
            return;
        }
        ctx.push(val1 == -1 ? 0 : val2 % val1);
    }
}
// Byte 0x71: lrem - Resto da divisão de dois long (64-bit, consome 4 slots)
template <typename Context>
inline void lrem(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);

        if (val1 == 0) {
            ctx.lancar("java/lang/ArithmeticException", "/ by zero");
            return;
        }

        int64_t result = (val1 == -1) ? 0 : val2 % val1;

        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}
// Byte 0x72: frem - Resto da divisão de dois float
template <typename Context>
inline void frem(Context& ctx) {
    if (ctx.size() >= 2) {
        float val1, val2;
        uint32_t raw1 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t raw2 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val1, &raw1, sizeof(float));
        std::memcpy(&val2, &raw2, sizeof(float));

        float res = std::fmod(val2, val1);
        uint32_t raw_res; std::memcpy(&raw_res, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw_res));
    }
}
// Byte 0x73: drem - Resto da divisão de dois double (64-bit, consome 4 slots)
template <typename Context>
inline void drem(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v1 = (static_cast<uint64_t>(v1_high) << 32) | v1_low;
        double val1; std::memcpy(&val1, &raw_v1, sizeof(double));

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v2 = (static_cast<uint64_t>(v2_high) << 32) | v2_low;
        double val2; std::memcpy(&val2, &raw_v2, sizeof(double));

        double result = std::fmod(val2, val1);
        uint64_t raw_res; std::memcpy(&raw_res, &result, sizeof(uint64_t));

        ctx.push(static_cast<int32_t>(raw_res >> 32));
        ctx.push(static_cast<int32_t>(raw_res & 0xFFFFFFFFULL));
    }
}
// Byte 0x74: ineg - Inverte o sinal de um int (32-bit, 1 slot)
template <typename Context>
inline void ineg(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        ctx.push(static_cast<int32_t>(0u - static_cast<uint32_t>(val)));
    }
}
// Byte 0x75: lneg - Inverte o sinal de um long (64-bit, consome 2 slots)
template <typename Context>
inline void lneg(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val = static_cast<int64_t>((static_cast<uint64_t>(high) << 32) | low);

        int64_t result = static_cast<int64_t>(0u - static_cast<uint64_t>(val));

        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}
// Byte 0x76: fneg - Inverte o sinal de um float (32-bit, 1 slot)
template <typename Context>
inline void fneg(Context& ctx) {
    if (ctx.size() >= 1) {
        float val;
        uint32_t raw = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val, &raw, sizeof(float));

        float res = -val;
        uint32_t raw_res; std::memcpy(&raw_res, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw_res));
    }
}
// Byte 0x77: dneg - Inverte o sinal de um double (64-bit, consome 2 slots)
template <typename Context>
inline void dneg(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw = (static_cast<uint64_t>(high) << 32) | low;
        double val; std::memcpy(&val, &raw, sizeof(double));

        double res = -val;
        uint64_t raw_res; std::memcpy(&raw_res, &res, sizeof(uint64_t));

        ctx.push(static_cast<int32_t>(raw_res >> 32));
        ctx.push(static_cast<int32_t>(raw_res & 0xFFFFFFFFULL));
    }
}
// Byte 0x78: ishl - Shift à esquerda de int (value2 << value1)
template <typename Context>
inline void ishl(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        ctx.push(static_cast<int32_t>(static_cast<uint32_t>(val2) << (val1 & 0x1F)));
    }
}
// Byte 0x79: lshl - Shift à esquerda de long (consome 3 slots: long embaixox2, int topo)
template <typename Context>
inline void lshl(Context& ctx) {
    if (ctx.size() >= 3) {
        int32_t val1 = ctx.top(); ctx.pop();

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);

        int64_t result = static_cast<int64_t>(static_cast<uint64_t>(val2) << (val1 & 0x3F));

        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}
// Byte 0x7A: ishr - Shift aritmético à direita de int (value2 >> value1)
template <typename Context>
inline void ishr(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        ctx.push(val2 >> (val1 & 0x1F));
    }
}
// Byte 0x7B: lshr - Shift aritmético à direita de long (consome 3 slots)
template <typename Context>
inline void lshr(Context& ctx) {
    if (ctx.size() >= 3) {
        int32_t val1 = ctx.top(); ctx.pop();

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);

        int64_t result = val2 >> (val1 & 0x3F);

        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}
// Byte 0x7C: iushr - Shift lógico/sem sinal à direita de int (unsigned)
template <typename Context>
inline void iushr(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        uint32_t val2 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        ctx.push(static_cast<int32_t>(val2 >> (val1 & 0x1F)));
    }
}
// Byte 0x7D: lushr - Shift lógico/sem sinal à direita de long (consome 3 slots)
template <typename Context>
inline void lushr(Context& ctx) {
    if (ctx.size() >= 3) {
        int32_t val1 = ctx.top(); ctx.pop();

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t val2 = (static_cast<uint64_t>(v2_high) << 32) | v2_low;

        uint64_t result = val2 >> (val1 & 0x3F);

        ctx.push(static_cast<int32_t>(result >> 32));
        ctx.push(static_cast<int32_t>(result & 0xFFFFFFFFULL));
    }
}
// Byte 0x7E: iand - AND bitwise entre dois int
template <typename Context>
inline void iand(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        ctx.push(val2 & val1);
    }
}
// Byte 0x7F: land - AND bitwise entre dois long (64-bit, consome 4 slots)
template <typename Context>
inline void land(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);

        int64_t result = val2 & val1;

        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}
// Byte 0x80: ior - OR inclusivo bitwise entre dois int
template <typename Context>
inline void ior(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        ctx.push(val2 | val1);
    }
}
// Byte 0x81: lor - OR inclusivo bitwise entre dois long (64-bit, consome 4 slots)
template <typename Context>
inline void lor(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);

        int64_t result = val2 | val1;

        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}
// Byte 0x82: ixor - XOR (ou exclusivo) bitwise entre dois int
template <typename Context>
inline void ixor(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        ctx.push(val2 ^ val1);
    }
}
// Byte 0x83: lxor - XOR bitwise entre dois long (64-bit, consome 4 slots)
template <typename Context>
inline void lxor(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);

        int64_t result = val2 ^ val1;

        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}
// Byte 0x84: iinc - Incrementa uma variável local do tipo int por uma constante imediata
template <typename Context>
inline void iinc(Context& ctx) {
    uint8_t index = ctx.code[ctx.pc]; ctx.pc++;
    int8_t b1 = static_cast<int8_t>(ctx.code[ctx.pc]); ctx.pc++;
    int32_t constante = static_cast<int32_t>(b1);
    ctx.set_local(index, static_cast<int32_t>(static_cast<uint32_t>(ctx.get_local(index)) + static_cast<uint32_t>(constante)));
}
// Byte 0x85: i2l - Converte int (1 slot) para long (2 slots)
template <typename Context>
inline void i2l(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        int64_t res = static_cast<int64_t>(val);
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(res) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(res) & 0xFFFFFFFFULL));
    }
}
// Byte 0x86: i2f - Converte int (1 slot) para float (1 slot)
template <typename Context>
inline void i2f(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        float res = static_cast<float>(val);
        uint32_t raw; std::memcpy(&raw, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw));
    }
}
// Byte 0x87: i2d - Converte int (1 slot) para double (2 slots)
template <typename Context>
inline void i2d(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        double res = static_cast<double>(val);
        uint64_t raw; std::memcpy(&raw, &res, sizeof(uint64_t));
        ctx.push(static_cast<int32_t>(raw >> 32));
        ctx.push(static_cast<int32_t>(raw & 0xFFFFFFFFULL));
    }
}
// Byte 0x88: l2i - Converte long (2 slots) para int (1 slot)
template <typename Context>
inline void l2i(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val = static_cast<int64_t>((static_cast<uint64_t>(high) << 32) | low);
        int32_t res = static_cast<int32_t>(val);
        ctx.push(res);
    }
}
// Byte 0x89: l2f - Converte long (2 slots) para float (1 slot)
template <typename Context>
inline void l2f(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val = static_cast<int64_t>((static_cast<uint64_t>(high) << 32) | low);
        float res = static_cast<float>(val);
        uint32_t raw; std::memcpy(&raw, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw));
    }
}
// Byte 0x8A: l2d - Converte long (2 slots) para double (2 slots)
template <typename Context>
inline void l2d(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val = static_cast<int64_t>((static_cast<uint64_t>(high) << 32) | low);
        double res = static_cast<double>(val);
        uint64_t raw; std::memcpy(&raw, &res, sizeof(uint64_t));
        ctx.push(static_cast<int32_t>(raw >> 32));
        ctx.push(static_cast<int32_t>(raw & 0xFFFFFFFFULL));
    }
}
// Byte 0x8B: f2i - Converte float (1 slot) para int (1 slot)
template <typename Context>
inline void f2i(Context& ctx) {
    if (ctx.size() >= 1) {
        float val;
        uint32_t raw = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val, &raw, sizeof(float));
        ctx.push(java_d2i(val));
    }
}
// Byte 0x8C: f2l - Converte float (1 slot) para long (2 slots)
template <typename Context>
inline void f2l(Context& ctx) {
    if (ctx.size() >= 1) {
        float val;
        uint32_t raw = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val, &raw, sizeof(float));
        int64_t res = java_d2l(val);
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(res) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(res) & 0xFFFFFFFFULL));
    }
}
// Byte 0x8D: f2d - Converte float (1 slot) para double (2 slots)
template <typename Context>
inline void f2d(Context& ctx) {
    if (ctx.size() >= 1) {
        float val;
        uint32_t raw = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val, &raw, sizeof(float));
        double res = static_cast<double>(val);
        uint64_t raw_res; std::memcpy(&raw_res, &res, sizeof(uint64_t));
        ctx.push(static_cast<int32_t>(raw_res >> 32));
        ctx.push(static_cast<int32_t>(raw_res & 0xFFFFFFFFULL));
    }
}
// Byte 0x8E: d2i - Converte double (2 slots) para int (1 slot)
template <typename Context>
inline void d2i(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw = (static_cast<uint64_t>(high) << 32) | low;
        double val; std::memcpy(&val, &raw, sizeof(double));
        ctx.push(java_d2i(val));
    }
}
// Byte 0x8F: d2l - Converte double (2 slots) para long (2 slots)
template <typename Context>
inline void d2l(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw = (static_cast<uint64_t>(high) << 32) | low;
        double val; std::memcpy(&val, &raw, sizeof(double));
        int64_t res = java_d2l(val);
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(res) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(res) & 0xFFFFFFFFULL));
    }
}
// Byte 0x90: d2f - Converte double (2 slots) para float (1 slot)
template <typename Context>
inline void d2f(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw = (static_cast<uint64_t>(high) << 32) | low;
        double val; std::memcpy(&val, &raw, sizeof(double));
        float res = static_cast<float>(val);
        uint32_t raw_res; std::memcpy(&raw_res, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw_res));
    }
}
// Byte 0x91: i2b - Trunca int para byte (com sinal) e empilha como int
template <typename Context>
inline void i2b(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        int32_t res = static_cast<int32_t>(static_cast<int8_t>(val));
        ctx.push(res);
    }
}
// Byte 0x92: i2c - Converte int para char (sem sinal, 16 bits) e empilha como int
template <typename Context>
inline void i2c(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        int32_t res = static_cast<int32_t>(static_cast<uint16_t>(val));
        ctx.push(res);
    }
}
// Byte 0x93: i2s - Trunca int para short (com sinal, 16 bits) e empilha como int
template <typename Context>
inline void i2s(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        int32_t res = static_cast<int32_t>(static_cast<int16_t>(val));
        ctx.push(res);
    }
}
// Byte 0x94: lcmp - Compara dois long (consome 4 slots) e empilha -1, 0 ou 1
template <typename Context>
inline void lcmp(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);

        if (val2 > val1) ctx.push(1);
        else if (val2 == val1) ctx.push(0);
        else ctx.push(-1);
    }
}
// Byte 0x95: fcmpl - Compara dois float (consome 2 slots), NaN empilha -1
template <typename Context>
inline void fcmpl(Context& ctx) {
    if (ctx.size() >= 2) {
        float val1, val2;
        uint32_t raw1 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t raw2 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val1, &raw1, sizeof(float));
        std::memcpy(&val2, &raw2, sizeof(float));

        if (std::isnan(val1) || std::isnan(val2)) {
            ctx.push(-1);
        } else if (val2 > val1) {
            ctx.push(1);
        } else if (val2 == val1) {
            ctx.push(0);
        } else {
            ctx.push(-1);
        }
    }
}
// Byte 0x96: fcmpg - Compara dois float (consome 2 slots), NaN empilha 1
template <typename Context>
inline void fcmpg(Context& ctx) {
    if (ctx.size() >= 2) {
        float val1, val2;
        uint32_t raw1 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t raw2 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val1, &raw1, sizeof(float));
        std::memcpy(&val2, &raw2, sizeof(float));

        if (std::isnan(val1) || std::isnan(val2)) {
            ctx.push(1);
        } else if (val2 > val1) {
            ctx.push(1);
        } else if (val2 == val1) {
            ctx.push(0);
        } else {
            ctx.push(-1);
        }
    }
}
// Byte 0x97: dcmpl - Compara dois double (consome 4 slots), NaN empilha -1
template <typename Context>
inline void dcmpl(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v1 = (static_cast<uint64_t>(v1_high) << 32) | v1_low;
        double val1; std::memcpy(&val1, &raw_v1, sizeof(double));

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v2 = (static_cast<uint64_t>(v2_high) << 32) | v2_low;
        double val2; std::memcpy(&val2, &raw_v2, sizeof(double));

        if (std::isnan(val1) || std::isnan(val2)) {
            ctx.push(-1);
        } else if (val2 > val1) {
            ctx.push(1);
        } else if (val2 == val1) {
            ctx.push(0);
        } else {
            ctx.push(-1);
        }
    }
}
// Byte 0x98: dcmpg - Compara dois double (consome 4 slots), NaN empilha 1
template <typename Context>
inline void dcmpg(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v1 = (static_cast<uint64_t>(v1_high) << 32) | v1_low;
        double val1; std::memcpy(&val1, &raw_v1, sizeof(double));

        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v2 = (static_cast<uint64_t>(v2_high) << 32) | v2_low;
        double val2; std::memcpy(&val2, &raw_v2, sizeof(double));

        if (std::isnan(val1) || std::isnan(val2)) {
            ctx.push(1);
        } else if (val2 > val1) {
            ctx.push(1);
        } else if (val2 == val1) {
            ctx.push(0);
        } else {
            ctx.push(-1);
        }
    }
}
// Byte 0x99: ifeq - Desvia se o int no topo for igual a 0 (== 0)
template <typename Context>
inline void ifeq(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val == 0) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0x9A: ifne - Desvia se o int no topo for diferente de 0 (!= 0)
template <typename Context>
inline void ifne(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val != 0) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0x9B: iflt - Desvia se o int no topo for menor que 0 (< 0)
template <typename Context>
inline void iflt(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val < 0) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0x9C: ifge - Desvia se o int no topo for maior ou igual a 0 (>= 0)
template <typename Context>
inline void ifge(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val >= 0) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0x9D: ifgt - Desvia se o int no topo for maior que 0 (> 0)
template <typename Context>
inline void ifgt(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val > 0) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0x9E: ifle - Desvia se o int no topo for menor ou igual a 0 (<= 0)
template <typename Context>
inline void ifle(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.top(); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val <= 0) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0x9F: if_icmpeq - Desvia se val2 == val1
template <typename Context>
inline void if_icmpeq(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val2 == val1) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0xA0: if_icmpne - Desvia se val2 != val1
template <typename Context>
inline void if_icmpne(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val2 != val1) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0xA1: if_icmplt - Desvia se val2 < val1
template <typename Context>
inline void if_icmplt(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val2 < val1) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0xA2: if_icmpge - Desvia se val2 >= val1
template <typename Context>
inline void if_icmpge(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val2 >= val1) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0xA3: if_icmpgt - Desvia se val2 > val1
template <typename Context>
inline void if_icmpgt(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val2 > val1) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0xA4: if_icmple - Desvia se val2 <= val1
template <typename Context>
inline void if_icmple(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val2 <= val1) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0xA5: if_acmpeq - Desvia se ref2 == ref1
template <typename Context>
inline void if_acmpeq(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t val1 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t val2 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val2 == val1) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0xA6: if_acmpne - Desvia se ref2 != ref1
template <typename Context>
inline void if_acmpne(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t val1 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t val2 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
        int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
        int16_t offset = static_cast<int16_t>((high << 8) | low);

        if (val2 != val1) {
            ctx.pc = static_cast<uint32_t>(branch_pc + offset);
        }
    }
}
// Byte 0xA7: goto - Salto incondicional de 16 bits
template <typename Context>
inline void goto_JVM(Context& ctx) {
    int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;

    int16_t high = static_cast<int16_t>(ctx.code[ctx.pc]); ctx.pc++;
    int16_t low = static_cast<int16_t>(ctx.code[ctx.pc]);  ctx.pc++;
    int16_t offset = static_cast<int16_t>((high << 8) | low);

    ctx.pc = static_cast<uint32_t>(branch_pc + offset);
}
inline int16_t ler_i16_be(const std::vector<uint8_t>& code, size_t pos) {
    uint16_t raw = static_cast<uint16_t>(
        (static_cast<uint16_t>(code[pos]) << 8) |
         static_cast<uint16_t>(code[pos + 1])
    );
    return static_cast<int16_t>(raw);
}

inline int32_t ler_i32_be(const std::vector<uint8_t>& code, size_t pos) {
    uint32_t raw = (static_cast<uint32_t>(code[pos])     << 24) |
                   (static_cast<uint32_t>(code[pos + 1]) << 16) |
                   (static_cast<uint32_t>(code[pos + 2]) << 8)  |
                    static_cast<uint32_t>(code[pos + 3]);
    return static_cast<int32_t>(raw);
}

inline bool aplicar_salto_relativo(uint32_t base_pc, int32_t offset, size_t code_size, uint32_t& out_pc) {
    int64_t alvo = static_cast<int64_t>(base_pc) + static_cast<int64_t>(offset);
    if (alvo < 0 || static_cast<uint64_t>(alvo) >= code_size) {
        return false;
    }
    out_pc = static_cast<uint32_t>(alvo);
    return true;
}
// Byte 0xA8: jsr - Jump subroutine (empilha endereco de retorno e salta para offset de 16 bits)
template <typename Context>
inline void jsr(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;

    if (static_cast<size_t>(base_pc) + 2 >= ctx.code.size()) {
        std::cerr << "Erro: jsr sem operandos suficientes no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int16_t branch = ler_i16_be(ctx.code, static_cast<size_t>(base_pc) + 1);
    uint32_t retorno_pc = base_pc + 3;
    ctx.push(static_cast<int32_t>(retorno_pc));
    if (ctx.erro_execucao) return;

    uint32_t novo_pc = 0;
    if (!aplicar_salto_relativo(base_pc, static_cast<int32_t>(branch), ctx.code.size(), novo_pc)) {
        std::cerr << "Erro: salto invalido em jsr no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    ctx.pc = novo_pc;
}
// Byte 0xA9: ret - Retorna de sub-rotina usando endereco salvo na variavel local [index]
template <typename Context>
inline void ret(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;

    if (ctx.pc >= ctx.code.size()) {
        std::cerr << "Erro: ret sem operando de indice no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    uint8_t local_idx = ctx.code[ctx.pc];
    if (static_cast<size_t>(local_idx) >= ctx.locais.size()) {
        std::cerr << "Erro: indice de variavel local invalido em ret: "
                  << static_cast<int>(local_idx) << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t addr = ctx.get_local(local_idx);
    if (ctx.erro_execucao || addr < 0 || static_cast<size_t>(addr) >= ctx.code.size()) {
        std::cerr << "Erro: endereco de retorno invalido em ret (" << addr << ")\n";
        ctx.erro_execucao = true;
        return;
    }

    ctx.pc = static_cast<uint32_t>(addr);
}
// Byte 0xAA: tableswitch - Switch indexado por faixa [low, high] com alinhamento de 4 bytes
template <typename Context>
inline void tableswitch(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;

    if (ctx.empty()) {
        std::cerr << "Erro: pilha vazia em tableswitch no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t index = ctx.pop();
    if (ctx.erro_execucao) return;

    size_t cursor = (static_cast<size_t>(base_pc) + 4u) & ~static_cast<size_t>(3u);
    if (cursor + 12 > ctx.code.size()) {
        std::cerr << "Erro: tableswitch truncado no cabecalho no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t default_offset = ler_i32_be(ctx.code, cursor);
    int32_t low            = ler_i32_be(ctx.code, cursor + 4);
    int32_t high           = ler_i32_be(ctx.code, cursor + 8);
    cursor += 12;

    if (high < low) {
        std::cerr << "Erro: tableswitch com high (" << high << ") < low (" << low << ")\n";
        ctx.erro_execucao = true;
        return;
    }

    int64_t count = static_cast<int64_t>(high) - static_cast<int64_t>(low) + 1LL;
    size_t table_bytes = static_cast<size_t>(count) * 4u;
    if (cursor + table_bytes > ctx.code.size()) {
        std::cerr << "Erro: tableswitch truncado na tabela de offsets no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t chosen_offset = default_offset;
    if (static_cast<int64_t>(index) >= static_cast<int64_t>(low) &&
        static_cast<int64_t>(index) <= static_cast<int64_t>(high)) {
        size_t pos_idx = static_cast<size_t>(static_cast<int64_t>(index) - static_cast<int64_t>(low));
        chosen_offset = ler_i32_be(ctx.code, cursor + pos_idx * 4u);
    }

    uint32_t novo_pc = 0;
    if (!aplicar_salto_relativo(base_pc, chosen_offset, ctx.code.size(), novo_pc)) {
        std::cerr << "Erro: salto invalido em tableswitch no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    ctx.pc = novo_pc;
}
// Byte 0xAB: lookupswitch - Switch por pares (match, offset) com alinhamento de 4 bytes
template <typename Context>
inline void lookupswitch(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;

    if (ctx.empty()) {
        std::cerr << "Erro: pilha vazia em lookupswitch no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t key = ctx.pop();
    if (ctx.erro_execucao) return;

    size_t cursor = (static_cast<size_t>(base_pc) + 4u) & ~static_cast<size_t>(3u);
    if (cursor + 8 > ctx.code.size()) {
        std::cerr << "Erro: lookupswitch truncado no cabecalho no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t default_offset = ler_i32_be(ctx.code, cursor);
    int32_t npairs         = ler_i32_be(ctx.code, cursor + 4);
    cursor += 8;

    if (npairs < 0) {
        std::cerr << "Erro: npairs negativo em lookupswitch (" << npairs << ")\n";
        ctx.erro_execucao = true;
        return;
    }

    size_t pairs_bytes = static_cast<size_t>(npairs) * 8u;
    if (cursor + pairs_bytes > ctx.code.size()) {
        std::cerr << "Erro: lookupswitch truncado na tabela de pares no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t chosen_offset = default_offset;
    for (int32_t i = 0; i < npairs; ++i) {
        size_t pair_pos = cursor + static_cast<size_t>(i) * 8u;
        int32_t match   = ler_i32_be(ctx.code, pair_pos);
        int32_t offset  = ler_i32_be(ctx.code, pair_pos + 4u);
        if (match == key) {
            chosen_offset = offset;
            break;
        }
    }

    uint32_t novo_pc = 0;
    if (!aplicar_salto_relativo(base_pc, chosen_offset, ctx.code.size(), novo_pc)) {
        std::cerr << "Erro: salto invalido em lookupswitch no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    ctx.pc = novo_pc;
}
// Auxiliar interno para armazenar/expor o retorno do frame atual sem poluir a pilha ativa
template <typename Context>
inline void registrar_retorno_1slot(Context& ctx, const char* mnemonico, int32_t val) {
    (void)mnemonico;
    ctx.retorno_low = val;
    ctx.retorno_high = 0;
}
template <typename Context>
inline void registrar_retorno_2slots(Context& ctx, const char* mnemonico, int32_t high_word, int32_t low_word) {
    (void)mnemonico;
    ctx.retorno_high = high_word;
    ctx.retorno_low = low_word;
}
// Byte 0xAC: ireturn - Retorna um int (32 bits, 1 slot) de um metodo
template <typename Context>
inline void ireturn(Context& ctx) {
    if (ctx.size() < 1) {
        std::cerr << "Erro: pilha vazia em ireturn no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t val = ctx.pop();
    if (ctx.erro_execucao) return;

    registrar_retorno_1slot(ctx, "ireturn", val);
    ctx.pc = static_cast<uint32_t>(ctx.code.size());
}
// Byte 0xAD: lreturn - Retorna um long (64 bits, 2 slots: high no topo-1, low no topo)
template <typename Context>
inline void lreturn(Context& ctx) {
    if (ctx.size() < 2) {
        std::cerr << "Erro: pilha insuficiente para lreturn no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t low_word  = ctx.pop();
    int32_t high_word = ctx.pop();
    if (ctx.erro_execucao) return;

    registrar_retorno_2slots(ctx, "lreturn", high_word, low_word);
    ctx.pc = static_cast<uint32_t>(ctx.code.size());
}
// Byte 0xAE: freturn - Retorna um float (32 bits IEEE 754, 1 slot) de um metodo
template <typename Context>
inline void freturn(Context& ctx) {
    if (ctx.size() < 1) {
        std::cerr << "Erro: pilha vazia em freturn no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t raw_float = ctx.pop();
    if (ctx.erro_execucao) return;

    registrar_retorno_1slot(ctx, "freturn", raw_float);
    ctx.pc = static_cast<uint32_t>(ctx.code.size());
}
// Byte 0xAF: dreturn - Retorna um double (64 bits IEEE 754, 2 slots: high no topo-1, low no topo)
template <typename Context>
inline void dreturn(Context& ctx) {
    if (ctx.size() < 2) {
        std::cerr << "Erro: pilha insuficiente para dreturn no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t low_word  = ctx.pop();
    int32_t high_word = ctx.pop();
    if (ctx.erro_execucao) return;

    registrar_retorno_2slots(ctx, "dreturn", high_word, low_word);
    ctx.pc = static_cast<uint32_t>(ctx.code.size());
}
// Byte 0xB0: areturn - Retorna uma referencia de objeto/array (32 bits, 1 slot) de um metodo
template <typename Context>
inline void areturn(Context& ctx) {
    if (ctx.size() < 1) {
        std::cerr << "Erro: pilha vazia em areturn no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t obj_ref = ctx.pop();
    if (ctx.erro_execucao) return;

    registrar_retorno_1slot(ctx, "areturn", obj_ref);
    ctx.pc = static_cast<uint32_t>(ctx.code.size());
}
// Byte 0xB1: return - Retorna de metodo void (0 slots)
template <typename Context>
inline void return_void(Context& ctx) {
    ctx.pc = static_cast<uint32_t>(ctx.code.size());
}
/*==================================================*/
/*              AUXILIARES DE REFERENCIA            */
/*==================================================*/
inline bool ler_indice_cp(VMContext& ctx, const char* mnemonico, uint16_t& cp_index) {
    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size() || !ctx.classe) {
        std::cerr << "Erro: contexto invalido ou operandos faltando em " << mnemonico << " no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return false;
    }
    uint16_t high = ctx.code[ctx.pc++];
    uint16_t low  = ctx.code[ctx.pc++];
    cp_index = static_cast<uint16_t>((high << 8) | low);
    if (cp_index == 0 || cp_index >= ctx.classe->constant_pool.size()) {
        std::cerr << "Erro: indice #" << cp_index << " fora do Constant Pool em " << mnemonico << "\n";
        ctx.erro_execucao = true;
        return false;
    }
    return true;
}

// Fieldref / Methodref / InterfaceMethodref -> classe, nome e descritor
inline bool extrair_ref_cp(VMContext& ctx, const char* mnemonico, std::string& classe_nome, std::string& nome,
                           std::string& descritor) {
    uint16_t idx = 0;
    if (!ler_indice_cp(ctx, mnemonico, idx)) return false;
    const auto& cp = ctx.classe->constant_pool;
    const auto& entry = cp[idx];
    if (entry.index2 >= cp.size() || cp[entry.index2].tag != 12) {
        std::cerr << "Erro: referencia invalida no Constant Pool em " << mnemonico << "\n";
        ctx.erro_execucao = true;
        return false;
    }
    classe_nome = resolver_cp_string(cp, entry.index1);
    nome        = resolver_cp_string(cp, cp[entry.index2].index1);
    descritor   = resolver_cp_string(cp, cp[entry.index2].index2);
    return true;
}

// "(I[JLjava/lang/String;)V" -> {"I", "[J", "Ljava/lang/String;"} e retorno "V"
inline void separar_descritor(const std::string& desc, std::vector<std::string>& params, std::string& retorno) {
    size_t i = 1;
    while (i < desc.size() && desc[i] != ')') {
        size_t ini = i;
        while (i < desc.size() && desc[i] == '[') ++i;
        if (i < desc.size() && desc[i] == 'L') i = desc.find(';', i);
        if (i == std::string::npos) break;
        ++i;
        params.push_back(desc.substr(ini, i - ini));
    }
    retorno = (i < desc.size()) ? desc.substr(i + 1) : std::string("V");
}

inline bool dois_slots(const std::string& tipo) { return tipo == "J" || tipo == "D"; }

inline void empilhar_valor(VMContext& ctx, const std::string& tipo, int64_t v) {
    if (tipo == "V") return;
    if (dois_slots(tipo)) ctx.push2(v);
    else ctx.push(static_cast<int32_t>(v));
}

// Desempilha os argumentos na ordem da declaracao (slots de 32 bits)
inline bool desempilhar_argumentos(VMContext& ctx, const std::vector<std::string>& params, std::vector<int32_t>& slots) {
    size_t n = 0;
    for (const auto& p : params) n += dois_slots(p) ? 2 : 1;
    if (ctx.size() < n) {
        std::cerr << "Erro: pilha insuficiente para argumentos no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return false;
    }
    slots.assign(n, 0);
    for (size_t i = n; i > 0; --i) slots[i - 1] = ctx.pop();
    return true;
}

inline std::vector<int64_t> juntar_slots(const std::vector<std::string>& params, const std::vector<int32_t>& slots) {
    std::vector<int64_t> valores;
    size_t k = 0;
    for (const auto& p : params) {
        if (dois_slots(p)) {
            uint64_t high = static_cast<uint32_t>(slots[k]), low = static_cast<uint32_t>(slots[k + 1]);
            valores.push_back(static_cast<int64_t>((high << 32) | low));
            k += 2;
        } else {
            valores.push_back(slots[k++]);
        }
    }
    return valores;
}

/*==================================================*/
/*                 CAMPOS (0xB2..0xB5)              */
/*==================================================*/
inline void acessar_estatico(VMContext& ctx, bool gravar) {
    std::string classe_nome, nome, desc;
    if (!extrair_ref_cp(ctx, gravar ? "putstatic" : "getstatic", classe_nome, nome, desc)) return;

    if (!gravar && classe_nome == "java/lang/System" && (nome == "out" || nome == "err")) {
        ctx.push(objeto_stream(nome == "err"));
        return;
    }
    if (!gravar && classe_nome == "java/lang/Boolean" && (nome == "TRUE" || nome == "FALSE")) {
        ctx.push(encaixotar(classe_nome, nome == "TRUE"));
        return;
    }

    const ClassFile* dono = dono_do_campo(classe_nome, nome);
    if (!dono) {
        ctx.lancar("java/lang/NoSuchFieldError", nome_java(classe_nome) + "." + nome + " (nao suportado)");
        return;
    }
    if (!inicializar_classe(&ctx, dono)) return;
    const std::string chave = dono->this_class_name + "." + nome;

    if (gravar) {
        obter_estaticos()[chave] = dois_slots(desc) ? ctx.pop2valor() : ctx.pop();
    } else {
        empilhar_valor(ctx, desc, obter_estaticos()[chave]);
    }
}

// Byte 0xB2: getstatic
template <typename Context> inline void getstatic_JVM(Context& ctx) { acessar_estatico(ctx, false); }
// Byte 0xB3: putstatic
template <typename Context> inline void putstatic_JVM(Context& ctx) { acessar_estatico(ctx, true); }

inline void acessar_campo(VMContext& ctx, bool gravar) {
    std::string classe_nome, nome, desc;
    if (!extrair_ref_cp(ctx, gravar ? "putfield" : "getfield", classe_nome, nome, desc)) return;

    int64_t valor = 0;
    if (gravar) valor = dois_slots(desc) ? ctx.pop2valor() : ctx.pop();

    ObjetoHeap* o = obter_objeto(ctx.pop());
    if (!o) {
        ctx.lancar("java/lang/NullPointerException", "campo " + nome);
        return;
    }
    const ClassFile* dono = dono_do_campo(classe_nome, nome);
    const std::string chave = (dono ? dono->this_class_name : classe_nome) + "." + nome;

    if (gravar) o->campos[chave] = valor;
    else empilhar_valor(ctx, desc, o->campos[chave]); // campo nunca gravado vale 0/null
}

// Byte 0xB4: getfield
template <typename Context> inline void getfield_JVM(Context& ctx) { acessar_campo(ctx, false); }
// Byte 0xB5: putfield
template <typename Context> inline void putfield_JVM(Context& ctx) { acessar_campo(ctx, true); }

/*==================================================*/
/*             CHAMADAS (0xB6..0xBA)                */
/*==================================================*/
enum TipoChamada { CHAMADA_VIRTUAL, CHAMADA_ESPECIAL, CHAMADA_ESTATICA };

inline void preparar_frame(VMContext& ctx, const ClassFile* dono, const MethodInfo* m, int32_t obj_ref,
                           const std::vector<int32_t>& slots) {
    std::unique_ptr<VMContext> frame(new VMContext(dono, m));
    size_t local = 0;
    if (!(m->access_flags & 0x0008)) frame->set_local(local++, obj_ref); // nao static: this
    for (int32_t s : slots) frame->set_local(local++, s);
    if (frame->erro_execucao) ctx.erro_execucao = true;
    else ctx.chamada = std::move(frame); // o laco principal executa em seguida
}

inline void invocar(VMContext& ctx, TipoChamada tipo, const std::string& classe_nome, const std::string& nome,
                    const std::string& desc) {
    std::vector<std::string> params;
    std::string retorno;
    separar_descritor(desc, params, retorno);

    std::vector<int32_t> slots;
    if (!desempilhar_argumentos(ctx, params, slots)) return;

    int32_t obj_ref = 0;
    if (tipo != CHAMADA_ESTATICA) {
        obj_ref = ctx.pop();
        if (!obter_objeto(obj_ref)) {
            ctx.lancar("java/lang/NullPointerException", nome_java(classe_nome) + "." + nome);
            return;
        }
    }

    const ClassFile* referida = classe_usuario(classe_nome);
    const ClassFile* dono = nullptr;
    const MethodInfo* m = nullptr;

    if (tipo == CHAMADA_ESTATICA) {
        if (referida) m = metodo_na_cadeia(referida, nome, desc, dono);
        if (m && !inicializar_classe(&ctx, dono)) return;
    } else if (tipo == CHAMADA_ESPECIAL) {
        if (referida) {
            if (nome == "<init>") {
                m = metodo_declarado(referida, nome, desc);
                dono = referida;
            } else {
                m = metodo_na_cadeia(referida, nome, desc, dono);
                if (!m) m = metodo_default(referida, nome, desc, dono);
            }
        }
    } else {
        if (referida) { // metodo private (Java 11+ usa invokevirtual): nao ha despacho
            const MethodInfo* p = metodo_declarado(referida, nome, desc);
            if (p && (p->access_flags & 0x0002)) {
                m = p;
                dono = referida;
            }
        }
        const ClassFile* real = obter_objeto(obj_ref)->classe;
        if (!m && real) m = metodo_virtual(real, nome, desc, dono);
    }

    if (m && m->code_attr.has_code) {
        preparar_frame(ctx, dono, m, obj_ref, slots);
        return;
    }

    // Sem bytecode do usuario: metodo nativo, possivelmente herdado (ex.: Exception, Object)
    std::string alvo = classe_nome;
    while (!alvo.empty() && alvo[0] != '[' && !classe_nativa(alvo) && classe_usuario(alvo)) {
        alvo = superclasse_de(alvo);
    }
    int64_t valor = 0;
    if (chamar_nativo(ctx, alvo, nome, desc, params, obj_ref, juntar_slots(params, slots), valor)) {
        if (!ctx.excecao && !ctx.erro_execucao) empilhar_valor(ctx, retorno, valor);
        return;
    }

    // Ultimo recurso para metodos static: bytecode da pasta java/ (ex.: Math.floorDiv)
    if (tipo == CHAMADA_ESTATICA && classe_nativa(classe_nome) && classe_disponivel(classe_nome)) {
        const ClassFile* c = buscar_classe(classe_nome);
        const MethodInfo* real = c ? metodo_declarado(c, nome, desc) : nullptr;
        if (real && real->code_attr.has_code) {
            preparar_frame(ctx, c, real, 0, slots);
            return;
        }
    }

    ctx.lancar(m && (m->access_flags & 0x0400) ? "java/lang/AbstractMethodError" : "java/lang/NoSuchMethodError",
               nome_java(classe_nome) + "." + nome + desc + " (nao suportado ou inexistente)");
}

// Byte 0xB6: invokevirtual
template <typename Context>
inline void invokevirtual_JVM(Context& ctx) {
    std::string c, n, d;
    if (extrair_ref_cp(ctx, "invokevirtual", c, n, d)) invocar(ctx, CHAMADA_VIRTUAL, c, n, d);
}
// Byte 0xB7: invokespecial - Construtor (<init>), metodos privados ou super
template <typename Context>
inline void invokespecial_JVM(Context& ctx) {
    std::string c, n, d;
    if (extrair_ref_cp(ctx, "invokespecial", c, n, d)) invocar(ctx, CHAMADA_ESPECIAL, c, n, d);
}
// Byte 0xB8: invokestatic
template <typename Context>
inline void invokestatic_JVM(Context& ctx) {
    std::string c, n, d;
    if (extrair_ref_cp(ctx, "invokestatic", c, n, d)) invocar(ctx, CHAMADA_ESTATICA, c, n, d);
}
// Byte 0xB9: invokeinterface (4 bytes de operandos)
template <typename Context>
inline void invokeinterface_JVM(Context& ctx) {
    std::string c, n, d;
    if (!extrair_ref_cp(ctx, "invokeinterface", c, n, d)) return;
    ctx.pc += 2; // count e byte reservado
    invocar(ctx, CHAMADA_VIRTUAL, c, n, d);
}

// Texto de uma constante usada como argumento do StringConcatFactory
inline std::u16string texto_constante(VMContext& ctx, uint16_t idx) {
    const auto& cp = ctx.classe->constant_pool;
    if (idx == 0 || idx >= cp.size()) return u"";
    const auto& e = cp[idx];
    switch (e.tag) {
        case 3: return valor_para_texto(ctx, "I", static_cast<int32_t>(e.bytes_val));
        case 4: return valor_para_texto(ctx, "F", static_cast<int32_t>(e.bytes_val));
        case 5: return valor_para_texto(ctx, "J", static_cast<int64_t>(e.long_bytes_val));
        case 6: return valor_para_texto(ctx, "D", static_cast<int64_t>(e.long_bytes_val));
        default: return de_utf8(resolver_cp_string(cp, idx));
    }
}

// Byte 0xBA: invokedynamic - suporta a concatenacao de String do Java 9+
template <typename Context>
inline void invokedynamic_JVM(Context& ctx) {
    uint16_t idx = 0;
    if (!ler_indice_cp(ctx, "invokedynamic", idx)) return;
    ctx.pc += 2; // dois bytes reservados

    const auto& cp = ctx.classe->constant_pool;
    const auto& entry = cp[idx];
    if (entry.tag != 18 || entry.index2 >= cp.size()) { ctx.erro_execucao = true; return; }
    const std::string nome = resolver_cp_string(cp, cp[entry.index2].index1);
    const std::string desc = resolver_cp_string(cp, cp[entry.index2].index2);

    // Atributo BootstrapMethods: { method_handle, n, argumentos[n] }
    std::string fabrica;
    std::vector<uint16_t> estaticos;
    for (const auto& attr : ctx.classe->attributes) {
        if (attr.name != "BootstrapMethods") continue;
        const auto& b = attr.info;
        auto u2 = [&b](size_t p) -> uint16_t {
            return (p + 1 < b.size()) ? static_cast<uint16_t>((b[p] << 8) | b[p + 1]) : 0;
        };
        size_t p = 2;
        for (uint16_t i = 0; i < entry.index1; ++i) p += 4u + 2u * u2(p + 2);
        uint16_t handle = u2(p), n = u2(p + 2);
        for (uint16_t i = 0; i < n; ++i) estaticos.push_back(u2(p + 4u + 2u * i));
        if (handle < cp.size() && cp[handle].index1 < cp.size()) {
            fabrica = resolver_cp_string(cp, cp[cp[handle].index1].index1);
        }
    }
    if (fabrica != "java/lang/invoke/StringConcatFactory") {
        ctx.lancar("java/lang/NoSuchMethodError",
                   "invokedynamic nao suportado (lambdas e referencias a metodo)");
        return;
    }

    std::vector<std::string> params;
    std::string retorno;
    separar_descritor(desc, params, retorno);
    std::vector<int32_t> slots;
    if (!desempilhar_argumentos(ctx, params, slots)) return;
    std::vector<int64_t> valores = juntar_slots(params, slots);

    std::u16string receita(params.size(), u'\x01');
    if (nome == "makeConcatWithConstants" && !estaticos.empty()) {
        receita = de_utf8(resolver_cp_string(cp, estaticos[0]));
    }

    std::u16string resultado;
    size_t arg = 0, constante = 1;
    for (char16_t c : receita) {
        if (c == 1 && arg < params.size()) {
            // "texto" + char[] mostra a referencia, nao o conteudo
            resultado += (params[arg][0] == '[') ? texto_de(ctx, static_cast<int32_t>(valores[arg]))
                                                 : valor_para_texto(ctx, params[arg], valores[arg]);
            ++arg;
        } else if (c == 2 && constante < estaticos.size()) {
            resultado += texto_constante(ctx, estaticos[constante++]);
        } else {
            resultado += c;
        }
        if (ctx.excecao || ctx.erro_execucao) return;
    }
    if (resultado.size() > LIMITE_ELEMENTOS) throw std::bad_alloc();
    ctx.push(nova_string(resultado));
}

/*==================================================*/
/*              OBJETOS E ARRAYS                    */
/*==================================================*/
// Byte 0xBB: new - Instancia um objeto na Heap (sem limite de 254)
template <typename Context>
inline void new_obj(Context& ctx) {
    uint16_t idx = 0;
    if (!ler_indice_cp(ctx, "new", idx)) return;
    const std::string nome = resolver_cp_string(ctx.classe->constant_pool, idx);

    const ClassFile* c = classe_usuario(nome);
    if (c) {
        if (c->access_flags & 0x0600) { // interface ou abstract
            ctx.lancar("java/lang/Error", "InstantiationError: " + nome_java(nome));
            return;
        }
        if (!inicializar_classe(&ctx, c)) return;
        ctx.push(alocar_objeto(c->this_class_name, c));
    } else if (classe_nativa(nome)) {
        ctx.push(alocar_objeto(nome));
    } else {
        ctx.lancar("java/lang/NoClassDefFoundError", nome);
    }
}

// Byte 0xBC: newarray - array de tipo primitivo
template <typename Context>
inline void newarray(Context& ctx) {
    if (ctx.pc >= ctx.code.size()) { ctx.erro_execucao = true; return; }
    uint8_t atype = ctx.code[ctx.pc++];
    static const char* tipos[] = {"[Z", "[C", "[F", "[D", "[B", "[S", "[I", "[J"};
    if (atype < 4 || atype > 11) {
        std::cerr << "Erro: atype invalido em newarray (" << static_cast<int>(atype) << ")\n";
        ctx.erro_execucao = true;
        return;
    }
    int32_t count = ctx.pop();
    if (count < 0) {
        ctx.lancar("java/lang/NegativeArraySizeException", std::to_string(count));
        return;
    }
    ctx.push(alocar_array(tipos[atype - 4], count));
}

// Byte 0xBD: anewarray - array de referencias
template <typename Context>
inline void anewarray(Context& ctx) {
    uint16_t idx = 0;
    if (!ler_indice_cp(ctx, "anewarray", idx)) return;
    const std::string elemento = resolver_cp_string(ctx.classe->constant_pool, idx);
    int32_t count = ctx.pop();
    if (count < 0) {
        ctx.lancar("java/lang/NegativeArraySizeException", std::to_string(count));
        return;
    }
    const std::string tipo = (!elemento.empty() && elemento[0] == '[') ? "[" + elemento : "[L" + elemento + ";";
    ctx.push(alocar_array(tipo, count));
}

// Byte 0xBE: arraylength
template <typename Context>
inline void arraylength(Context& ctx) {
    ObjetoHeap* a = obter_objeto(ctx.pop());
    if (!a) {
        ctx.lancar("java/lang/NullPointerException", "arraylength");
        return;
    }
    ctx.push(static_cast<int32_t>(a->elementos.size()));
}

// Byte 0xBF: athrow - o laco principal procura o catch na tabela de excecoes
template <typename Context>
inline void athrow(Context& ctx) {
    int32_t exc_ref = ctx.pop();
    if (!obter_objeto(exc_ref)) {
        ctx.lancar("java/lang/NullPointerException", "throw null");
        return;
    }
    ctx.excecao = exc_ref;
}

// Byte 0xC0: checkcast
template <typename Context>
inline void checkcast(Context& ctx) {
    uint16_t idx = 0;
    if (!ler_indice_cp(ctx, "checkcast", idx)) return;
    ObjetoHeap* o = obter_objeto(ctx.top());
    if (!o) return;
    const std::string alvo = resolver_cp_string(ctx.classe->constant_pool, idx);
    if (!eh_subtipo(o->classe_nome, alvo)) {
        ctx.lancar("java/lang/ClassCastException",
                   nome_java(o->classe_nome) + " cannot be cast to " + nome_java(alvo));
    }
}

// Byte 0xC1: instanceof
template <typename Context>
inline void instanceof_JVM(Context& ctx) {
    uint16_t idx = 0;
    if (!ler_indice_cp(ctx, "instanceof", idx)) return;
    ObjetoHeap* o = obter_objeto(ctx.pop());
    const std::string alvo = resolver_cp_string(ctx.classe->constant_pool, idx);
    ctx.push(o && eh_subtipo(o->classe_nome, alvo) ? 1 : 0);
}
// Byte 0xC2: monitorenter - Adquire monitor de objectref (lanca NullPointerException se 0)
template <typename Context>
inline void monitorenter(Context& ctx) {
    if (ctx.empty()) {
        std::cerr << "Erro: pilha vazia em monitorenter no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t obj_ref = ctx.pop();
    if (ctx.erro_execucao) return;

    if (obj_ref == 0) {
        ctx.lancar("java/lang/NullPointerException");
        return;
    }
}
// Byte 0xC3: monitorexit - Libera monitor de objectref (lanca NullPointerException se 0)
template <typename Context>
inline void monitorexit(Context& ctx) {
    if (ctx.empty()) {
        std::cerr << "Erro: pilha vazia em monitorexit no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t obj_ref = ctx.pop();
    if (ctx.erro_execucao) return;

    if (obj_ref == 0) {
        ctx.lancar("java/lang/NullPointerException");
        return;
    }
}
// Byte 0xC4: wide - Estende indice de variavel local para 16 bits (e constante para 16 bits em iinc)
template <typename Context>
inline void wide(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;

    if (ctx.pc >= ctx.code.size()) {
        std::cerr << "Erro: wide sem sub-opcode no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    uint8_t sub_op = ctx.code[ctx.pc++];

    if (sub_op == 0x84) {
        if (static_cast<size_t>(ctx.pc) + 3 >= ctx.code.size()) {
            std::cerr << "Erro: wide iinc truncado no PC=" << base_pc << "\n";
            ctx.erro_execucao = true;
            return;
        }
        uint16_t idx = static_cast<uint16_t>(
            (static_cast<uint16_t>(ctx.code[ctx.pc]) << 8) |
             static_cast<uint16_t>(ctx.code[ctx.pc + 1])
        );
        int16_t inc = ler_i16_be(ctx.code, static_cast<size_t>(ctx.pc) + 2);
        ctx.pc += 4;

        if (static_cast<size_t>(idx) >= ctx.locais.size()) {
            std::cerr << "Erro: indice local fora dos limites em wide iinc: " << idx << "\n";
            ctx.erro_execucao = true;
            return;
        }
        ctx.locais[idx] = static_cast<int32_t>(static_cast<uint32_t>(ctx.locais[idx]) + static_cast<uint32_t>(static_cast<int32_t>(inc)));
        return;
    }

    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size()) {
        std::cerr << "Erro: wide sem indice de 2 bytes no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    uint16_t idx = static_cast<uint16_t>(
        (static_cast<uint16_t>(ctx.code[ctx.pc]) << 8) |
         static_cast<uint16_t>(ctx.code[ctx.pc + 1])
    );
    ctx.pc += 2;

    if (static_cast<size_t>(idx) >= ctx.locais.size()) {
        std::cerr << "Erro: indice local fora dos limites em wide: " << idx << "\n";
        ctx.erro_execucao = true;
        return;
    }

    switch (sub_op) {
        case 0x15:
        case 0x17:
        case 0x19:
            ctx.push(ctx.locais[idx]);
            break;

        case 0x16:
        case 0x18:
            if (static_cast<size_t>(idx) + 1 >= ctx.locais.size()) {
                std::cerr << "Erro: indice local de 2 slots fora dos limites em wide load\n";
                ctx.erro_execucao = true;
                return;
            }
            ctx.push(ctx.locais[idx]);
            ctx.push(ctx.locais[idx + 1]);
            break;

        case 0x36:
        case 0x38:
        case 0x3A:
            if (ctx.empty()) {
                std::cerr << "Erro: pilha vazia em wide store\n";
                ctx.erro_execucao = true;
                return;
            }
            ctx.locais[idx] = ctx.pop();
            break;

        case 0x37:
        case 0x39:
            if (ctx.size() < 2 || static_cast<size_t>(idx) + 1 >= ctx.locais.size()) {
                std::cerr << "Erro: pilha ou variaveis locais insuficientes em wide store 2 slots\n";
                ctx.erro_execucao = true;
                return;
            }
            ctx.locais[idx + 1] = ctx.pop();
            ctx.locais[idx]     = ctx.pop();
            break;

        case 0xA9: {
            int32_t addr = ctx.locais[idx];
            if (addr < 0 || static_cast<size_t>(addr) >= ctx.code.size()) {
                std::cerr << "Erro: endereco invalido em wide ret: " << addr << "\n";
                ctx.erro_execucao = true;
                return;
            }
            ctx.pc = static_cast<uint32_t>(addr);
            break;
        }

        default:
            std::cerr << "Erro: sub-opcode invalido em wide: 0x" << std::hex
                      << static_cast<int>(sub_op) << std::dec << "\n";
            ctx.erro_execucao = true;
            break;
    }
}
// Byte 0xC5: multianewarray - Aloca array multidimensional (2 bytes CP + 1 byte dimensions)
inline int32_t criar_multiarray(const std::string& tipo, const std::vector<int32_t>& contagens, size_t nivel) {
    int32_t ref = alocar_array(tipo, contagens[nivel]);
    if (nivel + 1 < contagens.size()) {
        ObjetoHeap* a = obter_objeto(ref);
        for (size_t i = 0; i < a->elementos.size(); ++i) {
            a->elementos[i] = criar_multiarray(tipo.substr(1), contagens, nivel + 1);
        }
    }
    return ref;
}

template <typename Context>
inline void multianewarray(Context& ctx) {
    uint16_t cp_index = 0;
    if (!ler_indice_cp(ctx, "multianewarray", cp_index)) return;
    if (ctx.pc >= ctx.code.size()) { ctx.erro_execucao = true; return; }
    uint8_t dimensions = ctx.code[ctx.pc++];

    if (dimensions == 0 || ctx.size() < static_cast<size_t>(dimensions)) {
        std::cerr << "Erro: dimensoes invalidas em multianewarray\n";
        ctx.erro_execucao = true;
        return;
    }

    std::vector<int32_t> contagens(dimensions, 0);
    for (int i = static_cast<int>(dimensions) - 1; i >= 0; --i) {
        contagens[static_cast<size_t>(i)] = ctx.pop();
    }
    for (int32_t n : contagens) {
        if (n < 0) {
            ctx.lancar("java/lang/NegativeArraySizeException", std::to_string(n));
            return;
        }
    }
    ctx.push(criar_multiarray(resolver_cp_string(ctx.classe->constant_pool, cp_index), contagens, 0));
}
// Byte 0xC6: ifnull - Desvia se referencia no topo da pilha for 0 (null)
template <typename Context>
inline void ifnull(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;

    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size()) {
        std::cerr << "Erro: ifnull sem offset de 16 bits no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int16_t branch = ler_i16_be(ctx.code, ctx.pc);
    ctx.pc += 2;

    if (ctx.empty()) {
        std::cerr << "Erro: pilha vazia em ifnull no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t ref = ctx.pop();
    if (ctx.erro_execucao) return;

    if (ref == 0) {
        uint32_t novo_pc = 0;
        if (!aplicar_salto_relativo(base_pc, static_cast<int32_t>(branch), ctx.code.size(), novo_pc)) {
            std::cerr << "Erro: salto invalido em ifnull no PC=" << base_pc << "\n";
            ctx.erro_execucao = true;
            return;
        }
        ctx.pc = novo_pc;
    }
}
// Byte 0xC7: ifnonnull - Desvia se referencia no topo da pilha nao for 0 (nao-null)
template <typename Context>
inline void ifnonnull(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;

    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size()) {
        std::cerr << "Erro: ifnonnull sem offset de 16 bits no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int16_t branch = ler_i16_be(ctx.code, ctx.pc);
    ctx.pc += 2;

    if (ctx.empty()) {
        std::cerr << "Erro: pilha vazia em ifnonnull no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t ref = ctx.pop();
    if (ctx.erro_execucao) return;

    if (ref != 0) {
        uint32_t novo_pc = 0;
        if (!aplicar_salto_relativo(base_pc, static_cast<int32_t>(branch), ctx.code.size(), novo_pc)) {
            std::cerr << "Erro: salto invalido em ifnonnull no PC=" << base_pc << "\n";
            ctx.erro_execucao = true;
            return;
        }
        ctx.pc = novo_pc;
    }
}
// Byte 0xC8: goto_w - Salto incondicional com deslocamento de 32 bits (4 bytes)
template <typename Context>
inline void goto_w(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;

    if (static_cast<size_t>(ctx.pc) + 3 >= ctx.code.size()) {
        std::cerr << "Erro: goto_w sem offset de 32 bits no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t branch = ler_i32_be(ctx.code, ctx.pc);
    ctx.pc += 4;

    uint32_t novo_pc = 0;
    if (!aplicar_salto_relativo(base_pc, branch, ctx.code.size(), novo_pc)) {
        std::cerr << "Erro: salto invalido em goto_w no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }
    ctx.pc = novo_pc;
}
// Byte 0xC9: jsr_w - Jump subroutine com deslocamento de 32 bits (4 bytes)
template <typename Context>
inline void jsr_w(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;

    if (static_cast<size_t>(ctx.pc) + 3 >= ctx.code.size()) {
        std::cerr << "Erro: jsr_w sem offset de 32 bits no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t branch = ler_i32_be(ctx.code, ctx.pc);
    ctx.pc += 4;

    uint32_t retorno_pc = base_pc + 5u;
    ctx.push(static_cast<int32_t>(retorno_pc));
    if (ctx.erro_execucao) return;

    uint32_t novo_pc = 0;
    if (!aplicar_salto_relativo(base_pc, branch, ctx.code.size(), novo_pc)) {
        std::cerr << "Erro: salto invalido em jsr_w no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }
    ctx.pc = novo_pc;
}
// Byte 0xCA: breakpoint - Opcode reservado para depuradores na JVM
template <typename Context>
inline void breakpoint_JVM(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;
    std::cerr << "Erro: opcode reservado 'breakpoint' (0xCA) encontrado no PC="
              << base_pc << "\n";
    ctx.erro_execucao = true;
}
// Byte 0xCB: impdep1 - Opcode reservado dependente da implementacao na JVM
template <typename Context>
inline void impdep1_JVM(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;
    std::cerr << "Erro: opcode reservado 'impdep1' (0xCB) encontrado no PC="
              << base_pc << "\n";
    ctx.erro_execucao = true;
}
// Byte 0xCC: impdep2 - Opcode reservado dependente da implementacao na JVM
template <typename Context>
inline void impdep2_JVM(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;
    std::cerr << "Erro: opcode reservado 'impdep2' (0xCC) encontrado no PC="
              << base_pc << "\n";
    ctx.erro_execucao = true;
}
// Byte 0xCD..0xFF: opcodes nao implementados
template <typename Context>
inline void no_implementation(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;
    std::cerr << "Erro: opcode não implementado encontrado no PC="
              << base_pc << "\n";
    ctx.erro_execucao = true;
}

/*======TABELA HASH FUNÇÕES BYTECODE=====*/
template <typename Context>
inline const std::unordered_map<uint8_t, void (*)(Context&)>& get_instruction() {
    typedef void (*OperationFunc)(Context&);

    static const std::unordered_map<uint8_t, OperationFunc> BYTECODE = [] {
        std::unordered_map<uint8_t, OperationFunc> map;

        map[0x00] = nop<Context>;
        map[0x01] = aconst_null<Context>;
        map[0x02] = iconst_m1<Context>;

        map[0x03] = iconst_0<Context>;
        map[0x04] = iconst_1<Context>;
        map[0x05] = iconst_2<Context>;
        map[0x06] = iconst_3<Context>;
        map[0x07] = iconst_4<Context>;
        map[0x08] = iconst_5<Context>;
        map[0x09] = lconst_0<Context>;
        map[0x0A] = lconst_1<Context>;
        map[0x0B] = fconst_0<Context>;
        map[0x0C] = fconst_1<Context>;
        map[0x0D] = fconst_2<Context>;
        map[0x0E] = dconst_0<Context>;
        map[0x0F] = dconst_1<Context>;

        map[0x10] = bipush<Context>;
        map[0x11] = sipush<Context>;
        map[0x12] = ldc<Context>;
        map[0x13] = ldc_w<Context>;
        map[0x14] = ldc2_w<Context>;

        map[0x15] = iload<Context>;
        map[0x16] = lload<Context>;
        map[0x17] = fload<Context>;
        map[0x18] = dload<Context>;
        map[0x19] = aload<Context>;

        map[0x1A] = iload_0<Context>;
        map[0x1B] = iload_1<Context>;
        map[0x1C] = iload_2<Context>;
        map[0x1D] = iload_3<Context>;
        map[0x1E] = lload_0<Context>;
        map[0x1F] = lload_1<Context>;
        map[0x20] = lload_2<Context>;
        map[0x21] = lload_3<Context>;
        map[0x22] = fload_0<Context>;
        map[0x23] = fload_1<Context>;
        map[0x24] = fload_2<Context>;
        map[0x25] = fload_3<Context>;
        map[0x26] = dload_0<Context>;
        map[0x27] = dload_1<Context>;
        map[0x28] = dload_2<Context>;
        map[0x29] = dload_3<Context>;
        map[0x2A] = aload_0<Context>;
        map[0x2B] = aload_1<Context>;
        map[0x2C] = aload_2<Context>;
        map[0x2D] = aload_3<Context>;

        map[0x2E] = iaload<Context>;
        map[0x2F] = laload<Context>;
        map[0x30] = faload<Context>;
        map[0x31] = daload<Context>;
        map[0x32] = aaload<Context>;
        map[0x33] = baload<Context>;
        map[0x34] = caload<Context>;
        map[0x35] = saload<Context>;

        map[0x36] = istore<Context>;
        map[0x37] = lstore<Context>;
        map[0x38] = fstore<Context>;
        map[0x39] = dstore<Context>;
        map[0x3A] = astore<Context>;

        map[0x3B] = istore_0<Context>;
        map[0x3C] = istore_1<Context>;
        map[0x3D] = istore_2<Context>;
        map[0x3E] = istore_3<Context>;
        map[0x3F] = lstore_0<Context>;
        map[0x40] = lstore_1<Context>;
        map[0x41] = lstore_2<Context>;
        map[0x42] = lstore_3<Context>;
        map[0x43] = fstore_0<Context>;
        map[0x44] = fstore_1<Context>;
        map[0x45] = fstore_2<Context>;
        map[0x46] = fstore_3<Context>;
        map[0x47] = dstore_0<Context>;
        map[0x48] = dstore_1<Context>;
        map[0x49] = dstore_2<Context>;
        map[0x4A] = dstore_3<Context>;
        map[0x4B] = astore_0<Context>;
        map[0x4C] = astore_1<Context>;
        map[0x4D] = astore_2<Context>;
        map[0x4E] = astore_3<Context>;

        map[0x4F] = iastore<Context>;
        map[0x50] = lastore<Context>;
        map[0x51] = fastore<Context>;
        map[0x52] = dastore<Context>;
        map[0x53] = aastore<Context>;
        map[0x54] = bastore<Context>;
        map[0x55] = castore<Context>;
        map[0x56] = sastore<Context>;

        map[0x57] = pop<Context>;
        map[0x58] = pop2<Context>;
        map[0x59] = dup<Context>;
        map[0x5A] = dup_x1<Context>;
        map[0x5B] = dup_x2<Context>;
        map[0x5C] = dup2<Context>;
        map[0x5D] = dup2_x1<Context>;
        map[0x5E] = dup2_x2<Context>;
        map[0x5F] = swap<Context>;

        map[0x60] = iadd<Context>;
        map[0x61] = ladd<Context>;
        map[0x62] = fadd<Context>;
        map[0x63] = dadd<Context>;

        map[0x64] = isub<Context>;
        map[0x65] = lsub<Context>;
        map[0x66] = fsub<Context>;
        map[0x67] = dsub<Context>;

        map[0x68] = imul<Context>;
        map[0x69] = lmul<Context>;
        map[0x6A] = fmul<Context>;
        map[0x6B] = dmul<Context>;

        map[0x6C] = idiv<Context>;
        map[0x6D] = ldiv_JVM<Context>;
        map[0x6E] = fdiv_JVM<Context>;
        map[0x6F] = ddiv<Context>;

        map[0x70] = irem<Context>;
        map[0x71] = lrem<Context>;
        map[0x72] = frem<Context>;
        map[0x73] = drem<Context>;

        map[0x74] = ineg<Context>;
        map[0x75] = lneg<Context>;
        map[0x76] = fneg<Context>;
        map[0x77] = dneg<Context>;

        map[0x78] = ishl<Context>;
        map[0x79] = lshl<Context>;
        map[0x7A] = ishr<Context>;
        map[0x7B] = lshr<Context>;
        map[0x7C] = iushr<Context>;
        map[0x7D] = lushr<Context>;

        map[0x7E] = iand<Context>;
        map[0x7F] = land<Context>;
        map[0x80] = ior<Context>;
        map[0x81] = lor<Context>;
        map[0x82] = ixor<Context>;
        map[0x83] = lxor<Context>;

        map[0x84] = iinc<Context>;
        map[0x85] = i2l<Context>;
        map[0x86] = i2f<Context>;
        map[0x87] = i2d<Context>;
        map[0x88] = l2i<Context>;
        map[0x89] = l2f<Context>;
        map[0x8A] = l2d<Context>;
        map[0x8B] = f2i<Context>;
        map[0x8C] = f2l<Context>;
        map[0x8D] = f2d<Context>;
        map[0x8E] = d2i<Context>;
        map[0x8F] = d2l<Context>;
        map[0x90] = d2f<Context>;
        map[0x91] = i2b<Context>;
        map[0x92] = i2c<Context>;
        map[0x93] = i2s<Context>;

        map[0x94] = lcmp<Context>;
        map[0x95] = fcmpl<Context>;
        map[0x96] = fcmpg<Context>;
        map[0x97] = dcmpl<Context>;
        map[0x98] = dcmpg<Context>;
        map[0x99] = ifeq<Context>;
        map[0x9A] = ifne<Context>;
        map[0x9B] = iflt<Context>;
        map[0x9C] = ifge<Context>;
        map[0x9D] = ifgt<Context>;
        map[0x9E] = ifle<Context>;
        map[0x9F] = if_icmpeq<Context>;
        map[0xA0] = if_icmpne<Context>;
        map[0xA1] = if_icmplt<Context>;
        map[0xA2] = if_icmpge<Context>;
        map[0xA3] = if_icmpgt<Context>;
        map[0xA4] = if_icmple<Context>;
        map[0xA5] = if_acmpeq<Context>;
        map[0xA6] = if_acmpne<Context>;

        map[0xA7] = goto_JVM<Context>;
        map[0xA8] = jsr<Context>;
        map[0xA9] = ret<Context>;
        map[0xAA] = tableswitch<Context>;
        map[0xAB] = lookupswitch<Context>;

        map[0xAC] = ireturn<Context>;
        map[0xAD] = lreturn<Context>;
        map[0xAE] = freturn<Context>;
        map[0xAF] = dreturn<Context>;
        map[0xB0] = areturn<Context>;
        map[0xB1] = return_void<Context>;

        map[0xB2] = getstatic_JVM<Context>;
        map[0xB3] = putstatic_JVM<Context>;
        map[0xB4] = getfield_JVM<Context>;
        map[0xB5] = putfield_JVM<Context>;
        map[0xB6] = invokevirtual_JVM<Context>;
        map[0xB7] = invokespecial_JVM<Context>;
        map[0xB8] = invokestatic_JVM<Context>;
        map[0xB9] = invokeinterface_JVM<Context>;
        map[0xBA] = invokedynamic_JVM<Context>;

        map[0xBB] = new_obj<Context>;
        map[0xBC] = newarray<Context>;
        map[0xBD] = anewarray<Context>;
        map[0xBE] = arraylength<Context>;
        map[0xBF] = athrow<Context>;

        map[0xC0] = checkcast<Context>;
        map[0xC1] = instanceof_JVM<Context>;
        map[0xC2] = monitorenter<Context>;
        map[0xC3] = monitorexit<Context>;
        map[0xC4] = wide<Context>;
        map[0xC5] = multianewarray<Context>;
        map[0xC6] = ifnull<Context>;
        map[0xC7] = ifnonnull<Context>;
        map[0xC8] = goto_w<Context>;
        map[0xC9] = jsr_w<Context>;

        map[0xCA] = breakpoint_JVM<Context>;
        map[0xCB] = impdep1_JVM<Context>;
        map[0xCC] = impdep2_JVM<Context>;

        for (int op = 0xCD; op <= 0xFF; ++op) {
            map[static_cast<uint8_t>(op)] = no_implementation<Context>;
        }

        return map;
    }();
    return BYTECODE;
}

#endif

/*==================================================*/
/*  Informações sobre o desenvolvedor & assinatura  */
/*   Carlos Luan Silva Pereira - Eng. Mecatrônica   */
/*       Estudante da Universidade de Brasília      */
/*           Brasília - DF - 01/12/2026             */
/*==================================================*/

#ifndef BYTECODE_H
#define BYTECODE_H

#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "NATIVOS.h" // API Java simulada, excecoes e tipos

/*========Funções otimizadas para execução do bytecode JVM ===========*/

// Byte 0x00: Num faz nada
template <typename Context>
inline void nop(Context& ctx){
    (void)ctx;
}
// Byte 0x01: Empilha null (0)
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
// Byte 0x0E: Empilha double 0.0 no topo da pilha
template <typename Context>
inline void dconst_0(Context& ctx){
    ctx.push(INT32_C(0x00000000));
    ctx.push(INT32_C(0x00000000));
}
// Byte 0x0F: Empilha double 1.0 no topo da pilha
template <typename Context>
inline void dconst_1(Context& ctx){
    ctx.push(INT32_C(0x3FF00000));
    ctx.push(INT32_C(0x00000000));
}
// Byte 0x10: bipush
template <typename Context>
inline void bipush(Context& ctx){
    uint8_t b1 = ctx.code[ctx.pc++];
    ctx.push(static_cast<int32_t>(static_cast<int8_t>(b1)));
}
// Byte 0x11: sipush
template <typename Context>
inline void sipush(Context& ctx){
    uint8_t b1 = ctx.code[ctx.pc++];
    uint8_t b2 = ctx.code[ctx.pc++];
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
        case 3:
        case 4:
            ctx.push(static_cast<int32_t>(entry.bytes_val));
            break;
        case 8: // String literal: objeto interno (a mesma sequencia devolve a mesma referencia)
            ctx.push(internar_string(mutf8_para_utf16(resolver_cp_string(cp, entry.index1))));
            break;
        case 7:
        case 15:
        case 16:
            std::cerr << "Erro: ldc de Class/MethodHandle/MethodType nao suportado (#" << cp_index << ")\n";
            ctx.erro_execucao = true;
            break;
        default:
            std::cerr << "Erro: tag nao suportada em " << mnemonico
                      << " (#" << cp_index << ", tag=" << static_cast<int>(entry.tag) << ")\n";
            ctx.erro_execucao = true;
            break;
    }
}

// Byte 0x12: ldc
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

// Byte 0x13: ldc_w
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

// Byte 0x14: ldc2_w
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
    if (entry.tag == 5 || entry.tag == 6) {
        uint64_t val = entry.long_bytes_val;
        int32_t high_word = static_cast<int32_t>(static_cast<uint32_t>(val >> 32));
        int32_t low_word  = static_cast<int32_t>(static_cast<uint32_t>(val & 0xFFFFFFFFULL));
        ctx.push(high_word);
        ctx.push(low_word);
    } else {
        std::cerr << "Erro: tag invalida em ldc2_w (#" << cp_index << ")\n";
        ctx.erro_execucao = true;
    }
}

// Byte 0x15..0x2D: loads
template <typename Context> inline void iload(Context& ctx) { ctx.push(ctx.get_local(ctx.code[ctx.pc++])); }
template <typename Context> inline void lload(Context& ctx) { uint8_t b = ctx.code[ctx.pc++]; ctx.push(ctx.get_local(b)); ctx.push(ctx.get_local(b + 1)); }
template <typename Context> inline void fload(Context& ctx) { ctx.push(ctx.get_local(ctx.code[ctx.pc++])); }
template <typename Context> inline void dload(Context& ctx) { uint8_t b = ctx.code[ctx.pc++]; ctx.push(ctx.get_local(b)); ctx.push(ctx.get_local(b + 1)); }
template <typename Context> inline void aload(Context& ctx) { ctx.push(ctx.get_local(ctx.code[ctx.pc++])); }

template <typename Context> inline void iload_0(Context& ctx) { ctx.push(ctx.get_local(0)); }
template <typename Context> inline void iload_1(Context& ctx) { ctx.push(ctx.get_local(1)); }
template <typename Context> inline void iload_2(Context& ctx) { ctx.push(ctx.get_local(2)); }
template <typename Context> inline void iload_3(Context& ctx) { ctx.push(ctx.get_local(3)); }

template <typename Context> inline void lload_0(Context& ctx) { ctx.push(ctx.get_local(0)); ctx.push(ctx.get_local(1)); }
template <typename Context> inline void lload_1(Context& ctx) { ctx.push(ctx.get_local(1)); ctx.push(ctx.get_local(2)); }
template <typename Context> inline void lload_2(Context& ctx) { ctx.push(ctx.get_local(2)); ctx.push(ctx.get_local(3)); }
template <typename Context> inline void lload_3(Context& ctx) { ctx.push(ctx.get_local(3)); ctx.push(ctx.get_local(4)); }

template <typename Context> inline void fload_0(Context& ctx) { ctx.push(ctx.get_local(0)); }
template <typename Context> inline void fload_1(Context& ctx) { ctx.push(ctx.get_local(1)); }
template <typename Context> inline void fload_2(Context& ctx) { ctx.push(ctx.get_local(2)); }
template <typename Context> inline void fload_3(Context& ctx) { ctx.push(ctx.get_local(3)); }

template <typename Context> inline void dload_0(Context& ctx) { ctx.push(ctx.get_local(0)); ctx.push(ctx.get_local(1)); }
template <typename Context> inline void dload_1(Context& ctx) { ctx.push(ctx.get_local(1)); ctx.push(ctx.get_local(2)); }
template <typename Context> inline void dload_2(Context& ctx) { ctx.push(ctx.get_local(2)); ctx.push(ctx.get_local(3)); }
template <typename Context> inline void dload_3(Context& ctx) { ctx.push(ctx.get_local(3)); ctx.push(ctx.get_local(4)); }

template <typename Context> inline void aload_0(Context& ctx) { ctx.push(ctx.get_local(0)); }
template <typename Context> inline void aload_1(Context& ctx) { ctx.push(ctx.get_local(1)); }
template <typename Context> inline void aload_2(Context& ctx) { ctx.push(ctx.get_local(2)); }
template <typename Context> inline void aload_3(Context& ctx) { ctx.push(ctx.get_local(3)); }

template <typename Context>
inline bool preparar_array_load(Context& ctx, const char* mnemonico, int32_t& arrayref, int32_t& index) {
    if (ctx.size() < 2) {
        std::cerr << "Erro: pilha insuficiente para " << mnemonico << " no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return false;
    }
    index = ctx.pop();
    arrayref = ctx.pop();
    if (ctx.erro_execucao) return false;
    if (arrayref == 0) {
        lancar(ctx, "java/lang/NullPointerException");
        return false;
    }
    if (index < 0) {
        lancar(ctx, "java/lang/ArrayIndexOutOfBoundsException", std::to_string(index));
        return false;
    }
    return true;
}

template <typename Context>
inline bool obter_array_seguro(Context& ctx, const char* mnemonico, int32_t arrayref, int32_t index, bool expect_64, ArrayInstancia*& out_arr) {
    auto& arrays = obter_heap_arrays();
    auto it = arrays.find(arrayref);
    if (it == arrays.end()) {
        std::cerr << "Erro: referencia de array invalida (" << arrayref << ") em " << mnemonico << "\n";
        ctx.erro_execucao = true;
        return false;
    }
    size_t len = expect_64 ? it->second.dados64.size() : it->second.dados.size();
    if (static_cast<size_t>(index) >= len) {
        lancar(ctx, "java/lang/ArrayIndexOutOfBoundsException", std::to_string(index));
        return false;
    }
    out_arr = &it->second;
    return true;
}

// Byte 0x2E..0x35: array loads
template <typename Context>
inline void iaload(Context& ctx) {
    int32_t arrayref = 0, index = 0;
    if (!preparar_array_load(ctx, "iaload", arrayref, index)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "iaload", arrayref, index, false, arr)) return;
    ctx.push(arr->dados[static_cast<size_t>(index)]);
}

template <typename Context>
inline void laload(Context& ctx) {
    int32_t arrayref = 0, index = 0;
    if (!preparar_array_load(ctx, "laload", arrayref, index)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "laload", arrayref, index, true, arr)) return;
    uint64_t raw = arr->dados64[static_cast<size_t>(index)];
    ctx.push(static_cast<int32_t>(raw >> 32));
    ctx.push(static_cast<int32_t>(raw & 0xFFFFFFFFULL));
}

template <typename Context>
inline void faload(Context& ctx) {
    int32_t arrayref = 0, index = 0;
    if (!preparar_array_load(ctx, "faload", arrayref, index)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "faload", arrayref, index, false, arr)) return;
    ctx.push(arr->dados[static_cast<size_t>(index)]);
}

template <typename Context>
inline void daload(Context& ctx) {
    int32_t arrayref = 0, index = 0;
    if (!preparar_array_load(ctx, "daload", arrayref, index)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "daload", arrayref, index, true, arr)) return;
    uint64_t raw = arr->dados64[static_cast<size_t>(index)];
    ctx.push(static_cast<int32_t>(raw >> 32));
    ctx.push(static_cast<int32_t>(raw & 0xFFFFFFFFULL));
}

template <typename Context>
inline void aaload(Context& ctx) {
    int32_t arrayref = 0, index = 0;
    if (!preparar_array_load(ctx, "aaload", arrayref, index)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "aaload", arrayref, index, false, arr)) return;
    ctx.push(arr->dados[static_cast<size_t>(index)]);
}

template <typename Context>
inline void baload(Context& ctx) {
    int32_t arrayref = 0, index = 0;
    if (!preparar_array_load(ctx, "baload", arrayref, index)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "baload", arrayref, index, false, arr)) return;
    ctx.push(static_cast<int32_t>(static_cast<int8_t>(arr->dados[static_cast<size_t>(index)] & 0xFF)));
}

template <typename Context>
inline void caload(Context& ctx) {
    int32_t arrayref = 0, index = 0;
    if (!preparar_array_load(ctx, "caload", arrayref, index)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "caload", arrayref, index, false, arr)) return;
    ctx.push(static_cast<int32_t>(static_cast<uint16_t>(arr->dados[static_cast<size_t>(index)] & 0xFFFF)));
}

template <typename Context>
inline void saload(Context& ctx) {
    int32_t arrayref = 0, index = 0;
    if (!preparar_array_load(ctx, "saload", arrayref, index)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "saload", arrayref, index, false, arr)) return;
    ctx.push(static_cast<int32_t>(static_cast<int16_t>(arr->dados[static_cast<size_t>(index)] & 0xFFFF)));
}

// Byte 0x36..0x4E: stores
template <typename Context> inline void istore(Context& ctx) { ctx.set_local(ctx.code[ctx.pc++], ctx.pop()); }
template <typename Context> inline void lstore(Context& ctx) { uint8_t b = ctx.code[ctx.pc++]; ctx.set_local(b + 1, ctx.pop()); ctx.set_local(b, ctx.pop()); }
template <typename Context> inline void fstore(Context& ctx) { ctx.set_local(ctx.code[ctx.pc++], ctx.pop()); }
template <typename Context> inline void dstore(Context& ctx) { uint8_t b = ctx.code[ctx.pc++]; ctx.set_local(b + 1, ctx.pop()); ctx.set_local(b, ctx.pop()); }
template <typename Context> inline void astore(Context& ctx) { ctx.set_local(ctx.code[ctx.pc++], ctx.pop()); }

template <typename Context> inline void istore_0(Context& ctx) { ctx.set_local(0, ctx.pop()); }
template <typename Context> inline void istore_1(Context& ctx) { ctx.set_local(1, ctx.pop()); }
template <typename Context> inline void istore_2(Context& ctx) { ctx.set_local(2, ctx.pop()); }
template <typename Context> inline void istore_3(Context& ctx) { ctx.set_local(3, ctx.pop()); }

template <typename Context> inline void lstore_0(Context& ctx) { ctx.set_local(1, ctx.pop()); ctx.set_local(0, ctx.pop()); }
template <typename Context> inline void lstore_1(Context& ctx) { ctx.set_local(2, ctx.pop()); ctx.set_local(1, ctx.pop()); }
template <typename Context> inline void lstore_2(Context& ctx) { ctx.set_local(3, ctx.pop()); ctx.set_local(2, ctx.pop()); }
template <typename Context> inline void lstore_3(Context& ctx) { ctx.set_local(4, ctx.pop()); ctx.set_local(3, ctx.pop()); }

template <typename Context> inline void fstore_0(Context& ctx) { ctx.set_local(0, ctx.pop()); }
template <typename Context> inline void fstore_1(Context& ctx) { ctx.set_local(1, ctx.pop()); }
template <typename Context> inline void fstore_2(Context& ctx) { ctx.set_local(2, ctx.pop()); }
template <typename Context> inline void fstore_3(Context& ctx) { ctx.set_local(3, ctx.pop()); }

template <typename Context> inline void dstore_0(Context& ctx) { ctx.set_local(1, ctx.pop()); ctx.set_local(0, ctx.pop()); }
template <typename Context> inline void dstore_1(Context& ctx) { ctx.set_local(2, ctx.pop()); ctx.set_local(1, ctx.pop()); }
template <typename Context> inline void dstore_2(Context& ctx) { ctx.set_local(3, ctx.pop()); ctx.set_local(2, ctx.pop()); }
template <typename Context> inline void dstore_3(Context& ctx) { ctx.set_local(4, ctx.pop()); ctx.set_local(3, ctx.pop()); }

template <typename Context> inline void astore_0(Context& ctx) { ctx.set_local(0, ctx.pop()); }
template <typename Context> inline void astore_1(Context& ctx) { ctx.set_local(1, ctx.pop()); }
template <typename Context> inline void astore_2(Context& ctx) { ctx.set_local(2, ctx.pop()); }
template <typename Context> inline void astore_3(Context& ctx) { ctx.set_local(3, ctx.pop()); }

template <typename Context>
inline bool preparar_array_store_1slot(Context& ctx, const char* mnemonico, int32_t& arrayref, int32_t& index, int32_t& value) {
    if (ctx.size() < 3) {
        std::cerr << "Erro: pilha insuficiente para " << mnemonico << " no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return false;
    }
    value = ctx.pop();
    index = ctx.pop();
    arrayref = ctx.pop();
    if (ctx.erro_execucao) return false;
    if (arrayref == 0) {
        lancar(ctx, "java/lang/NullPointerException");
        return false;
    }
    if (index < 0) {
        lancar(ctx, "java/lang/ArrayIndexOutOfBoundsException", std::to_string(index));
        return false;
    }
    return true;
}

template <typename Context>
inline bool preparar_array_store_2slots(Context& ctx, const char* mnemonico, int32_t& arrayref, int32_t& index, uint64_t& raw_64) {
    if (ctx.size() < 4) {
        std::cerr << "Erro: pilha insuficiente para " << mnemonico << " no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return false;
    }
    int32_t low_word = ctx.pop();
    int32_t high_word = ctx.pop();
    index = ctx.pop();
    arrayref = ctx.pop();
    if (ctx.erro_execucao) return false;
    if (arrayref == 0) {
        lancar(ctx, "java/lang/NullPointerException");
        return false;
    }
    if (index < 0) {
        lancar(ctx, "java/lang/ArrayIndexOutOfBoundsException", std::to_string(index));
        return false;
    }
    raw_64 = (static_cast<uint64_t>(static_cast<uint32_t>(high_word)) << 32) |
             static_cast<uint64_t>(static_cast<uint32_t>(low_word));
    return true;
}

// Byte 0x4F..0x56: array stores
template <typename Context>
inline void iastore(Context& ctx) {
    int32_t arrayref = 0, index = 0, value = 0;
    if (!preparar_array_store_1slot(ctx, "iastore", arrayref, index, value)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "iastore", arrayref, index, false, arr)) return;
    arr->dados[static_cast<size_t>(index)] = value;
}

template <typename Context>
inline void lastore(Context& ctx) {
    int32_t arrayref = 0, index = 0;
    uint64_t raw_64 = 0;
    if (!preparar_array_store_2slots(ctx, "lastore", arrayref, index, raw_64)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "lastore", arrayref, index, true, arr)) return;
    arr->dados64[static_cast<size_t>(index)] = raw_64;
}

template <typename Context>
inline void fastore(Context& ctx) {
    int32_t arrayref = 0, index = 0, value = 0;
    if (!preparar_array_store_1slot(ctx, "fastore", arrayref, index, value)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "fastore", arrayref, index, false, arr)) return;
    arr->dados[static_cast<size_t>(index)] = value;
}

template <typename Context>
inline void dastore(Context& ctx) {
    int32_t arrayref = 0, index = 0;
    uint64_t raw_64 = 0;
    if (!preparar_array_store_2slots(ctx, "dastore", arrayref, index, raw_64)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "dastore", arrayref, index, true, arr)) return;
    arr->dados64[static_cast<size_t>(index)] = raw_64;
}

template <typename Context>
inline void aastore(Context& ctx) {
    int32_t arrayref = 0, index = 0, ref_val = 0;
    if (!preparar_array_store_1slot(ctx, "aastore", arrayref, index, ref_val)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "aastore", arrayref, index, false, arr)) return;
    arr->dados[static_cast<size_t>(index)] = ref_val;
}

template <typename Context>
inline void bastore(Context& ctx) {
    int32_t arrayref = 0, index = 0, value = 0;
    if (!preparar_array_store_1slot(ctx, "bastore", arrayref, index, value)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "bastore", arrayref, index, false, arr)) return;
    arr->dados[static_cast<size_t>(index)] = static_cast<int32_t>(static_cast<int8_t>(value & 0xFF));
}

template <typename Context>
inline void castore(Context& ctx) {
    int32_t arrayref = 0, index = 0, value = 0;
    if (!preparar_array_store_1slot(ctx, "castore", arrayref, index, value)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "castore", arrayref, index, false, arr)) return;
    arr->dados[static_cast<size_t>(index)] = static_cast<int32_t>(static_cast<uint16_t>(value & 0xFFFF));
}

template <typename Context>
inline void sastore(Context& ctx) {
    int32_t arrayref = 0, index = 0, value = 0;
    if (!preparar_array_store_1slot(ctx, "sastore", arrayref, index, value)) return;
    ArrayInstancia* arr = nullptr;
    if (!obter_array_seguro(ctx, "sastore", arrayref, index, false, arr)) return;
    arr->dados[static_cast<size_t>(index)] = static_cast<int32_t>(static_cast<int16_t>(value & 0xFFFF));
}

// Byte 0x57..0x5F: stack manipulation
template <typename Context> inline void pop(Context& ctx) { ctx.pop(); }
template <typename Context> inline void pop2(Context& ctx) { ctx.pop(); ctx.pop(); }

template <typename Context>
inline void dup(Context& ctx) {
    auto v1 = ctx.top(); ctx.pop();
    ctx.push(v1);
    ctx.push(v1);
}

template <typename Context>
inline void dup_x1(Context& ctx) {
    auto v1 = ctx.top(); ctx.pop();
    auto v2 = ctx.top(); ctx.pop();
    ctx.push(v1);
    ctx.push(v2);
    ctx.push(v1);
}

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

template <typename Context>
inline void dup2(Context& ctx) {
    auto v1 = ctx.top(); ctx.pop();
    auto v2 = ctx.top(); ctx.pop();
    ctx.push(v2);
    ctx.push(v1);
    ctx.push(v2);
    ctx.push(v1);
}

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

template <typename Context>
inline void swap(Context& ctx) {
    auto v1 = ctx.top(); ctx.pop();
    auto v2 = ctx.top(); ctx.pop();
    ctx.push(v1);
    ctx.push(v2);
}

// Byte 0x60..0x84: aritmetica, shifts, bitwise e iinc
template <typename Context>
inline void iadd(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        ctx.push(val2 + val1);
    }
}

template <typename Context>
inline void ladd(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);
        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);
        int64_t result = val2 + val1;
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}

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

template <typename Context>
inline void dadd(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v1 = (static_cast<uint64_t>(v1_high) << 32) | v1_low;
        double val1; std::memcpy(&val1, &raw_v1, sizeof(double));
        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw_v2 = (static_cast<uint64_t>(v2_high) << 32) | v2_low;
        double val2; std::memcpy(&val2, &raw_v2, sizeof(double));
        double result = val2 + val1;
        uint64_t raw_res; std::memcpy(&raw_res, &result, sizeof(uint64_t));
        ctx.push(static_cast<int32_t>(raw_res >> 32));
        ctx.push(static_cast<int32_t>(raw_res & 0xFFFFFFFFULL));
    }
}

template <typename Context>
inline void isub(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        ctx.push(val2 - val1);
    }
}

template <typename Context>
inline void lsub(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);
        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);
        int64_t result = val2 - val1;
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}

template <typename Context>
inline void fsub(Context& ctx) {
    if (ctx.size() >= 2) {
        float val1, val2;
        uint32_t raw1 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t raw2 = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val1, &raw1, sizeof(float));
        std::memcpy(&val2, &raw2, sizeof(float));
        float res = val2 - val1;
        uint32_t raw_res; std::memcpy(&raw_res, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw_res));
    }
}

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

template <typename Context>
inline void imul(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        ctx.push(val2 * val1);
    }
}

template <typename Context>
inline void lmul(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v1_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);
        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);
        int64_t result = val2 * val1;
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}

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

template <typename Context>
inline void idiv(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        if (val1 == 0) {
            lancar(ctx, "java/lang/ArithmeticException", "/ by zero");
            return;
        }
        // MIN_VALUE / -1 estoura em C++; no Java o resultado e MIN_VALUE
        ctx.push(val1 == -1 ? static_cast<int32_t>(0u - static_cast<uint32_t>(val2)) : val2 / val1);
    }
}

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
            lancar(ctx, "java/lang/ArithmeticException", "/ by zero");
            return;
        }
        int64_t result = val1 == -1 ? static_cast<int64_t>(0u - static_cast<uint64_t>(val2)) : val2 / val1;
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}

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

template <typename Context>
inline void irem(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t val1 = ctx.top(); ctx.pop();
        int32_t val2 = ctx.top(); ctx.pop();
        if (val1 == 0) {
            lancar(ctx, "java/lang/ArithmeticException", "/ by zero");
            return;
        }
        ctx.push(val1 == -1 ? 0 : val2 % val1);
    }
}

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
            lancar(ctx, "java/lang/ArithmeticException", "/ by zero");
            return;
        }
        int64_t result = val1 == -1 ? 0 : val2 % val1;
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}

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

template <typename Context> inline void ineg(Context& ctx) { if (ctx.size() >= 1) { int32_t val = ctx.top(); ctx.pop(); ctx.push(-val); } }

template <typename Context>
inline void lneg(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val = static_cast<int64_t>((static_cast<uint64_t>(high) << 32) | low);
        int64_t result = -val;
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}

template <typename Context>
inline void fneg(Context& ctx) {
    if (ctx.size() >= 1) {
        float val; uint32_t raw = static_cast<uint32_t>(ctx.top()); ctx.pop();
        std::memcpy(&val, &raw, sizeof(float));
        float res = -val; uint32_t raw_res; std::memcpy(&raw_res, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw_res));
    }
}

template <typename Context>
inline void dneg(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t raw = (static_cast<uint64_t>(high) << 32) | low;
        double val; std::memcpy(&val, &raw, sizeof(double));
        double res = -val; uint64_t raw_res; std::memcpy(&raw_res, &res, sizeof(uint64_t));
        ctx.push(static_cast<int32_t>(raw_res >> 32));
        ctx.push(static_cast<int32_t>(raw_res & 0xFFFFFFFFULL));
    }
}

template <typename Context> inline void ishl(Context& ctx) { if (ctx.size() >= 2) { int32_t v1 = ctx.top(); ctx.pop(); int32_t v2 = ctx.top(); ctx.pop(); ctx.push(v2 << (v1 & 0x1F)); } }

template <typename Context>
inline void lshl(Context& ctx) {
    if (ctx.size() >= 3) {
        int32_t v1 = ctx.top(); ctx.pop();
        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);
        int64_t result = val2 << (v1 & 0x3F);
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}

template <typename Context> inline void ishr(Context& ctx) { if (ctx.size() >= 2) { int32_t v1 = ctx.top(); ctx.pop(); int32_t v2 = ctx.top(); ctx.pop(); ctx.push(v2 >> (v1 & 0x1F)); } }

template <typename Context>
inline void lshr(Context& ctx) {
    if (ctx.size() >= 3) {
        int32_t v1 = ctx.top(); ctx.pop();
        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);
        int64_t result = val2 >> (v1 & 0x3F);
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(result) & 0xFFFFFFFFULL));
    }
}

template <typename Context> inline void iushr(Context& ctx) { if (ctx.size() >= 2) { int32_t v1 = ctx.top(); ctx.pop(); uint32_t v2 = static_cast<uint32_t>(ctx.top()); ctx.pop(); ctx.push(static_cast<int32_t>(v2 >> (v1 & 0x1F))); } }

template <typename Context>
inline void lushr(Context& ctx) {
    if (ctx.size() >= 3) {
        int32_t v1 = ctx.top(); ctx.pop();
        uint32_t v2_low = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint32_t v2_high = static_cast<uint32_t>(ctx.top()); ctx.pop();
        uint64_t val2 = (static_cast<uint64_t>(v2_high) << 32) | v2_low;
        uint64_t result = val2 >> (v1 & 0x3F);
        ctx.push(static_cast<int32_t>(result >> 32));
        ctx.push(static_cast<int32_t>(result & 0xFFFFFFFFULL));
    }
}

template <typename Context> inline void iand(Context& ctx) { if (ctx.size() >= 2) { int32_t v1 = ctx.top(); ctx.pop(); int32_t v2 = ctx.top(); ctx.pop(); ctx.push(v2 & v1); } }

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

template <typename Context> inline void ior(Context& ctx) { if (ctx.size() >= 2) { int32_t v1 = ctx.top(); ctx.pop(); int32_t v2 = ctx.top(); ctx.pop(); ctx.push(v2 | v1); } }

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

template <typename Context> inline void ixor(Context& ctx) { if (ctx.size() >= 2) { int32_t v1 = ctx.top(); ctx.pop(); int32_t v2 = ctx.top(); ctx.pop(); ctx.push(v2 ^ v1); } }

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

template <typename Context>
inline void iinc(Context& ctx) {
    uint8_t index = ctx.code[ctx.pc++];
    int8_t b1 = static_cast<int8_t>(ctx.code[ctx.pc++]);
    ctx.set_local(index, ctx.get_local(index) + static_cast<int32_t>(b1));
}

// Byte 0x85..0x93: conversoes de tipo
template <typename Context>
inline void i2l(Context& ctx) {
    if (ctx.size() >= 1) {
        int64_t res = static_cast<int64_t>(ctx.pop());
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(res) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(res) & 0xFFFFFFFFULL));
    }
}

template <typename Context>
inline void i2f(Context& ctx) {
    if (ctx.size() >= 1) {
        float res = static_cast<float>(ctx.pop());
        uint32_t raw; std::memcpy(&raw, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw));
    }
}

template <typename Context>
inline void i2d(Context& ctx) {
    if (ctx.size() >= 1) {
        double res = static_cast<double>(ctx.pop());
        uint64_t raw; std::memcpy(&raw, &res, sizeof(uint64_t));
        ctx.push(static_cast<int32_t>(raw >> 32));
        ctx.push(static_cast<int32_t>(raw & 0xFFFFFFFFULL));
    }
}

template <typename Context>
inline void l2i(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.pop());
        uint32_t high = static_cast<uint32_t>(ctx.pop());
        int64_t val = static_cast<int64_t>((static_cast<uint64_t>(high) << 32) | low);
        ctx.push(static_cast<int32_t>(val));
    }
}

template <typename Context>
inline void l2f(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.pop());
        uint32_t high = static_cast<uint32_t>(ctx.pop());
        int64_t val = static_cast<int64_t>((static_cast<uint64_t>(high) << 32) | low);
        float res = static_cast<float>(val);
        uint32_t raw; std::memcpy(&raw, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw));
    }
}

template <typename Context>
inline void l2d(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.pop());
        uint32_t high = static_cast<uint32_t>(ctx.pop());
        int64_t val = static_cast<int64_t>((static_cast<uint64_t>(high) << 32) | low);
        double res = static_cast<double>(val);
        uint64_t raw; std::memcpy(&raw, &res, sizeof(uint64_t));
        ctx.push(static_cast<int32_t>(raw >> 32));
        ctx.push(static_cast<int32_t>(raw & 0xFFFFFFFFULL));
    }
}

// Conversoes saturantes do Java: NaN -> 0 e valores fora da faixa viram MIN/MAX
inline int32_t para_int_java(double v) {
    if (v != v) return 0;
    if (v >= 2147483647.0) return INT32_MAX;
    if (v <= -2147483648.0) return INT32_MIN;
    return static_cast<int32_t>(v);
}
inline int64_t para_long_java(double v) {
    if (v != v) return 0;
    if (v >= 9223372036854775807.0) return INT64_MAX;
    if (v <= -9223372036854775808.0) return INT64_MIN;
    return static_cast<int64_t>(v);
}

template <typename Context>
inline void f2i(Context& ctx) {
    if (ctx.size() >= 1) {
        float val; uint32_t raw = static_cast<uint32_t>(ctx.pop());
        std::memcpy(&val, &raw, sizeof(float));
        ctx.push(para_int_java(val));
    }
}

template <typename Context>
inline void f2l(Context& ctx) {
    if (ctx.size() >= 1) {
        float val; uint32_t raw = static_cast<uint32_t>(ctx.pop());
        std::memcpy(&val, &raw, sizeof(float));
        int64_t res = para_long_java(val);
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(res) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(res) & 0xFFFFFFFFULL));
    }
}

template <typename Context>
inline void f2d(Context& ctx) {
    if (ctx.size() >= 1) {
        float val; uint32_t raw = static_cast<uint32_t>(ctx.pop());
        std::memcpy(&val, &raw, sizeof(float));
        double res = static_cast<double>(val);
        uint64_t raw_res; std::memcpy(&raw_res, &res, sizeof(uint64_t));
        ctx.push(static_cast<int32_t>(raw_res >> 32));
        ctx.push(static_cast<int32_t>(raw_res & 0xFFFFFFFFULL));
    }
}

template <typename Context>
inline void d2i(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.pop());
        uint32_t high = static_cast<uint32_t>(ctx.pop());
        uint64_t raw = (static_cast<uint64_t>(high) << 32) | low;
        double val; std::memcpy(&val, &raw, sizeof(double));
        ctx.push(para_int_java(val));
    }
}

template <typename Context>
inline void d2l(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.pop());
        uint32_t high = static_cast<uint32_t>(ctx.pop());
        uint64_t raw = (static_cast<uint64_t>(high) << 32) | low;
        double val; std::memcpy(&val, &raw, sizeof(double));
        int64_t res = para_long_java(val);
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(res) >> 32));
        ctx.push(static_cast<int32_t>(static_cast<uint64_t>(res) & 0xFFFFFFFFULL));
    }
}

template <typename Context>
inline void d2f(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t low = static_cast<uint32_t>(ctx.pop());
        uint32_t high = static_cast<uint32_t>(ctx.pop());
        uint64_t raw = (static_cast<uint64_t>(high) << 32) | low;
        double val; std::memcpy(&val, &raw, sizeof(double));
        float res = static_cast<float>(val);
        uint32_t raw_res; std::memcpy(&raw_res, &res, sizeof(uint32_t));
        ctx.push(static_cast<int32_t>(raw_res));
    }
}

template <typename Context> inline void i2b(Context& ctx) { if (ctx.size() >= 1) ctx.push(static_cast<int32_t>(static_cast<int8_t>(ctx.pop()))); }
template <typename Context> inline void i2c(Context& ctx) { if (ctx.size() >= 1) ctx.push(static_cast<int32_t>(static_cast<uint16_t>(ctx.pop()))); }
template <typename Context> inline void i2s(Context& ctx) { if (ctx.size() >= 1) ctx.push(static_cast<int32_t>(static_cast<int16_t>(ctx.pop()))); }

// Byte 0x94..0x98: comparacoes numericas
template <typename Context>
inline void lcmp(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.pop());
        uint32_t v1_high = static_cast<uint32_t>(ctx.pop());
        int64_t val1 = static_cast<int64_t>((static_cast<uint64_t>(v1_high) << 32) | v1_low);
        uint32_t v2_low = static_cast<uint32_t>(ctx.pop());
        uint32_t v2_high = static_cast<uint32_t>(ctx.pop());
        int64_t val2 = static_cast<int64_t>((static_cast<uint64_t>(v2_high) << 32) | v2_low);
        if (val2 > val1) ctx.push(1);
        else if (val2 == val1) ctx.push(0);
        else ctx.push(-1);
    }
}

template <typename Context>
inline void fcmpl(Context& ctx) {
    if (ctx.size() >= 2) {
        float val1, val2;
        uint32_t raw1 = static_cast<uint32_t>(ctx.pop());
        uint32_t raw2 = static_cast<uint32_t>(ctx.pop());
        std::memcpy(&val1, &raw1, sizeof(float));
        std::memcpy(&val2, &raw2, sizeof(float));
        if (std::isnan(val1) || std::isnan(val2) || val2 < val1) ctx.push(-1);
        else if (val2 > val1) ctx.push(1);
        else ctx.push(0);
    }
}

template <typename Context>
inline void fcmpg(Context& ctx) {
    if (ctx.size() >= 2) {
        float val1, val2;
        uint32_t raw1 = static_cast<uint32_t>(ctx.pop());
        uint32_t raw2 = static_cast<uint32_t>(ctx.pop());
        std::memcpy(&val1, &raw1, sizeof(float));
        std::memcpy(&val2, &raw2, sizeof(float));
        if (std::isnan(val1) || std::isnan(val2) || val2 > val1) ctx.push(1);
        else if (val2 == val1) ctx.push(0);
        else ctx.push(-1);
    }
}

template <typename Context>
inline void dcmpl(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.pop());
        uint32_t v1_high = static_cast<uint32_t>(ctx.pop());
        uint64_t raw_v1 = (static_cast<uint64_t>(v1_high) << 32) | v1_low;
        double val1; std::memcpy(&val1, &raw_v1, sizeof(double));
        uint32_t v2_low = static_cast<uint32_t>(ctx.pop());
        uint32_t v2_high = static_cast<uint32_t>(ctx.pop());
        uint64_t raw_v2 = (static_cast<uint64_t>(v2_high) << 32) | v2_low;
        double val2; std::memcpy(&val2, &raw_v2, sizeof(double));
        if (std::isnan(val1) || std::isnan(val2) || val2 < val1) ctx.push(-1);
        else if (val2 > val1) ctx.push(1);
        else ctx.push(0);
    }
}

template <typename Context>
inline void dcmpg(Context& ctx) {
    if (ctx.size() >= 4) {
        uint32_t v1_low = static_cast<uint32_t>(ctx.pop());
        uint32_t v1_high = static_cast<uint32_t>(ctx.pop());
        uint64_t raw_v1 = (static_cast<uint64_t>(v1_high) << 32) | v1_low;
        double val1; std::memcpy(&val1, &raw_v1, sizeof(double));
        uint32_t v2_low = static_cast<uint32_t>(ctx.pop());
        uint32_t v2_high = static_cast<uint32_t>(ctx.pop());
        uint64_t raw_v2 = (static_cast<uint64_t>(v2_high) << 32) | v2_low;
        double val2; std::memcpy(&val2, &raw_v2, sizeof(double));
        if (std::isnan(val1) || std::isnan(val2) || val2 > val1) ctx.push(1);
        else if (val2 == val1) ctx.push(0);
        else ctx.push(-1);
    }
}

// Byte 0x99..0xA7: desvios condicionais e goto
template <typename Context>
inline void ifeq(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (val == 0) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void ifne(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (val != 0) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void iflt(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (val < 0) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void ifge(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (val >= 0) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void ifgt(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (val > 0) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void ifle(Context& ctx) {
    if (ctx.size() >= 1) {
        int32_t val = ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (val <= 0) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void if_icmpeq(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t v1 = ctx.pop(); int32_t v2 = ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (v2 == v1) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void if_icmpne(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t v1 = ctx.pop(); int32_t v2 = ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (v2 != v1) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void if_icmplt(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t v1 = ctx.pop(); int32_t v2 = ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (v2 < v1) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void if_icmpge(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t v1 = ctx.pop(); int32_t v2 = ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (v2 >= v1) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void if_icmpgt(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t v1 = ctx.pop(); int32_t v2 = ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (v2 > v1) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void if_icmple(Context& ctx) {
    if (ctx.size() >= 2) {
        int32_t v1 = ctx.pop(); int32_t v2 = ctx.pop();
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (v2 <= v1) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void if_acmpeq(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t v1 = static_cast<uint32_t>(ctx.pop()); uint32_t v2 = static_cast<uint32_t>(ctx.pop());
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (v2 == v1) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void if_acmpne(Context& ctx) {
    if (ctx.size() >= 2) {
        uint32_t v1 = static_cast<uint32_t>(ctx.pop()); uint32_t v2 = static_cast<uint32_t>(ctx.pop());
        int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
        int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
        int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
        if (v2 != v1) ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
    }
}

template <typename Context>
inline void goto_JVM(Context& ctx) {
    int32_t branch_pc = static_cast<int32_t>(ctx.pc) - 1;
    int16_t high = static_cast<int16_t>(ctx.code[ctx.pc++]);
    int16_t low  = static_cast<int16_t>(ctx.code[ctx.pc++]);
    ctx.pc = static_cast<uint32_t>(branch_pc + static_cast<int16_t>((high << 8) | low));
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

// Byte 0xA8..0xAB: jsr, ret, tableswitch, lookupswitch
template <typename Context>
inline void jsr(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;
    if (static_cast<size_t>(base_pc) + 2 >= ctx.code.size()) {
        std::cerr << "Erro: jsr sem operandos suficientes no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }
    int16_t branch = ler_i16_be(ctx.code, static_cast<size_t>(base_pc) + 1);
    ctx.push(static_cast<int32_t>(base_pc + 3));
    if (ctx.erro_execucao) return;
    uint32_t novo_pc = 0;
    if (!aplicar_salto_relativo(base_pc, static_cast<int32_t>(branch), ctx.code.size(), novo_pc)) {
        std::cerr << "Erro: salto invalido em jsr no PC=" << base_pc << "\n";
        ctx.erro_execucao = true;
        return;
    }
    ctx.pc = novo_pc;
}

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
        std::cerr << "Erro: indice de variavel local invalido em ret: " << static_cast<int>(local_idx) << "\n";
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

// Byte 0xAC..0xB1: returns
template <typename Context>
inline void registrar_retorno_1slot(Context& ctx, const char* mnemonico, int32_t val) {
    (void)mnemonico;
    ctx.retorno_low = val;
    ctx.retorno_high = 0;
    ctx.possui_retorno = true;
}

template <typename Context>
inline void registrar_retorno_2slots(Context& ctx, const char* mnemonico, int32_t high_word, int32_t low_word) {
    (void)mnemonico;
    ctx.retorno_high = high_word;
    ctx.retorno_low = low_word;
    ctx.possui_retorno = true;
}

template <typename Context>
inline void ireturn(Context& ctx) {
    if (ctx.size() < 1) { std::cerr << "Erro: pilha vazia em ireturn\n"; ctx.erro_execucao = true; return; }
    int32_t val = ctx.pop();
    if (ctx.erro_execucao) return;
    registrar_retorno_1slot(ctx, "ireturn", val);
    ctx.pc = static_cast<uint32_t>(ctx.code.size());
}

template <typename Context>
inline void lreturn(Context& ctx) {
    if (ctx.size() < 2) { std::cerr << "Erro: pilha insuficiente para lreturn\n"; ctx.erro_execucao = true; return; }
    int32_t low_word = ctx.pop(); int32_t high_word = ctx.pop();
    if (ctx.erro_execucao) return;
    registrar_retorno_2slots(ctx, "lreturn", high_word, low_word);
    ctx.pc = static_cast<uint32_t>(ctx.code.size());
}

template <typename Context>
inline void freturn(Context& ctx) {
    if (ctx.size() < 1) { std::cerr << "Erro: pilha vazia em freturn\n"; ctx.erro_execucao = true; return; }
    int32_t raw_float = ctx.pop();
    if (ctx.erro_execucao) return;
    registrar_retorno_1slot(ctx, "freturn", raw_float);
    ctx.pc = static_cast<uint32_t>(ctx.code.size());
}

template <typename Context>
inline void dreturn(Context& ctx) {
    if (ctx.size() < 2) { std::cerr << "Erro: pilha insuficiente para dreturn\n"; ctx.erro_execucao = true; return; }
    int32_t low_word = ctx.pop(); int32_t high_word = ctx.pop();
    if (ctx.erro_execucao) return;
    registrar_retorno_2slots(ctx, "dreturn", high_word, low_word);
    ctx.pc = static_cast<uint32_t>(ctx.code.size());
}

template <typename Context>
inline void areturn(Context& ctx) {
    if (ctx.size() < 1) { std::cerr << "Erro: pilha vazia em areturn\n"; ctx.erro_execucao = true; return; }
    int32_t obj_ref = ctx.pop();
    if (ctx.erro_execucao) return;
    registrar_retorno_1slot(ctx, "areturn", obj_ref);
    ctx.pc = static_cast<uint32_t>(ctx.code.size());
}

template <typename Context>
inline void return_void(Context& ctx) {
    ctx.pc = static_cast<uint32_t>(ctx.code.size());
}

/*==================================================*/
/*   AUXILIARES DE HIERARQUIA, <clinit> E FRAMES    */
/*==================================================*/

template <typename Context>
inline bool extrair_ref_cp(Context& ctx,
                           const char* mnemonico,
                           uint16_t& cp_index,
                           std::string& classe_nome,
                           std::string& nome_membro,
                           std::string& descritor) {
    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size() || !ctx.classe) {
        std::cerr << "Erro: contexto invalido ou operandos faltando em " << mnemonico
                  << " no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return false;
    }

    uint16_t high = static_cast<uint16_t>(ctx.code[ctx.pc++]);
    uint16_t low  = static_cast<uint16_t>(ctx.code[ctx.pc++]);
    cp_index = static_cast<uint16_t>((high << 8) | low);

    const auto& cp = ctx.classe->constant_pool;
    if (cp_index == 0 || cp_index >= cp.size()) {
        std::cerr << "Erro: indice #" << cp_index << " fora do Constant Pool em "
                  << mnemonico << "\n";
        ctx.erro_execucao = true;
        return false;
    }

    const auto& entry = cp[cp_index];

    if (entry.tag == 18) {
        classe_nome = "<bootstrap#" + std::to_string(entry.index1) + ">";
        if (entry.index2 < cp.size() && cp[entry.index2].tag == 12) {
            nome_membro = resolver_cp_string(cp, cp[entry.index2].index1);
            descritor   = resolver_cp_string(cp, cp[entry.index2].index2);
        } else {
            nome_membro = resolver_cp_string(cp, entry.index2);
            descritor.clear();
        }
        return true;
    }

    classe_nome = resolver_cp_string(cp, entry.index1);
    if (entry.index2 < cp.size() && cp[entry.index2].tag == 12) {
        nome_membro = resolver_cp_string(cp, cp[entry.index2].index1);
        descritor   = resolver_cp_string(cp, cp[entry.index2].index2);
    } else {
        std::string combinado = resolver_cp_string(cp, entry.index2);
        auto pos = combinado.find(':');
        if (pos != std::string::npos) {
            nome_membro = combinado.substr(0, pos);
            descritor   = combinado.substr(pos + 1);
        } else {
            nome_membro = combinado;
            descritor.clear();
        }
    }

    return true;
}

inline bool descritor_e_64bits(const std::string& descritor) {
    auto pos = descritor.find(')');
    std::string ret = (pos != std::string::npos && pos + 1 < descritor.size())
                          ? descritor.substr(pos + 1)
                          : descritor;
    return (!ret.empty() && (ret[0] == 'J' || ret[0] == 'D'));
}

inline bool descritor_e_void(const std::string& descritor) {
    auto pos = descritor.find(')');
    std::string ret = (pos != std::string::npos && pos + 1 < descritor.size())
                          ? descritor.substr(pos + 1)
                          : descritor;
    return (!ret.empty() && ret[0] == 'V');
}

inline int contar_slots_argumentos(const std::string& descritor) {
    int slots = 0;
    size_t i = 0;
    if (!descritor.empty() && descritor[0] == '(') {
        i = 1;
    }
    while (i < descritor.size() && descritor[i] != ')') {
        char c = descritor[i];
        if (c == 'J' || c == 'D') {
            slots += 2;
            ++i;
        } else if (c == 'L') {
            slots += 1;
            auto ponto_virgula = descritor.find(';', i + 1);
            if (ponto_virgula == std::string::npos) break;
            i = ponto_virgula + 1;
        } else if (c == '[') {
            slots += 1;
            ++i;
            while (i < descritor.size() && descritor[i] == '[') ++i;
            if (i < descritor.size() && descritor[i] == 'L') {
                auto ponto_virgula = descritor.find(';', i + 1);
                if (ponto_virgula == std::string::npos) break;
                i = ponto_virgula + 1;
            } else if (i < descritor.size()) {
                ++i;
            }
        } else {
            slots += 1;
            ++i;
        }
    }
    return slots;
}

inline const MethodInfo* resolver_metodo_hierarquia(const ClassFile* classe_inicial,
                                                    const std::string& nome,
                                                    const std::string& descritor,
                                                    const ClassFile*& out_classe_dona) {
    return procurar_metodo(classe_inicial, nome, descritor, out_classe_dona);
}

// Valores iniciais dos campos "static final" com atributo ConstantValue
inline void inicializar_constantes_estaticas(ClassFile* classe) {
    const auto& cp = classe->constant_pool;
    for (size_t k = 0; k < classe->fields.size(); ++k) {
        const FieldInfo& f = classe->fields[k];
        if (!(f.access_flags & 0x0008)) continue;
        for (size_t j = 0; j < f.attributes.size(); ++j) {
            const AttributeInfo& at = f.attributes[j];
            if (at.name != "ConstantValue" || at.info.size() < 2) continue;
            uint16_t i = static_cast<uint16_t>((at.info[0] << 8) | at.info[1]);
            if (i == 0 || i >= cp.size()) continue;
            const ConstantPoolEntry& e = cp[i];
            const std::string chave = f.name + ":" + f.descriptor;
            if (e.tag == 3 || e.tag == 4) {
                classe->campos_estaticos[chave] = static_cast<int32_t>(e.bytes_val);
            } else if (e.tag == 5 || e.tag == 6) {
                classe->campos_estaticos[chave] = static_cast<int32_t>(e.long_bytes_val >> 32);
                classe->campos_estaticos[chave + "_low"] = static_cast<int32_t>(e.long_bytes_val & 0xFFFFFFFFu);
            } else if (e.tag == 8) {
                classe->campos_estaticos[chave] = internar_string(mutf8_para_utf16(resolver_cp_string(cp, e.index1)));
            }
        }
    }
}

template <typename Context>
inline void garantir_classe_inicializada(Context& ctx_chamador, ClassFile* classe) {
    if (!classe || classe->inicializada) {
        return;
    }

    // Marca antes de executar para evitar recursao infinita em referencias circulares
    classe->inicializada = true;
    inicializar_constantes_estaticas(classe);

    // 1. Inicializa a superclasse antes da subclasse
    if (classe->super_class_name != "none" && !classe_da_api(classe->super_class_name)) {
        ClassFile* super_cls = buscar_classe(classe->super_class_name);
        if (super_cls) {
            garantir_classe_inicializada(ctx_chamador, super_cls);
            if (ctx_chamador.parar()) return;
        }
    }

    // 2. Localiza <clinit>()V na classe atual
    const MethodInfo* clinit = nullptr;
    for (size_t i = 0; i < classe->methods.size(); ++i) {
        if (classe->methods[i].name == "<clinit>" && classe->methods[i].descriptor == "()V") {
            clinit = &classe->methods[i];
            break;
        }
    }

    if (!clinit || !clinit->code_attr.has_code) {
        return;
    }

    Context frame_clinit(
        clinit->code_attr.max_stack,
        clinit->code_attr.max_locals,
        0,
        clinit->code_attr.code,
        classe
    );
    frame_clinit.dispatcher_frame = ctx_chamador.dispatcher_frame;
    frame_clinit.tabela_excecoes = &clinit->code_attr.exception_table;
    frame_clinit.profundidade = ctx_chamador.profundidade + 1;
    frame_clinit.nome_metodo = "<clinit>";

    if (ctx_chamador.dispatcher_frame) {
        ctx_chamador.dispatcher_frame(frame_clinit);
    }

    if (frame_clinit.erro_execucao) {
        ctx_chamador.erro_execucao = true;
    } else if (frame_clinit.excecao) {
        // Uma excecao no inicializador estatico vira ExceptionInInitializerError (exceto se ja for um Error)
        int32_t causa = frame_clinit.excecao;
        if (e_subtipo(nome_classe_de(causa), "java/lang/Error")) {
            ctx_chamador.excecao = causa;
        } else {
            lancar(ctx_chamador, "java/lang/ExceptionInInitializerError");
            obter_heap_objetos()[ctx_chamador.excecao].causa = causa;
        }
    }
}

// Executa um metodo ja resolvido em um novo frame. Devolve false se houve erro da
// JVM ou excecao Java (que fica em ctx.excecao e segue para o chamador).
template <typename Context>
inline bool chamar_metodo(Context& ctx, const ClassFile* dona, const MethodInfo* metodo, int32_t obj_ref,
                          const std::vector<int32_t>& args_invertidos, bool tem_this,
                          int32_t& high, int32_t& low) {
    high = 0;
    low = 0;
    if (ctx.profundidade + 1 > LIMITE_PROFUNDIDADE) {
        lancar(ctx, "java/lang/StackOverflowError");
        return false;
    }

    Context novo_frame(
        metodo->code_attr.max_stack,
        metodo->code_attr.max_locals,
        0,
        metodo->code_attr.code,
        dona
    );
    novo_frame.dispatcher_frame = ctx.dispatcher_frame;
    novo_frame.tabela_excecoes = &metodo->code_attr.exception_table;
    novo_frame.profundidade = ctx.profundidade + 1;
    novo_frame.nome_metodo = metodo->name;

    size_t local_idx = 0;
    if (tem_this) {
        novo_frame.set_local(local_idx++, obj_ref);
    }
    for (int i = static_cast<int>(args_invertidos.size()) - 1; i >= 0; --i) {
        novo_frame.set_local(local_idx++, args_invertidos[static_cast<size_t>(i)]);
    }
    if (novo_frame.erro_execucao) {
        ctx.erro_execucao = true;
        return false;
    }

    if (ctx.dispatcher_frame) {
        ctx.dispatcher_frame(novo_frame);
    }

    if (novo_frame.erro_execucao) {
        ctx.erro_execucao = true;
        return false;
    }
    if (novo_frame.excecao) {
        ctx.excecao = novo_frame.excecao; // continua subindo ate achar um catch
        return false;
    }
    high = novo_frame.retorno_high;
    low = novo_frame.retorno_low;
    return true;
}

template <typename Context>
inline void empilhar_resultado(Context& ctx, const std::string& descritor, int32_t high, int32_t low) {
    if (descritor_e_void(descritor)) return;
    if (descritor_e_64bits(descritor)) ctx.push(high);
    ctx.push(low);
}

// Procura, na tabela de excecoes do metodo, um catch para a excecao em andamento.
// Se achar, desvia para ele (com a excecao na pilha) e devolve true.
template <typename Context>
inline bool tratar_excecao(Context& ctx) {
    int32_t exc = ctx.excecao;
    std::string tipo = nome_classe_de(exc);
    if (ctx.tabela_excecoes && ctx.classe) {
        for (size_t i = 0; i < ctx.tabela_excecoes->size(); ++i) {
            const ExceptionTableEntry& e = (*ctx.tabela_excecoes)[i];
            if (ctx.pc_instrucao < e.start_pc || ctx.pc_instrucao >= e.end_pc) continue;
            if (e.catch_type != 0) {
                std::string alvo = resolver_cp_string(ctx.classe->constant_pool, e.catch_type);
                if (!e_subtipo(tipo, alvo)) continue;
            }
            ctx.topo_pilha = -1;
            ctx.excecao = 0;
            ctx.push(exc);
            ctx.pc = e.handler_pc;
            return !ctx.erro_execucao;
        }
    }
    return false;
}

template <typename Context>
inline void falha_nao_suportado(Context& ctx, const char* o_que, const std::string& classe_nome,
                                const std::string& nome, const std::string& descritor) {
    std::cerr << "Erro: " << o_que << " nao suportado: " << nome_java(classe_nome) << "." << nome << descritor << "\n";
    ctx.erro_execucao = true;
}

// Byte 0xB2: getstatic
template <typename Context>
inline void getstatic_JVM(Context& ctx) {
    uint16_t idx = 0;
    std::string classe_nome, nome_campo, descritor;
    if (!extrair_ref_cp(ctx, "getstatic", idx, classe_nome, nome_campo, descritor)) return;

    if (classe_nome == "java/lang/System" && (nome_campo == "out" || nome_campo == "err")) {
        ctx.push(nome_campo == "out" ? INT32_C(-1) : INT32_C(-2));
        return;
    }
    if (classe_da_api(classe_nome)) {
        falha_nao_suportado(ctx, "campo estatico da API", classe_nome, nome_campo, "");
        return;
    }

    ClassFile* classe_alvo = buscar_classe(classe_nome);
    if (!classe_alvo) {
        ctx.erro_execucao = true;
        return;
    }
    ClassFile* dona = achar_declarante_campo(classe_alvo, nome_campo, descritor);
    if (!dona) {
        std::cerr << "Erro: NoSuchFieldError: " << nome_java(classe_nome) << "." << nome_campo << "\n";
        ctx.erro_execucao = true;
        return;
    }

    garantir_classe_inicializada(ctx, dona);
    if (ctx.parar()) return;

    std::string chave = nome_campo + ":" + descritor;
    auto alto = dona->campos_estaticos.find(chave);
    ctx.push(alto != dona->campos_estaticos.end() ? alto->second : 0);
    if (descritor_e_64bits(descritor)) {
        auto baixo = dona->campos_estaticos.find(chave + "_low");
        ctx.push(baixo != dona->campos_estaticos.end() ? baixo->second : 0);
    }
}

// Byte 0xB3: putstatic
template <typename Context>
inline void putstatic_JVM(Context& ctx) {
    uint16_t idx = 0;
    std::string classe_nome, nome_campo, descritor;
    if (!extrair_ref_cp(ctx, "putstatic", idx, classe_nome, nome_campo, descritor)) return;

    bool is_64 = descritor_e_64bits(descritor);
    size_t slots = is_64 ? 2u : 1u;
    if (ctx.size() < slots) {
        std::cerr << "Erro: pilha insuficiente em putstatic no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t low_word = ctx.pop();
    int32_t high_word = is_64 ? ctx.pop() : 0;
    if (ctx.erro_execucao) return;

    if (classe_da_api(classe_nome)) {
        falha_nao_suportado(ctx, "campo estatico da API", classe_nome, nome_campo, "");
        return;
    }
    ClassFile* classe_alvo = buscar_classe(classe_nome);
    if (!classe_alvo) {
        ctx.erro_execucao = true;
        return;
    }
    ClassFile* dona = achar_declarante_campo(classe_alvo, nome_campo, descritor);
    if (!dona) {
        std::cerr << "Erro: NoSuchFieldError: " << nome_java(classe_nome) << "." << nome_campo << "\n";
        ctx.erro_execucao = true;
        return;
    }

    garantir_classe_inicializada(ctx, dona);
    if (ctx.parar()) return;

    std::string chave = nome_campo + ":" + descritor;
    if (is_64) {
        dona->campos_estaticos[chave] = high_word;
        dona->campos_estaticos[chave + "_low"] = low_word;
    } else {
        dona->campos_estaticos[chave] = low_word;
    }
}

// Localiza a classe declarante de um campo de instancia a partir da referencia do Constant Pool
template <typename Context>
inline const ClassFile* declarante_do_campo(Context& ctx, const std::string& classe_nome,
                                            const std::string& nome_campo, const std::string& descritor) {
    ClassFile* classe_ref = classe_da_api(classe_nome) ? nullptr : buscar_classe(classe_nome);
    ClassFile* dona = achar_declarante_campo(classe_ref, nome_campo, descritor);
    if (!dona) {
        std::cerr << "Erro: NoSuchFieldError: " << nome_java(classe_nome) << "." << nome_campo << "\n";
        ctx.erro_execucao = true;
    }
    return dona;
}

// Byte 0xB4: getfield
template <typename Context>
inline void getfield_JVM(Context& ctx) {
    uint16_t idx = 0;
    std::string classe_nome, nome_campo, descritor;
    if (!extrair_ref_cp(ctx, "getfield", idx, classe_nome, nome_campo, descritor)) return;

    if (ctx.size() < 1) {
        std::cerr << "Erro: pilha vazia em getfield no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t obj_ref = ctx.pop();
    if (obj_ref == 0) {
        lancar(ctx, "java/lang/NullPointerException");
        return;
    }
    auto& heap = obter_heap_objetos();
    auto it = heap.find(obj_ref);
    if (it == heap.end()) {
        std::cerr << "Erro: getfield em referencia que nao e objeto (" << obj_ref << ")\n";
        ctx.erro_execucao = true;
        return;
    }
    const ClassFile* dona = declarante_do_campo(ctx, classe_nome, nome_campo, descritor);
    if (!dona) return;

    std::string chave = chave_campo_instancia(dona, nome_campo, descritor);
    auto alto = it->second.campos.find(chave);
    ctx.push(alto != it->second.campos.end() ? alto->second : 0);
    if (descritor_e_64bits(descritor)) {
        auto baixo = it->second.campos.find(chave + "_low");
        ctx.push(baixo != it->second.campos.end() ? baixo->second : 0);
    }
}

// Byte 0xB5: putfield
template <typename Context>
inline void putfield_JVM(Context& ctx) {
    uint16_t idx = 0;
    std::string classe_nome, nome_campo, descritor;
    if (!extrair_ref_cp(ctx, "putfield", idx, classe_nome, nome_campo, descritor)) return;

    bool is_64 = descritor_e_64bits(descritor);
    size_t val_slots = is_64 ? 2u : 1u;
    if (ctx.size() < val_slots + 1u) {
        std::cerr << "Erro: pilha insuficiente em putfield no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return;
    }

    int32_t low_word = ctx.pop();
    int32_t high_word = is_64 ? ctx.pop() : 0;
    int32_t obj_ref = ctx.pop();
    if (obj_ref == 0) {
        lancar(ctx, "java/lang/NullPointerException");
        return;
    }

    auto& heap = obter_heap_objetos();
    auto it = heap.find(obj_ref);
    if (it == heap.end()) {
        std::cerr << "Erro: putfield em referencia que nao e objeto (" << obj_ref << ")\n";
        ctx.erro_execucao = true;
        return;
    }
    const ClassFile* dona = declarante_do_campo(ctx, classe_nome, nome_campo, descritor);
    if (!dona) return;

    std::string chave = chave_campo_instancia(dona, nome_campo, descritor);
    if (is_64) {
        it->second.campos[chave] = high_word;
        it->second.campos[chave + "_low"] = low_word;
    } else {
        it->second.campos[chave] = low_word;
    }
}

// Retira os argumentos da pilha, na ordem em que foram empilhados (a[0] = primeiro slot)
template <typename Context>
inline bool desempilhar_argumentos(Context& ctx, const std::string& descritor, size_t extras,
                                   const char* mnemonico, std::vector<int32_t>& a) {
    size_t n = static_cast<size_t>(contar_slots_argumentos(descritor));
    if (ctx.size() < n + extras) {
        std::cerr << "Erro: pilha insuficiente para argumentos em " << mnemonico << " no PC=" << ctx.pc << "\n";
        ctx.erro_execucao = true;
        return false;
    }
    a.assign(n, 0);
    for (size_t i = n; i > 0; --i) a[i - 1] = ctx.pop();
    return !ctx.erro_execucao;
}

// invokevirtual / invokeinterface: despacho pela classe real do objeto
template <typename Context>
inline void executar_chamada_de_instancia(Context& ctx, const char* mnemonico,
                                          const std::string& classe_nome,
                                          const std::string& nome_metodo,
                                          const std::string& descritor) {
    std::vector<int32_t> a;
    if (!desempilhar_argumentos(ctx, descritor, 1, mnemonico, a)) return;
    int32_t obj_ref = ctx.pop();
    if (obj_ref == 0) {
        lancar(ctx, "java/lang/NullPointerException");
        return;
    }

    // Objeto do usuario: procura o metodo na classe real e nas superclasses
    auto& heap = obter_heap_objetos();
    auto it = heap.find(obj_ref);
    if (it != heap.end() && it->second.classe != nullptr) {
        const ClassFile* dona = nullptr;
        const MethodInfo* m = procurar_metodo(it->second.classe, nome_metodo, descritor, dona);
        if (m) {
            std::vector<int32_t> invertidos(a.rbegin(), a.rend());
            int32_t high = 0, low = 0;
            if (chamar_metodo(ctx, dona, m, obj_ref, invertidos, true, high, low)) {
                empilhar_resultado(ctx, descritor, high, low);
            }
            return;
        }
    }

    // Metodos herdados da API (Object, Throwable) e classes da API (String, StringBuilder, PrintStream...)
    if (nativo_de_instancia(ctx, obj_ref, nome_metodo, descritor, a)) return;
    falha_nao_suportado(ctx, "metodo", classe_nome, nome_metodo, descritor);
}

// Byte 0xB6: invokevirtual
template <typename Context>
inline void invokevirtual_JVM(Context& ctx) {
    uint16_t idx = 0;
    std::string classe_nome, nome_metodo, descritor;
    if (!extrair_ref_cp(ctx, "invokevirtual", idx, classe_nome, nome_metodo, descritor)) return;
    executar_chamada_de_instancia(ctx, "invokevirtual", classe_nome, nome_metodo, descritor);
}

// Byte 0xB7: invokespecial (<init>, metodos privados e super.metodo())
template <typename Context>
inline void invokespecial_JVM(Context& ctx) {
    uint16_t idx = 0;
    std::string classe_nome, nome_metodo, descritor;
    if (!extrair_ref_cp(ctx, "invokespecial", idx, classe_nome, nome_metodo, descritor)) return;

    std::vector<int32_t> a;
    if (!desempilhar_argumentos(ctx, descritor, 1, "invokespecial", a)) return;
    int32_t obj_ref = ctx.pop();
    if (obj_ref == 0) {
        lancar(ctx, "java/lang/NullPointerException");
        return;
    }

    if (classe_da_api(classe_nome)) {
        if (nome_metodo == "<init>") {
            if (nativo_construtor(ctx, obj_ref, classe_nome, descritor, a)) return;
            falha_nao_suportado(ctx, "construtor da API", classe_nome, nome_metodo, descritor);
            return;
        }
        if (nativo_de_instancia(ctx, obj_ref, nome_metodo, descritor, a)) return; // super.toString() etc.
        falha_nao_suportado(ctx, "metodo", classe_nome, nome_metodo, descritor);
        return;
    }

    ClassFile* classe_alvo = buscar_classe(classe_nome);
    if (!classe_alvo) {
        std::cerr << "Erro: classe nao encontrada em invokespecial: " << classe_nome << "\n";
        ctx.erro_execucao = true;
        return;
    }
    const ClassFile* dona = nullptr;
    const MethodInfo* m = procurar_metodo(classe_alvo, nome_metodo, descritor, dona);
    if (m) {
        std::vector<int32_t> invertidos(a.rbegin(), a.rend());
        int32_t high = 0, low = 0;
        if (chamar_metodo(ctx, dona, m, obj_ref, invertidos, true, high, low)) {
            empilhar_resultado(ctx, descritor, high, low);
        }
        return;
    }
    // O metodo nao esta nas classes do usuario: a superclasse e da API (construtor ou metodo herdado)
    if (nome_metodo == "<init>") {
        const ClassFile* c = classe_alvo;
        while (c && c->super_class_name != "none" && !classe_da_api(c->super_class_name)) c = buscar_classe(c->super_class_name);
        std::string pai = c ? c->super_class_name : std::string("java/lang/Object");
        if (nativo_construtor(ctx, obj_ref, pai, descritor, a)) return;
    } else if (nativo_de_instancia(ctx, obj_ref, nome_metodo, descritor, a)) {
        return;
    }
    falha_nao_suportado(ctx, "metodo", classe_nome, nome_metodo, descritor);
}

// Byte 0xB8: invokestatic
template <typename Context>
inline void invokestatic_JVM(Context& ctx) {
    uint16_t idx = 0;
    std::string classe_nome, nome_metodo, descritor;
    if (!extrair_ref_cp(ctx, "invokestatic", idx, classe_nome, nome_metodo, descritor)) return;

    std::vector<int32_t> a;
    if (!desempilhar_argumentos(ctx, descritor, 0, "invokestatic", a)) return;

    if (classe_da_api(classe_nome)) {
        if (nativo_estatico(ctx, classe_nome, nome_metodo, descritor, a)) return;
        falha_nao_suportado(ctx, "metodo estatico da API", classe_nome, nome_metodo, descritor);
        return;
    }

    ClassFile* classe_alvo = buscar_classe(classe_nome);
    if (!classe_alvo) {
        ctx.erro_execucao = true;
        return;
    }
    const ClassFile* dona = nullptr;
    const MethodInfo* m = procurar_metodo(classe_alvo, nome_metodo, descritor, dona);
    if (!m) {
        std::cerr << "Erro: NoSuchMethodError: " << nome_java(classe_nome) << "." << nome_metodo << descritor << "\n";
        ctx.erro_execucao = true;
        return;
    }
    garantir_classe_inicializada(ctx, const_cast<ClassFile*>(dona));
    if (ctx.parar()) return;
    std::vector<int32_t> invertidos(a.rbegin(), a.rend());
    int32_t high = 0, low = 0;
    if (chamar_metodo(ctx, dona, m, 0, invertidos, false, high, low)) {
        empilhar_resultado(ctx, descritor, high, low);
    }
}

// Byte 0xB9: invokeinterface
template <typename Context>
inline void invokeinterface_JVM(Context& ctx) {
    uint16_t idx = 0;
    std::string classe_nome, nome_metodo, descritor;
    if (!extrair_ref_cp(ctx, "invokeinterface", idx, classe_nome, nome_metodo, descritor)) return;
    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size()) {
        std::cerr << "Erro: bytes finais ausentes em invokeinterface\n";
        ctx.erro_execucao = true;
        return;
    }
    ctx.pc += 2;
    executar_chamada_de_instancia(ctx, "invokeinterface", classe_nome, nome_metodo, descritor);
}

// Byte 0xBA: invokedynamic (somente concatenacao de strings)
template <typename Context>
inline void invokedynamic_JVM(Context& ctx) {
    uint16_t idx = 0;
    std::string bootstrap_info, nome_metodo, descritor;
    if (!extrair_ref_cp(ctx, "invokedynamic", idx, bootstrap_info, nome_metodo, descritor)) return;
    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size()) {
        std::cerr << "Erro: bytes finais ausentes em invokedynamic\n";
        ctx.erro_execucao = true;
        return;
    }
    ctx.pc += 2;
    invocar_dinamico(ctx, idx);
}

// Rejeita tamanhos de array que nao cabem na memoria da JVM
template <typename Context>
inline bool tamanho_de_array_valido(Context& ctx, int32_t count) {
    if (count < 0) {
        lancar(ctx, "java/lang/NegativeArraySizeException", std::to_string(count));
        return false;
    }
    if (count > 100000000) {
        lancar(ctx, "java/lang/OutOfMemoryError", "Java heap space");
        return false;
    }
    return true;
}

// Byte 0xBB: new
template <typename Context>
inline void new_obj(Context& ctx) {
    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size() || !ctx.classe) {
        std::cerr << "Erro: contexto invalido ou operandos faltando em new\n";
        ctx.erro_execucao = true;
        return;
    }
    uint16_t high = static_cast<uint16_t>(ctx.code[ctx.pc++]);
    uint16_t low  = static_cast<uint16_t>(ctx.code[ctx.pc++]);
    uint16_t cp_index = static_cast<uint16_t>((high << 8) | low);

    const auto& cp = ctx.classe->constant_pool;
    if (cp_index == 0 || cp_index >= cp.size() || cp[cp_index].tag != 7) {
        std::cerr << "Erro: entrada invalida em new (#" << cp_index << ")\n";
        ctx.erro_execucao = true;
        return;
    }

    std::string nome_classe = resolver_cp_string(cp, cp[cp_index].index1);
    if (classe_da_api(nome_classe)) {
        if (nome_classe == "java/lang/String") {
            ctx.push(alocar_string(u""));
        } else if (nome_classe == "java/lang/StringBuilder" || nome_classe == "java/lang/StringBuffer") {
            ctx.push(alocar_builder());
        } else if (nome_classe == "java/lang/Object" || pais_da_api().count(nome_classe)) {
            ctx.push(alocar_objeto_heap(nullptr, nome_classe));
        } else {
            std::cerr << "Erro: classe da API nao suportada: " << nome_java(nome_classe) << "\n";
            ctx.erro_execucao = true;
        }
        return;
    }

    ClassFile* target_class = buscar_classe(nome_classe);
    if (!target_class) {
        std::cerr << "Erro: NoClassDefFoundError em new: " << nome_classe << "\n";
        ctx.erro_execucao = true;
        return;
    }

    garantir_classe_inicializada(ctx, target_class);
    if (ctx.parar()) return;

    ctx.push(alocar_objeto_heap(target_class));
}

// Byte 0xBC: newarray
template <typename Context>
inline void newarray(Context& ctx) {
    if (ctx.pc >= ctx.code.size() || ctx.empty()) {
        std::cerr << "Erro: operando ou pilha faltando em newarray\n";
        ctx.erro_execucao = true;
        return;
    }
    uint8_t atype = ctx.code[ctx.pc++];
    int32_t count = ctx.pop();
    if (!tamanho_de_array_valido(ctx, count)) return;

    const char* tipo_nome = "desconhecido";
    switch (atype) {
        case 4:  tipo_nome = "boolean"; break;
        case 5:  tipo_nome = "char";    break;
        case 6:  tipo_nome = "float";   break;
        case 7:  tipo_nome = "double";  break;
        case 8:  tipo_nome = "byte";    break;
        case 9:  tipo_nome = "short";   break;
        case 10: tipo_nome = "int";     break;
        case 11: tipo_nome = "long";    break;
        default:
            std::cerr << "Erro: atype invalido em newarray\n";
            ctx.erro_execucao = true;
            return;
    }
    bool is_64 = (atype == 7 || atype == 11);
    ctx.push(alocar_array_heap(tipo_nome, count, is_64));
}

// Byte 0xBD: anewarray
template <typename Context>
inline void anewarray(Context& ctx) {
    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size() || !ctx.classe || ctx.empty()) {
        std::cerr << "Erro: contexto invalido em anewarray\n";
        ctx.erro_execucao = true;
        return;
    }
    uint16_t high = static_cast<uint16_t>(ctx.code[ctx.pc++]);
    uint16_t low  = static_cast<uint16_t>(ctx.code[ctx.pc++]);
    uint16_t cp_index = static_cast<uint16_t>((high << 8) | low);
    const auto& cp = ctx.classe->constant_pool;
    if (cp_index == 0 || cp_index >= cp.size()) {
        std::cerr << "Erro: indice #" << cp_index << " fora do Constant Pool em anewarray\n";
        ctx.erro_execucao = true;
        return;
    }
    int32_t count = ctx.pop();
    if (!tamanho_de_array_valido(ctx, count)) return;
    std::string nome_elemento = resolver_cp_string(cp, cp[cp_index].index1);
    ctx.push(alocar_array_heap(nome_elemento, count, false));
}

// Byte 0xBE: arraylength
template <typename Context>
inline void arraylength(Context& ctx) {
    if (ctx.empty()) {
        std::cerr << "Erro: pilha vazia em arraylength\n";
        ctx.erro_execucao = true;
        return;
    }
    int32_t arrayref = ctx.pop();
    if (arrayref == 0) {
        lancar(ctx, "java/lang/NullPointerException");
        return;
    }
    auto& arrays = obter_heap_arrays();
    auto it = arrays.find(arrayref);
    if (it == arrays.end()) {
        std::cerr << "Erro: referencia de array invalida em arraylength (" << arrayref << ")\n";
        ctx.erro_execucao = true;
        return;
    }
    int32_t length = static_cast<int32_t>(it->second.is_64 ? it->second.dados64.size() : it->second.dados.size());
    ctx.push(length);
}

// Byte 0xBF: athrow
template <typename Context>
inline void athrow(Context& ctx) {
    if (ctx.empty()) { ctx.erro_execucao = true; return; }
    int32_t exc_ref = ctx.pop();
    if (exc_ref == 0) {
        lancar(ctx, "java/lang/NullPointerException");
        return;
    }
    if (!e_throwable(exc_ref)) {
        std::cerr << "Erro: athrow de objeto que nao e Throwable\n";
        ctx.erro_execucao = true;
        return;
    }
    ctx.excecao = exc_ref;
}

// Le o operando de 2 bytes (indice de classe) de checkcast/instanceof
template <typename Context>
inline bool nome_de_classe_do_operando(Context& ctx, std::string& nome) {
    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size() || !ctx.classe || ctx.empty()) {
        ctx.erro_execucao = true;
        return false;
    }
    uint16_t idx = static_cast<uint16_t>((ctx.code[ctx.pc] << 8) | ctx.code[ctx.pc + 1]);
    ctx.pc += 2;
    const auto& cp = ctx.classe->constant_pool;
    if (idx == 0 || idx >= cp.size() || cp[idx].tag != 7) {
        ctx.erro_execucao = true;
        return false;
    }
    nome = resolver_cp_string(cp, cp[idx].index1);
    return true;
}

// Byte 0xC0: checkcast
template <typename Context>
inline void checkcast(Context& ctx) {
    std::string alvo;
    if (!nome_de_classe_do_operando(ctx, alvo)) return;
    int32_t ref = ctx.top();
    if (ref == 0) return;
    std::string tipo = nome_classe_de(ref);
    if (!tipo.empty() && !e_subtipo(tipo, alvo)) {
        lancar(ctx, "java/lang/ClassCastException", nome_java(tipo) + " cannot be cast to " + nome_java(alvo));
    }
}

// Byte 0xC1: instanceof
template <typename Context>
inline void instanceof_JVM(Context& ctx) {
    std::string alvo;
    if (!nome_de_classe_do_operando(ctx, alvo)) return;
    int32_t ref = ctx.pop();
    ctx.push(ref != 0 && e_subtipo(nome_classe_de(ref), alvo) ? INT32_C(1) : INT32_C(0));
}

template <typename Context>
inline void monitorenter(Context& ctx) {
    if (ctx.empty()) { ctx.erro_execucao = true; return; }
    if (ctx.pop() == 0) lancar(ctx, "java/lang/NullPointerException");
}

template <typename Context>
inline void monitorexit(Context& ctx) {
    if (ctx.empty()) { ctx.erro_execucao = true; return; }
    if (ctx.pop() == 0) lancar(ctx, "java/lang/NullPointerException");
}

template <typename Context>
inline void wide(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;
    if (ctx.pc >= ctx.code.size()) { ctx.erro_execucao = true; return; }
    uint8_t sub_op = ctx.code[ctx.pc++];
    if (sub_op == 0x84) {
        if (static_cast<size_t>(ctx.pc) + 3 >= ctx.code.size()) { ctx.erro_execucao = true; return; }
        uint16_t idx = static_cast<uint16_t>((static_cast<uint16_t>(ctx.code[ctx.pc]) << 8) | ctx.code[ctx.pc + 1]);
        int16_t inc = ler_i16_be(ctx.code, static_cast<size_t>(ctx.pc) + 2);
        ctx.pc += 4;
        if (static_cast<size_t>(idx) >= ctx.locais.size()) { ctx.erro_execucao = true; return; }
        ctx.locais[idx] += static_cast<int32_t>(inc);
        return;
    }
    if (static_cast<size_t>(ctx.pc) + 1 >= ctx.code.size()) { ctx.erro_execucao = true; return; }
    uint16_t idx = static_cast<uint16_t>((static_cast<uint16_t>(ctx.code[ctx.pc]) << 8) | ctx.code[ctx.pc + 1]);
    ctx.pc += 2;
    if (static_cast<size_t>(idx) >= ctx.locais.size()) { ctx.erro_execucao = true; return; }
    switch (sub_op) {
        case 0x15: case 0x17: case 0x19: ctx.push(ctx.locais[idx]); break;
        case 0x16: case 0x18: ctx.push(ctx.locais[idx]); ctx.push(ctx.locais[idx + 1]); break;
        case 0x36: case 0x38: case 0x3A: ctx.locais[idx] = ctx.pop(); break;
        case 0x37: case 0x39: ctx.locais[idx + 1] = ctx.pop(); ctx.locais[idx] = ctx.pop(); break;
        case 0xA9: ctx.pc = static_cast<uint32_t>(ctx.locais[idx]); break;
        default: std::cerr << "Erro: sub-opcode invalido em wide no PC=" << base_pc << "\n"; ctx.erro_execucao = true; break;
    }
}

// Cria um array multidimensional. 'descritor' e o do array a criar (ex.: "[[I")
// e 'contagens' tem o tamanho de cada dimensao, da mais externa para a mais interna.
inline int32_t criar_multiarray(const std::string& descritor, const std::vector<int32_t>& contagens, size_t nivel) {
    std::string elem = descritor.substr(1); // descritor do elemento
    std::string tipo;
    if (elem[0] == '[') tipo = elem;
    else if (elem[0] == 'L') tipo = elem.substr(1, elem.size() - 2);
    else {
        static const char* const L = "ZCFDBSIJ";
        static const char* const N[] = {"boolean", "char", "float", "double", "byte", "short", "int", "long"};
        tipo = N[std::strchr(L, elem[0]) - L];
    }
    bool is_64 = elem == "J" || elem == "D";
    int32_t id = alocar_array_heap(tipo, contagens[nivel], is_64);
    if (nivel + 1 < contagens.size()) {
        for (int32_t i = 0; i < contagens[nivel]; ++i) {
            int32_t filho = criar_multiarray(elem, contagens, nivel + 1);
            obter_heap_arrays()[id].dados[static_cast<size_t>(i)] = filho;
        }
    }
    return id;
}

template <typename Context>
inline void multianewarray(Context& ctx) {
    if (static_cast<size_t>(ctx.pc) + 2 >= ctx.code.size() || !ctx.classe) { ctx.erro_execucao = true; return; }
    uint16_t high = static_cast<uint16_t>(ctx.code[ctx.pc++]);
    uint16_t low  = static_cast<uint16_t>(ctx.code[ctx.pc++]);
    uint16_t cp_index = static_cast<uint16_t>((high << 8) | low);
    uint8_t dimensions = ctx.code[ctx.pc++];
    const auto& cp = ctx.classe->constant_pool;
    if (dimensions == 0 || ctx.size() < static_cast<size_t>(dimensions) || cp_index == 0 ||
        cp_index >= cp.size() || cp[cp_index].tag != 7) {
        ctx.erro_execucao = true;
        return;
    }
    std::string descritor = resolver_cp_string(cp, cp[cp_index].index1);
    size_t profundidade = 0;
    while (profundidade < descritor.size() && descritor[profundidade] == '[') ++profundidade;
    if (profundidade < dimensions) { ctx.erro_execucao = true; return; }

    std::vector<int32_t> contagens(dimensions);
    for (int i = dimensions - 1; i >= 0; --i) contagens[static_cast<size_t>(i)] = ctx.pop();
    int64_t total = 1;
    for (size_t i = 0; i < contagens.size(); ++i) {
        if (!tamanho_de_array_valido(ctx, contagens[i])) return;
        total *= (contagens[i] > 0 ? contagens[i] : 1);
        if (total > 100000000) { lancar(ctx, "java/lang/OutOfMemoryError", "Java heap space"); return; }
    }
    ctx.push(criar_multiarray(descritor, contagens, 0));
}

template <typename Context>
inline void ifnull(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;
    int16_t branch = ler_i16_be(ctx.code, ctx.pc); ctx.pc += 2;
    if (ctx.pop() == 0) {
        uint32_t novo_pc = 0;
        if (aplicar_salto_relativo(base_pc, branch, ctx.code.size(), novo_pc)) ctx.pc = novo_pc;
        else ctx.erro_execucao = true;
    }
}

template <typename Context>
inline void ifnonnull(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;
    int16_t branch = ler_i16_be(ctx.code, ctx.pc); ctx.pc += 2;
    if (ctx.pop() != 0) {
        uint32_t novo_pc = 0;
        if (aplicar_salto_relativo(base_pc, branch, ctx.code.size(), novo_pc)) ctx.pc = novo_pc;
        else ctx.erro_execucao = true;
    }
}

template <typename Context>
inline void goto_w(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;
    int32_t branch = ler_i32_be(ctx.code, ctx.pc); ctx.pc += 4;
    uint32_t novo_pc = 0;
    if (aplicar_salto_relativo(base_pc, branch, ctx.code.size(), novo_pc)) ctx.pc = novo_pc;
    else ctx.erro_execucao = true;
}

template <typename Context>
inline void jsr_w(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;
    int32_t branch = ler_i32_be(ctx.code, ctx.pc); ctx.pc += 4;
    ctx.push(static_cast<int32_t>(base_pc + 5u));
    uint32_t novo_pc = 0;
    if (aplicar_salto_relativo(base_pc, branch, ctx.code.size(), novo_pc)) ctx.pc = novo_pc;
    else ctx.erro_execucao = true;
}

template <typename Context> inline void breakpoint_JVM(Context& ctx) { std::cerr << "Erro: breakpoint (0xCA)\n"; ctx.erro_execucao = true; }
template <typename Context> inline void impdep1_JVM(Context& ctx) { std::cerr << "Erro: impdep1 (0xCB)\n"; ctx.erro_execucao = true; }
template <typename Context> inline void impdep2_JVM(Context& ctx) { std::cerr << "Erro: impdep2 (0xCC)\n"; ctx.erro_execucao = true; }

template <typename Context>
inline void no_implementation(Context& ctx) {
    uint32_t base_pc = (ctx.pc > 0) ? (ctx.pc - 1) : 0;
    std::cerr << "Erro: opcode nao implementado no PC=" << base_pc << "\n";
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
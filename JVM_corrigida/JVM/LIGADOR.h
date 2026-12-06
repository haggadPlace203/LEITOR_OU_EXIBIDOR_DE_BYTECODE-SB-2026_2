/*==================================================*/
/*  Informações sobre o desenvolvedor & assinatura  */
/* Carlos Luan Silva Pereira,Luiz Fernando C. Soaris*/
/* Natalia Leal e Enzo Luz -  Eng. Mecatrônica      */
/*       Estudante da Universidade da Brasília      */
/*           Brasília - DF - 01/12/2026             */
/*==================================================*/

#ifndef LIGADOR_H
#define LIGADOR_H

#include <cstdint>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include "CARREGADOR.h"

/*==================================================*/
/*   1. CONFIGURACAO DO DIRETORIO BASE E ATALHOS    */
/*==================================================*/

struct ConfiguracaoCaminhoJVM {
    bool definido = false;
    std::string diretorio_base;                  // Ex.: "C:/Projetos/Teste/" ou "JAVA/CPX/" ou "" (pasta atual)
    std::string atalho_projeto = "JAVA/CPX/";    // Atalho padrao quando nao ha diretorio explicito
};

inline ConfiguracaoCaminhoJVM& obter_config_caminho() {
    static ConfiguracaoCaminhoJVM cfg;
    return cfg;
}

// --limpo: mostra somente a saida do programa Java (sem rastreio nem constant pool)
inline bool& saida_limpa() {
    static bool limpa = false;
    return limpa;
}

// Method Area / HEAP de classes fixas na memoria
inline std::unordered_map<std::string, std::unique_ptr<ClassFile>>& obter_heap_classes() {
    static std::unordered_map<std::string, std::unique_ptr<ClassFile>> HEAP;
    return HEAP;
}

inline std::string normalizar_separadores(std::string caminho) {
    for (size_t i = 0; i < caminho.size(); ++i) {
        if (caminho[i] == '\\') {
            caminho[i] = '/';
        }
    }
    return caminho;
}

inline std::string remover_aspas_e_espacos(std::string s) {
    while (!s.empty() && (s.front() == ' ' || s.front() == '\t' || s.front() == '\r' || s.front() == '\n' || s.front() == '"')) {
        s.erase(s.begin());
    }
    while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r' || s.back() == '\n' || s.back() == '"')) {
        s.pop_back();
    }
    return s;
}

inline std::string garantir_barra_final(std::string dir) {
    dir = normalizar_separadores(dir);
    if (!dir.empty() && dir.back() != '/') {
        dir += '/';
    }
    return dir;
}

inline bool arquivo_existe(const std::string& caminho) {
    std::ifstream f(caminho, std::ios::binary);
    return f.is_open();
}

// Remove ".class" se presente ao final
inline std::string strip_extensao_class(std::string s) {
    if (s.size() >= 6 && s.substr(s.size() - 6) == ".class") {
        s.erase(s.size() - 6);
    }
    return s;
}

/*==================================================*/
/*   2. PARTE 1: EXTRAIR E FIXAR O CAMINHO DO .CLASS */
/*==================================================*/

// Recebe a entrada bruta do usuario (ex.: "D:\MeuLab\Garagem.class", "Garagem",
// "JAVA/CPX/Garagem.class" ou "D:\MeuLab\") e separa:
// - diretorio_fixo (tudo antes do nome da classe / .class)
// - nome_classe_cp (nome interno sem ".class", compativel com o Constant Pool)
inline void configurar_diretorio_e_classe_inicial(const std::string& entrada_bruta,
                                                  std::string& out_nome_classe_cp) {
    auto& cfg = obter_config_caminho();
    std::string limpo = normalizar_separadores(remover_aspas_e_espacos(entrada_bruta));

    if (limpo.empty()) {
        cfg.diretorio_base = "";
        cfg.definido = true;
        out_nome_classe_cp.clear();
        return;
    }

    // Caso o usuario tenha digitado apenas um diretorio terminado em '/'
    if (limpo.back() == '/') {
        cfg.diretorio_base = limpo;
        cfg.definido = true;
        out_nome_classe_cp.clear();
        return;
    }

    std::string sem_ext = strip_extensao_class(limpo);
    size_t ultima_barra = sem_ext.find_last_of('/');

    if (ultima_barra != std::string::npos) {
        // Caminho completo ou relativo informado pelo usuario: separa diretorio e nome da classe
        cfg.diretorio_base = sem_ext.substr(0, ultima_barra + 1);
        out_nome_classe_cp = sem_ext.substr(ultima_barra + 1);
    } else {
        // Usuario digitou apenas o nome (ex.: "Garagem" ou "Garagem.class"):
        // Filtra atalho de projeto se existir na pasta, senao usa diretorio atual ("")
        out_nome_classe_cp = sem_ext;
        std::string candidato_atalho = garantir_barra_final(cfg.atalho_projeto) + out_nome_classe_cp + ".class";
        std::string candidato_local  = out_nome_classe_cp + ".class";

        if (arquivo_existe(candidato_local)) {
            cfg.diretorio_base = "";
        } else if (arquivo_existe(candidato_atalho)) {
            cfg.diretorio_base = garantir_barra_final(cfg.atalho_projeto);
        } else {
            cfg.diretorio_base = "";
        }
    }

    cfg.definido = true;
}

inline void definir_diretorio_base_fixo(const std::string& diretorio) {
    auto& cfg = obter_config_caminho();
    cfg.diretorio_base = diretorio.empty() ? std::string("") : garantir_barra_final(remover_aspas_e_espacos(diretorio));
    cfg.definido = true;
}

inline std::string obter_diretorio_base_fixo() {
    return obter_config_caminho().diretorio_base;
}

inline void exibir_info_classe(const ClassFile* ptr) {
    if (ptr == nullptr) {
        std::cout << "[Ponteiro de classe nulo]\n";
        return;
    }

    std::cout << "========================================\n";
    std::cout << "Diretorio base:   " << (obter_diretorio_base_fixo().empty() ? "(atual)" : obter_diretorio_base_fixo()) << "\n";
    std::cout << "Endereco HEAP:    " << ptr << "\n";
    std::cout << "Classe carregada: " << ptr->this_class_name << "\n";
    std::cout << "Superclasse:      " << ptr->super_class_name << "\n";
    std::cout << "Versao Java:      " << (ptr->major_version - 44) << "\n";
    std::cout << "Entradas CP:      " << (ptr->constant_pool_count - 1) << "\n";
    std::cout << "Metodos:          " << ptr->methods.size() << "\n";
    std::cout << "========================================\n";
}


/*==================================================*/
/*   3. PARTE 2: RESOLVER VIA CONSTANT POOL + DIR   */
/*==================================================*/

// Normaliza um nome vindo do Constant Pool (ex.: "Carro", "Veiculo", "JAVA/CPX/Carro")
inline std::string normalizar_nome_cp(const std::string& nome_cp) {
    std::string s = normalizar_separadores(remover_aspas_e_espacos(nome_cp));
    s = strip_extensao_class(s);
    while (!s.empty() && s.front() == '/') {
        s.erase(s.begin());
    }
    return s;
}

// Monta o caminho fisico final: diretorio raiz fixado + nome completo do Constant Pool.
inline std::string resolver_caminho_arquivo_cp(const std::string& nome_cp) {
    const auto& cfg = obter_config_caminho();
    std::string nome_limpo = normalizar_nome_cp(nome_cp);
    std::string dir = cfg.definido ? cfg.diretorio_base : std::string("");
    return dir + nome_limpo + ".class";
}

// Nomes alternativos (ex.: "Main" e "pacote/Main") para a mesma classe ja carregada
inline std::unordered_map<std::string, ClassFile*>& obter_apelidos_classes() {
    static std::unordered_map<std::string, ClassFile*> apelidos;
    return apelidos;
}

inline bool classe_disponivel(const std::string& nome_cp) {
    std::string chave = normalizar_nome_cp(nome_cp);
    return obter_heap_classes().count(chave) || obter_apelidos_classes().count(chave) ||
           arquivo_existe(resolver_caminho_arquivo_cp(chave));
}

// Depois de carregar a classe inicial, sobe o diretorio base ate a raiz dos pacotes
// (ex.: dir "x/pacote/sub/" e classe "pacote/sub/Main" -> raiz "x/")
inline void ajustar_raiz_pacotes(const ClassFile* inicial) {
    auto& cfg = obter_config_caminho();
    std::string nome = inicial->this_class_name;
    size_t barra = nome.find_last_of('/');
    if (barra == std::string::npos) return;
    std::string pacote = nome.substr(0, barra + 1);
    std::string& dir = cfg.diretorio_base;
    if (dir.size() >= pacote.size() && dir.compare(dir.size() - pacote.size(), pacote.size(), pacote) == 0) {
        dir.erase(dir.size() - pacote.size());
    }
}

// Busca a classe na HEAP pelo nome do Constant Pool; se nao existir, carrega do diretorio fixado.
inline ClassFile* buscar_classe(const std::string& nome_cp_bruto) {
    if (nome_cp_bruto.empty()) {
        return nullptr;
    }

    std::string chave = normalizar_nome_cp(nome_cp_bruto);
    if (chave.empty()) {
        return nullptr;
    }

    // Ignora classes internas do Java (rt.jar)
    if (chave.find("sun/") == 0) {
        return nullptr;
    }

    auto& HEAP = obter_heap_classes();

    // 1. Ja carregada na HEAP?
    auto it = HEAP.find(chave);
    if (it != HEAP.end()) {
        return it->second.get();
    }

    auto apelido = obter_apelidos_classes().find(chave);
    if (apelido != obter_apelidos_classes().end()) {
        return apelido->second;
    }

    // 2. Carrega do disco usando o diretorio fixo + nome do Constant Pool
    
    if (!saida_limpa()) std::cout << "LOADERING" << "\n";

    std::string caminho_arquivo = resolver_caminho_arquivo_cp(chave);
    ClassFile classe = carregar_classe(caminho_arquivo);
    if (!classe.carregado) {
        std::cerr << "Erro: Nao foi possivel carregar a classe '" << chave
                  << "' a partir de '" << caminho_arquivo << "'\n";
        return nullptr;
    } else if (!saida_limpa()) {
        std::cout << "LOADED" << "\n";
        exibir_info_classe(&classe);
        std::cout << "\n";
    }

    // Indexa pela chave do Constant Pool e tambem por this_class_name se diferir
    std::string nome_oficial = normalizar_nome_cp(classe.this_class_name);
    std::unique_ptr<ClassFile> ptr(new ClassFile(std::move(classe)));
    ClassFile* ponteiro_retorno = ptr.get();

    HEAP[chave] = std::move(ptr);
    if (!nome_oficial.empty() && nome_oficial != chave) {
        obter_apelidos_classes()[nome_oficial] = ponteiro_retorno;
    }

    return ponteiro_retorno;
}


#endif // LIGADOR_H
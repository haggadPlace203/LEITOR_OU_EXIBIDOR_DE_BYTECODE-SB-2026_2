#!/usr/bin/env python3
"""Compara a nossa JVM com a JVM real.

Para cada programa em tests/programas e cada versao alvo (Java 2, 6 e 8):
compila com javac, executa nas duas maquinas e compara a saida padrao, o codigo
de saida e, nas excecoes nao capturadas, a primeira linha do erro.

Uso:  python3 -I tests/testar.py --jvm ./jvm [--javac javac] [--java java]
Requer um JDK 8 (e o unico que ainda compila para Java 2 e 6 sem avisos de erro).
"""
import argparse
import glob
import os
import re
import shutil
import subprocess
import sys

AQUI = os.path.dirname(os.path.abspath(__file__))
VERSOES = {"2": ("1.2", 46), "6": ("1.6", 50), "8": ("1.8", 52)}
JDK8 = "/usr/lib/jvm/java-8-openjdk-amd64"


def padrao(ferramenta):
    for c in (os.path.join(JDK8, "bin", ferramenta), os.path.join(JDK8, "jre", "bin", ferramenta)):
        if os.path.exists(c):
            return c
    return ferramenta


def rodar(cmd, cwd=None, tempo=120):
    env = {k: v for k, v in os.environ.items() if k not in ("JAVA_TOOL_OPTIONS", "_JAVA_OPTIONS")}
    return subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, timeout=tempo)


def metadados(fonte):
    texto = open(fonte, encoding="utf-8").read()
    def pega(chave, vazio):
        m = re.search(r"^// %s: (.*)$" % chave, texto, re.M)
        return m.group(1).strip() if m else vazio
    return int(pega("min", "2")), pega("args", "").split()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--jvm", default="./jvm")
    ap.add_argument("--javac", default=padrao("javac"))
    ap.add_argument("--java", default=padrao("java"))
    ap.add_argument("--filtro", default="")
    a = ap.parse_args()
    jvm = os.path.abspath(a.jvm)
    programas = os.path.join(AQUI, "programas")
    fontes = sorted(glob.glob(os.path.join(programas, "*.java")))
    casos = [(os.path.basename(f)[:-5], [f]) for f in fontes]
    casos.append(("pacote/Principal", sorted(glob.glob(os.path.join(programas, "pacote", "**", "*.java"), recursive=True))))

    total = falhas = 0
    for nome, arquivos in casos:
        if a.filtro not in nome:
            continue
        minimo, args = metadados(arquivos[0])
        for versao, (alvo, major) in VERSOES.items():
            if int(versao) < minimo:
                continue
            saida = os.path.join(AQUI, "build", "java" + versao, nome.split("/")[0])
            shutil.rmtree(saida, ignore_errors=True)
            os.makedirs(saida)
            c = rodar([a.javac, "-encoding", "utf-8", "-nowarn", "-source", alvo, "-target", alvo, "-d", saida] + arquivos)
            total += 1
            rotulo = "%-28s Java %s" % (nome, versao)
            if c.returncode != 0:
                falhas += 1
                print("FALHA", rotulo, "(nao compilou)\n", c.stderr.decode(errors="replace")[:600])
                continue
            classe = os.path.join(saida, nome + ".class")
            gerado = int.from_bytes(open(classe, "rb").read()[6:8], "big")
            assert gerado == major, "versao inesperada %d" % gerado
            real = rodar([a.java, "-Xss4m", "-Dfile.encoding=UTF-8", "-cp", saida, nome.replace("/", ".")] + args)
            try:
                nosso = rodar([jvm, classe] + args)
            except subprocess.TimeoutExpired:
                falhas += 1
                print("FALHA", rotulo, "(tempo esgotado)")
                continue
            problemas = []
            if real.stdout != nosso.stdout:
                lr, ln = real.stdout.split(b"\n"), nosso.stdout.split(b"\n")
                i = next((k for k in range(min(len(lr), len(ln))) if lr[k] != ln[k]), min(len(lr), len(ln)))
                problemas.append("saida difere na linha %d: java=%r nossa=%r (%d x %d linhas)" %
                                 (i + 1, lr[i:i + 2], ln[i:i + 2], len(lr), len(ln)))
            if real.returncode != nosso.returncode:
                problemas.append("codigo de saida: java=%d nossa=%d" % (real.returncode, nosso.returncode))
            e_real, e_nosso = real.stderr.split(b"\n")[0], nosso.stderr.split(b"\n")[0]
            if e_real != e_nosso:
                problemas.append("stderr: java=%r nossa=%r" % (e_real, e_nosso))
            if problemas:
                falhas += 1
                print("FALHA", rotulo)
                for p in problemas:
                    print("      ", p)
            else:
                print("ok   ", rotulo, "(%d linhas)" % real.stdout.count(b"\n"))
    # Opcodes que o javac nao gera: programa montado com o Jasmin (se instalado)
    if a.filtro in "jasmin/Opcodes":
        montador = shutil.which("jasmin")
        if not montador:
            print("pulado jasmin/Opcodes (instale o pacote jasmin-sable)")
        else:
            total += 1
            saida = os.path.join(AQUI, "build", "jasmin")
            shutil.rmtree(saida, ignore_errors=True)
            os.makedirs(saida)
            rodar([montador, "-d", saida, os.path.join(AQUI, "jasmin", "Opcodes.j")])
            classe = os.path.join(saida, "Opcodes.class")
            dados = bytearray(open(classe, "rb").read())
            achado = re.search(rb"\xa8(..)\x00\x00", dados, re.S)  # jsr + nop + nop
            assert achado, "marcador de jsr_w nao encontrado"
            dados[achado.start():achado.end()] = b"\xc9\x00\x00" + achado.group(1)
            open(classe, "wb").write(bytes(dados))
            real = rodar([a.java, "-cp", saida, "Opcodes"])
            nosso = rodar([jvm, classe])
            if (real.stdout, real.returncode) != (nosso.stdout, nosso.returncode):
                falhas += 1
                print("FALHA jasmin/Opcodes", real.returncode, nosso.returncode, nosso.stderr[:300])
            else:
                print("ok    %-28s (%d linhas)" % ("jasmin/Opcodes", real.stdout.count(b"\n")))
    print("\n%d casos, %d falha(s)" % (total, falhas))
    sys.exit(1 if falhas else 0)


if __name__ == "__main__":
    main()

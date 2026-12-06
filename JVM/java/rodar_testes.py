#!/usr/bin/env python3

#/*==================================================*/
#/*  Informações sobre o desenvolvedor & assinatura  */
#/* Carlos Luan Silva Pereira,Luiz Fernando C. Soaris*/
#/* Natalia Leal e Enzo Luz -  Eng. Mecatrônica      */
#/*       Estudante da Universidade da Brasília      */
#/*           Brasília - DF - 06/11/2026             */
#/*==================================================*/


"""Compara a saida do interpretador com a do Java real em tabela lado a lado.

Uso (dentro da pasta dos testes):  python rodar_testes.py [caminho_do_interpretador]
Padrao do interpretador: ../JVM.exe
"""
import glob
import os
import shutil
import subprocess
import sys


def formatar_celula(texto: str, largura: int) -> str:
    texto_limpo = texto.replace("\t", "    ")
    if len(texto_limpo) <= largura:
        return texto_limpo.ljust(largura)
    return texto_limpo[: largura - 1] + "…"


def imprimir_tabela_lado_a_lado(
    nome_teste: str,
    status: str,
    rc_java: int,
    rc_jvm: int,
    linhas_java: list[str],
    linhas_jvm: list[str],
    stderr_jvm: str,
) -> None:
    col_java = 46
    col_jvm = 46
    total_linhas = max(len(linhas_java), len(linhas_jvm), 1)

    print(f"\n=== {nome_teste} | Status: {status} | rc(java={rc_java}, jvm={rc_jvm}) ===")
    print(f"+{'-' * (col_java + 2)}+{'-' * (col_jvm + 2)}+")
    print(f"| {'JAVA (real)'.ljust(col_java)} | {'JVM.exe (interpretador)'.ljust(col_jvm)} |")
    print(f"+{'-' * (col_java + 2)}+{'-' * (col_jvm + 2)}+")

    for i in range(total_linhas):
        lj = linhas_java[i] if i < len(linhas_java) else "<sem linha>"
        lv = linhas_jvm[i] if i < len(linhas_jvm) else "<sem linha>"
        marcador = "==" if lj == lv else "!="
        cj = formatar_celula(f"{marcador} {lj}", col_java)
        cv = formatar_celula(f"{marcador} {lv}", col_jvm)
        print(f"| {cj} | {cv} |")

    print(f"+{'-' * (col_java + 2)}+{'-' * (col_jvm + 2)}+")

    if stderr_jvm.strip():
        print("stderr (JVM.exe):")
        print(stderr_jvm.strip()[:800])


def main() -> int:
    aqui = os.path.dirname(os.path.abspath(__file__))
    interpretador = os.path.abspath(
        sys.argv[1] if len(sys.argv) > 1 else os.path.join(aqui, "..", "JVM.exe")
    )

    if not os.path.isfile(interpretador):
        print(f"Erro: interpretador nao encontrado em: {interpretador}", file=sys.stderr)
        return 2

    saida = os.path.join(aqui, "build")
    shutil.rmtree(saida, ignore_errors=True)
    os.makedirs(saida, exist_ok=True)

    fontes = sorted(set(glob.glob(os.path.join(aqui, "*.java"))))
    if not fontes:
        print(f"Nenhum arquivo .java encontrado em: {aqui}")
        return 1

    subprocess.run(
        ["javac", "-encoding", "utf-8", "-nowarn", "-d", saida] + fontes,
        check=True,
    )

    nomes = [os.path.splitext(os.path.basename(f))[0] for f in fontes]
    falhas = 0

    for nome in nomes:
        java_proc = subprocess.run(
            ["java", "-Dfile.encoding=UTF-8", "-Dstdout.encoding=UTF-8", "-cp", ".", nome],
            cwd=saida,
            capture_output=True,
            timeout=60,
        )
        jvm_proc = subprocess.run(
            [interpretador, "--limpo", f"{nome}.class"],
            cwd=saida,
            capture_output=True,
            timeout=120,
        )

        out_java = java_proc.stdout.replace(b"\r\n", b"\n").decode("utf-8", errors="replace")
        out_jvm = jvm_proc.stdout.replace(b"\r\n", b"\n").decode("utf-8", errors="replace")
        err_jvm = jvm_proc.stderr.replace(b"\r\n", b"\n").decode("utf-8", errors="replace")

        ok = (out_java == out_jvm) and (java_proc.returncode == jvm_proc.returncode)
        if not ok:
            falhas += 1

        imprimir_tabela_lado_a_lado(
            nome_teste=nome,
            status="OK" if ok else "FALHOU",
            rc_java=java_proc.returncode,
            rc_jvm=jvm_proc.returncode,
            linhas_java=out_java.splitlines(),
            linhas_jvm=out_jvm.splitlines(),
            stderr_jvm=err_jvm,
        )

    print(f"\nResumo: {len(nomes) - falhas}/{len(nomes)} iguais ao Java real.")
    return 1 if falhas else 0


if __name__ == "__main__":
    sys.exit(main())
'''
"""Compara a saida do interpretador com a do Java real.

Uso (dentro da pasta TESTES):  python rodar_testes.py [caminho_do_interpretador]
Padrao: ../main.exe. Precisa de javac e java no PATH.
"""
import glob
import os
import shutil
import subprocess
import sys

aqui = os.path.dirname(os.path.abspath(__file__))
interpretador = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(aqui, '..', 'JVM.exe'))
saida = os.path.join(aqui, 'build')
shutil.rmtree(saida, ignore_errors=True)
os.makedirs(saida)

fontes = glob.glob(os.path.join(aqui, '*.java')) + glob.glob(os.path.join(aqui, 'TA*.java'))
subprocess.run(['javac', '-encoding', 'utf-8', '-nowarn', '-d', saida] + fontes, check=True)

nomes = sorted(os.path.basename(f)[:-5] for f in fontes)
falhas = 0
for nome in nomes:
    java = subprocess.run(['java', '-Dfile.encoding=UTF-8', '-Dstdout.encoding=UTF-8', '-cp', '.', nome],
                          cwd=saida, capture_output=True, timeout=60)
    jvm = subprocess.run([interpretador, '--limpo', nome + '.class'], cwd=saida, capture_output=True, timeout=120)
    ok = (java.stdout.replace(b'\r\n', b'\n') == jvm.stdout.replace(b'\r\n', b'\n')
          and java.returncode == jvm.returncode)
    falhas += not ok
    print(('OK     ' if ok else 'FALHOU ') + nome)
    if not ok:
        print(jvm.stderr.decode('utf-8', 'replace')[:500])

print(f'{len(nomes) - falhas}/{len(nomes)} iguais ao Java real')
sys.exit(1 if falhas else 0)'''

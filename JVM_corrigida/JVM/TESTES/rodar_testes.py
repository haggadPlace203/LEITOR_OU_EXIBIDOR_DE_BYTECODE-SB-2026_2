#!/usr/bin/env python3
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
interpretador = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(aqui, '..', 'main.exe'))
saida = os.path.join(aqui, 'build')
shutil.rmtree(saida, ignore_errors=True)
os.makedirs(saida)

fontes = glob.glob(os.path.join(aqui, '*.java')) + glob.glob(os.path.join(aqui, '..', 'TA*.java'))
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
sys.exit(1 if falhas else 0)

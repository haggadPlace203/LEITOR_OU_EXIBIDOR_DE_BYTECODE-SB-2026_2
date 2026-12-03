@echo off
title Suite de Testes - JVM-V2 vs Java Oficial

set "PASTA_TESTES=D:\Downloads\exemplos"

echo ============================================================================
echo [1/2] COMPILANDO A JVM (Gerando main.exe em %PASTA_TESTES%)...
echo ============================================================================
:: COLE AQUI O SEU COMANDO DE COMPILACAO QUE JA FUNCIONOU:
g++ -std=c++17 D:\Downloads\LEITOR_EXIBIDOR_BYTECODE\JVM-V2\*.cpp -o "%PASTA_TESTES%\main.exe"
if %errorlevel% neq 0 (
    echo [ERRO] Falha ao compilar o main.exe!
    pause
    exit /b 1
)
echo Compilacao concluida com sucesso!

echo.
echo ============================================================================
echo [2/2] EXECUTANDO JAVA E MAIN.EXE SIMULTANEAMENTE...
echo ============================================================================
echo.

cd /d "%PASTA_TESTES%"
powershell -NoProfile -ExecutionPolicy Bypass -File ".\avaliar.ps1"

echo.
pause

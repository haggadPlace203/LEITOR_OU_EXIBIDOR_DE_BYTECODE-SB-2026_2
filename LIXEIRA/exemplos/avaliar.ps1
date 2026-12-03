$classes = Get-ChildItem -Path '*.class' | Where-Object { $_.Name -notmatch '\$' }
$relatorio = @()
$falhas = @()

function Resumir-Texto($txt, $max = 38) {
    if ($txt.Length -gt $max) {
        return $txt.Substring(0, $max - 3) + "..."
    }
    return $txt
}

foreach ($file in $classes) {
    $nome = $file.BaseName

    # Executa 'java' e 'main.exe' simultaneamente
    $jobJava = Start-Job -ScriptBlock { param($dir, $n) Set-Location $dir; & java $n 2>&1 | Out-String } -ArgumentList $PWD.Path, $nome
    $jobMain = Start-Job -ScriptBlock { param($dir, $n) Set-Location $dir; $n | & .\main.exe 2>&1 | Out-String } -ArgumentList $PWD.Path, $nome

    $null = Wait-Job -Job $jobJava, $jobMain -Timeout 4
    $outJava = (Receive-Job -Job $jobJava).Trim()
    $outMain = (Receive-Job -Job $jobMain).Trim()
    Remove-Job -Job $jobJava, $jobMain -Force

    # Limpa ruido de excecoes do PowerShell
    $cleanJava = (($outJava -split '\r?\n') | Where-Object { $_ -ne '' -and $_ -notmatch 'CategoryInfo|FullyQualifiedErrorId|^\s*\+|^\s*at ' }) -join ' | '
    $cleanJava = $cleanJava -replace '^java\s*:\s*', ''

    $linesMain = ($outMain -split '\r?\n') | Where-Object { $_ -ne $nome -and $_ -ne '' } | ForEach-Object { $_ -replace '^System\.out => ', '' }
    $cleanMain = ($linesMain -join ' | ')

    # Classifica casos especiais (sem main ou magic number invalido como cafebabe.class)
    if ($cleanJava -match 'Main method not found|metodo main|m.todo main') {
        $status = 'IGNORADO (Sem main)'
        $exibeJava = '-'
        $exibeMain = '-'
    } elseif ($cleanJava -match 'ClassFormatError|magic value') {
        $status = 'TESTE DE ERRO (Magic)'
        $exibeJava = 'ClassFormatError'
        $exibeMain = Resumir-Texto $cleanMain
    } elseif ($cleanJava -eq $cleanMain -and $cleanJava -ne '') {
        $status = 'PASSOU'
        $exibeJava = Resumir-Texto $cleanJava
        $exibeMain = Resumir-Texto $cleanMain
    } else {
        $status = 'FALHOU'
        $exibeJava = Resumir-Texto $cleanJava
        $exibeMain = Resumir-Texto $cleanMain
        $falhas += [PSCustomObject]@{ Classe = $nome; Java = $cleanJava; Main = $cleanMain }
    }

    $relatorio += [PSCustomObject]@{
        'Classe'          = $nome
        'Saida Java'      = $exibeJava
        'Saida Minha JVM' = $exibeMain
        'Status'          = $status
    }
}

$relatorio | Format-Table -AutoSize

Write-Host '============================================================================'
Write-Host 'DIAGNOSTICO DETALHADO DAS FALHAS:'
Write-Host '============================================================================'

if ($falhas.Count -eq 0) {
    Write-Host '[100% SUCESSO] Todos os testes executaveis bateram com o Java!' -ForegroundColor Green
} else {
    foreach ($f in $falhas) {
        Write-Host "`n[FALHA] $($f.Classe).class" -ForegroundColor Red
        Write-Host "  Java Oficial : $(Resumir-Texto $f.Java 90)" -ForegroundColor Gray
        Write-Host "  Minha JVM    : $(Resumir-Texto $f.Main 90)" -ForegroundColor Cyan

        if ($f.Main -match 'referencia de array invalida|aaload|multianewarray') {
            Write-Host '  -> Diagnostico: Bug em arrays/matrizes (multianewarray ou ponteiro na Heap).' -ForegroundColor Yellow
        } elseif ($f.Main -match 'opcode|instrucao|nao implementad') {
            Write-Host '  -> Diagnostico: Opcode ainda nao implementado no interpretador.' -ForegroundColor Yellow
        } elseif ($f.Main -match 'NullPointer|null') {
            Write-Host '  -> Diagnostico: Referencia nula em chamada de metodo ou acesso a atributo.' -ForegroundColor Yellow
        } elseif ($f.Main -eq '') {
            Write-Host '  -> Diagnostico: Crash silencioso (SegFault), estouro de pilha ou loop infinito.' -ForegroundColor Yellow
        } else {
            Write-Host '  -> Diagnostico: Divergencia de calculo, ordem de pilha, cast ou instrucao de desvio.' -ForegroundColor Yellow
        }
    }
}

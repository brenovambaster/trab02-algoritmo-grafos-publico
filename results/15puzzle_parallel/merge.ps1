# merge.ps1 — consolida as saidas paralelas em um unico arquivo.
#
# Concatena out/out_NN_<algoritmo>_<heuristica>.txt (da combinacao escolhida) na
# ordem dos pedacos e grava o resultado final em UTF-8. Rode somente apos TODAS
# as janelas de run_parallel.ps1 (da MESMA combinacao) terminarem.
#
# Uso:
#   .\merge.ps1                                       # idastar + linear (padrao)
#   .\merge.ps1 -Algorithm astar -Heuristic manhattan
#   .\merge.ps1 -Output ..\15puzzle_results.txt       # destino customizado

param(
    [string]$Algorithm = "idastar",
    [string]$Heuristic = "linear",
    [string]$Output
)

$ErrorActionPreference = "Stop"

$suffix = "{0}_{1}" -f $Algorithm.ToLower(), $Heuristic.ToLower()
if (-not $Output) {
    $Output = Join-Path $PSScriptRoot ("15puzzle_full_results_{0}.txt" -f $suffix)
}

$outDir = Join-Path $PSScriptRoot "out"
$files  = Get-ChildItem -Path $outDir -Filter ("out_*_{0}.txt" -f $suffix) -ErrorAction SilentlyContinue |
    Sort-Object Name
if (-not $files -or $files.Count -eq 0) {
    throw "Nenhum out_*_$suffix.txt em $outDir. Rode run_parallel.ps1 -Algorithm $Algorithm -Heuristic $Heuristic e aguarde as janelas terminarem."
}

$content = foreach ($f in $files) {
    Get-Content -LiteralPath $f.FullName
}
Set-Content -LiteralPath $Output -Value $content -Encoding utf8

Write-Host ("Merge de {0} arquivos ($Algorithm + $Heuristic) -> {1}" -f $files.Count, $Output)
$files | ForEach-Object { Write-Host ("  + {0}" -f $_.Name) }

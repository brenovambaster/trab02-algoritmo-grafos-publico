# run_parallel.ps1 — resolve os pedacos do 15-puzzle em janelas paralelas.
#
# Abre uma janela do PowerShell por pedaco (chunks/chunk_*.txt). Cada janela
# roda o puzzle_solver com o --id-offset correto, de modo que as saidas
# mantenham a numeracao global das instancias (#1..#100). A saida de cada
# pedaco vai para out/out_NN_<algoritmo>_<heuristica>.txt (e tambem aparece na
# janela, via Tee-Object) — o nome ja diz qual combinacao gerou o arquivo.
#
# IMPORTANTE: use o MESMO -ChunkSize aqui e no split_15.ps1 (padrao 5). Com 5,
# sao 20 janelas de 5 instancias — granularidade fina distribui melhor os casos
# dificeis pelos nucleos. Aumente o -ChunkSize se quiser menos janelas.
#
# Pre-requisitos:
#   1. Compilar:  ..\..\build.bat   (gera puzzle_solver.exe na raiz)
#   2. Dividir :  .\split_15.ps1     (gera chunks/chunk_*.txt)
#
# Uso:
#   .\run_parallel.ps1                       # IDA* + Linear Conflict, sem timeout
#   .\run_parallel.ps1 -Heuristic manhattan  # troca a heuristica
#   .\run_parallel.ps1 -Timeout 120000       # 2 min por instancia
#   .\run_parallel.ps1 -ChunkSize 10         # pedacos maiores (menos janelas)
#   .\run_parallel.ps1 -KeepOpen:$false      # fecha cada janela ao terminar

param(
    [int]$ChunkSize    = 5,
    [string]$Algorithm = "idastar",
    [string]$Heuristic = "linear",
    [string]$Timeout   = "0",
    [switch]$KeepOpen  = $true
)

$ErrorActionPreference = "Stop"

$root   = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot "..\..")).Path
$exe    = Join-Path $root "puzzle_solver.exe"
$chunks = Join-Path $PSScriptRoot "chunks"
$outDir = Join-Path $PSScriptRoot "out"

if (-not (Test-Path -LiteralPath $exe))    { throw "Executavel nao encontrado: $exe  (compile com build.bat)" }
if (-not (Test-Path -LiteralPath $chunks)) { throw "Pasta chunks/ ausente. Rode split_15.ps1 primeiro." }
New-Item -ItemType Directory -Force -Path $outDir | Out-Null

$chunkFiles = Get-ChildItem -Path $chunks -Filter "chunk_*.txt" | Sort-Object Name
if ($chunkFiles.Count -eq 0) { throw "Nenhum chunk_*.txt em $chunks. Rode split_15.ps1." }

# Sufixo descritivo (algoritmo + heuristica) usado nos nomes de saida.
$suffix = "{0}_{1}" -f $Algorithm.ToLower(), $Heuristic.ToLower()

# Remove as saidas anteriores DESTA MESMA combinacao (algoritmo+heuristica) para
# nao deixar restos de uma corrida com mais pedacos. As saidas de OUTRAS
# combinacoes ficam intactas em out/ e sao consolidadas pelo seu proprio
# merge.ps1 -Algorithm ... -Heuristic ...
Get-ChildItem -Path $outDir -Filter ("out_*_{0}.txt" -f $suffix) -ErrorAction SilentlyContinue |
    Remove-Item -Force

$k = 0
foreach ($cf in $chunkFiles) {
    $offset = $k * $ChunkSize
    $idx    = '{0:D2}' -f ($k + 1)
    $out    = Join-Path $outDir ("out_{0}_{1}.txt" -f $idx, $suffix)
    $lo     = $offset + 1
    $hi     = $offset + $ChunkSize
    $title  = "15puzzle chunk $idx  ($Algorithm/$Heuristic, instancias $lo-$hi)"

    # Comando executado dentro de cada janela nova.
    $cmd = @"
`$Host.UI.RawUI.WindowTitle = '$title'
Write-Host '== chunk $idx : instancias $lo-$hi (offset $offset) | $Algorithm + $Heuristic ==' -ForegroundColor Cyan
& '$exe' '$($cf.FullName)' 4 --algorithm $Algorithm --heuristic $Heuristic --timeout $Timeout --id-offset $offset | Tee-Object -FilePath '$out'
Write-Host ''
Write-Host '== chunk $idx concluido -> $out ==' -ForegroundColor Green
"@

    $psArgs = @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-Command', $cmd)
    if ($KeepOpen) { $psArgs = @('-NoExit') + $psArgs }

    Start-Process -FilePath "powershell.exe" -ArgumentList $psArgs
    Write-Host ("Janela disparada: chunk {0}  (instancias {1}-{2})  -> {3}" -f $idx, $lo, $hi, $out)
    $k++
}

Write-Host ""
Write-Host "$($chunkFiles.Count) janelas em execucao ($Algorithm + $Heuristic). Saidas em: $outDir"
Write-Host "Ao terminarem todas, consolide com:  .\merge.ps1 -Algorithm $Algorithm -Heuristic $Heuristic"

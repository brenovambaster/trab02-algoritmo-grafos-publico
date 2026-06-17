# split_15.ps1 — divide o arquivo de instancias do 15-puzzle em pedacos iguais.
#
# Le instances/15puzzle_instances.txt (100 instancias, 1 por linha) e escreve
# chunks/chunk_01.txt .. chunk_NN.txt, cada um com -ChunkSize linhas. Linhas
# vazias e comentarios (#) sao ignorados, espelhando o loader em C++.
#
# IMPORTANTE: use o MESMO -ChunkSize aqui e no run_parallel.ps1, senao os
# --id-offset das janelas ficam errados.
#
# Uso:
#   .\split_15.ps1                 # 20 pedacos de 5 (padrao)
#   .\split_15.ps1 -ChunkSize 10   # 10 pedacos de 10
#   .\split_15.ps1 -ChunkSize 20   # 5 pedacos de 20

param(
    [int]$ChunkSize = 5,
    [string]$Source = (Join-Path $PSScriptRoot "..\..\instances\15puzzle_instances.txt")
)

$ErrorActionPreference = "Stop"

$Source = (Resolve-Path -LiteralPath $Source).Path
$chunksDir = Join-Path $PSScriptRoot "chunks"
New-Item -ItemType Directory -Force -Path $chunksDir | Out-Null

# So linhas com conteudo de instancia (ignora vazias e comentarios).
$lines = Get-Content -LiteralPath $Source |
    Where-Object { $_.Trim() -ne "" -and -not $_.TrimStart().StartsWith("#") }

$total  = $lines.Count
$nChunk = [math]::Ceiling($total / $ChunkSize)
Write-Host "Origem : $Source"
Write-Host "Total  : $total instancias -> $nChunk pedacos de $ChunkSize"

# Limpa chunks antigos antes de regerar (evita restos de uma divisao anterior).
Get-ChildItem -Path $chunksDir -Filter "chunk_*.txt" -ErrorAction SilentlyContinue |
    Remove-Item -Force

for ($k = 0; $k -lt $nChunk; $k++) {
    $start = $k * $ChunkSize
    $slice = $lines | Select-Object -Skip $start -First $ChunkSize
    $idx   = '{0:D2}' -f ($k + 1)
    $path  = Join-Path $chunksDir "chunk_$idx.txt"
    Set-Content -LiteralPath $path -Value $slice -Encoding ascii
    Write-Host ("  chunk_{0}.txt  -> instancias {1}-{2}  ({3} linhas)" -f `
        $idx, ($start + 1), ($start + $slice.Count), $slice.Count)
}

Write-Host "OK. Pedacos em: $chunksDir"

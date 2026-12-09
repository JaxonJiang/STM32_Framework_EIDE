# Clean generated EIDE build files; never delete source or project configuration.
[CmdletBinding(SupportsShouldProcess = $true, ConfirmImpact = 'Low')]
param()

$ErrorActionPreference = 'Stop'
$projectRoot = [IO.Path]::GetFullPath($PSScriptRoot)
$rootPrefix = $projectRoot.TrimEnd([IO.Path]::DirectorySeparatorChar) + [IO.Path]::DirectorySeparatorChar

function Assert-LocalPath {
    param([string]$Path)
    $absolute = [IO.Path]::GetFullPath($Path)
    if (-not $absolute.StartsWith($rootPrefix, [StringComparison]::OrdinalIgnoreCase)) {
        throw "Refusing a path outside this project: $absolute"
    }
    # Reject junctions/symlinks in the complete path before inspecting or deleting it.
    $current = $absolute
    while ($true) {
        $entry = Get-Item -LiteralPath $current -Force -ErrorAction SilentlyContinue
        if (($null -ne $entry) -and (($entry.Attributes -band [IO.FileAttributes]::ReparsePoint) -ne 0)) {
            throw "Refusing a junction or symbolic link: $current"
        }
        if ($current.Equals($projectRoot, [StringComparison]::OrdinalIgnoreCase)) { break }
        $current = [IO.Path]::GetDirectoryName($current)
    }
}

# These markers keep a copied script from cleaning an unrelated directory.
foreach ($marker in @('Core/main.c', '.eide/eide.yml', '.gitignore')) {
    $markerPath = Join-Path $projectRoot $marker
    Assert-LocalPath $markerPath
    if (-not (Test-Path -LiteralPath $markerPath -PathType Leaf)) {
        throw "Not an EIDE framework project: missing $marker"
    }
}

$targets = @()
foreach ($relative in @('build', '.cache', '.vscode/ipch')) {
    $candidate = Join-Path $projectRoot $relative
    Assert-LocalPath $candidate
    if (Test-Path -LiteralPath $candidate) { $targets += $candidate }
}
$eideDirectory = Join-Path $projectRoot '.eide'
Assert-LocalPath $eideDirectory
$targets += @(Get-ChildItem -LiteralPath $eideDirectory -Force -File -Filter '*.log' |
    ForEach-Object { $_.FullName })

# Validate every target and descendant before the first deletion. Never follow links.
foreach ($target in $targets) {
    $pending = New-Object 'System.Collections.Generic.Stack[string]'
    $pending.Push($target)
    while ($pending.Count -gt 0) {
        $current = $pending.Pop()
        Assert-LocalPath $current
        $entry = Get-Item -LiteralPath $current -Force
        if ($entry.PSIsContainer) {
            foreach ($child in Get-ChildItem -LiteralPath $current -Force) {
                $pending.Push($child.FullName)
            }
        }
    }
}

Write-Host "Project: $projectRoot"
$removed = 0
foreach ($target in $targets) {
    if ($PSCmdlet.ShouldProcess($target, 'Remove generated files')) {
        Remove-Item -LiteralPath $target -Recurse -Force -ErrorAction Stop
        Write-Host "Removed: $($target.Substring($rootPrefix.Length))"
        $removed++
    }
}
if ($WhatIfPreference) {
    Write-Host "Preview complete. $($targets.Count) cleanup targets; no files deleted."
} else {
    Write-Host "Cleanup complete. $removed targets removed. Source and project configuration preserved."
}

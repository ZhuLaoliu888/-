# convert_to_utf8.ps1
# Backup each file as .bak then rewrite in UTF-8
$extensions = @('*.cpp','*.c','*.h','*.hpp','*.hh','*.hxx')
$files = Get-ChildItem -Path . -Recurse -Include $extensions -File
foreach ($f in $files) {
    try {
        $full = $f.FullName
        $bak = "$full.bak"
        if (-not (Test-Path $bak)) { Copy-Item -Path $full -Destination $bak -Force }
        $content = Get-Content -Raw -Encoding Default -Path $full
        Set-Content -Path $full -Value $content -Encoding UTF8
        Write-Host "Converted: $full"
    } catch {
        Write-Host "Failed: $($f.FullName) -> $($_.Exception.Message)" -ForegroundColor Red
    }
}
Write-Host "Conversion complete."
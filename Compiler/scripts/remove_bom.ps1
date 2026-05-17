$files = Get-ChildItem -Path 'e:\Compiler\testcases' -Filter '*.txt' -Recurse
foreach ($f in $files) {
  $p = $f.FullName
  $b = [System.IO.File]::ReadAllBytes($p)
  if ($b.Length -ge 3 -and $b[0] -eq 0xEF -and $b[1] -eq 0xBB -and $b[2] -eq 0xBF) {
    $new = $b[3..($b.Length-1)]
    [System.IO.File]::WriteAllBytes($p,$new)
    Write-Host "Removed BOM: $p"
  } else {
    Write-Host "No BOM: $p"
  }
}

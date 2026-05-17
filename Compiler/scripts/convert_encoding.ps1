$files = Get-ChildItem -Path 'e:\Compiler' -Include '*.cpp','*.h','*.hpp','*.c','*.txt','*.md' -Recurse
foreach ($f in $files) {
  $p = $f.FullName
  try {
    $b = [System.IO.File]::ReadAllBytes($p)
    $s = [System.Text.Encoding]::Default.GetString($b)
    [System.IO.File]::WriteAllText($p, $s, [System.Text.Encoding]::UTF8)
    Write-Host "Converted: $p"
  } catch {
    Write-Host "Failed: $p"
  }
}

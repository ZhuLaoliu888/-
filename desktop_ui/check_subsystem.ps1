$path = 'E:\Compiler\desktop_ui\build\Release\compiler_ui.exe'
$bytes = [System.IO.File]::ReadAllBytes($path)
$e = [System.BitConverter]::ToInt32($bytes,0x3c)
$subsystem = [System.BitConverter]::ToInt16($bytes,$e+0x5c)
Write-Output $subsystem

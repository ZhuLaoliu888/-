# Compiler Build and Run Script for PowerShell
# 编译器构建脚本（PowerShell版本）

param(
    [Parameter(Position=0)]
    [string]$Command = "help",
    
    [Parameter(Position=1, ValueFromRemainingArguments=$true)]
    [string[]]$Arguments
)

# 颜色定义
$ColorSuccess = "Green"
$ColorError = "Red"
$ColorInfo = "Cyan"
$ColorWarning = "Yellow"

function Show-Help {
    Write-Host ""
    Write-Host "Compiler Build System - Available Commands" -ForegroundColor $ColorInfo
    Write-Host "==========================================" -ForegroundColor $ColorInfo
    Write-Host ""
    Write-Host "Usage: .\compile.ps1 <command> [options]"
    Write-Host ""
    Write-Host "Commands:"
    Write-Host "  build              Build the compiler"
    Write-Host "  clean              Clean build artifacts"
    Write-Host "  test               Run unit tests"
    Write-Host "  run <file>         Compile and run a source file"
    Write-Host "  help               Show this help message"
    Write-Host ""
    Write-Host "Examples:"
    Write-Host "  .\compile.ps1 build"
    Write-Host "  .\compile.ps1 test"
    Write-Host "  .\compile.ps1 run testcases\test_var_decl.txt"
    Write-Host "  .\compile.ps1 run testcases\test_var_decl.txt --tokens --quads"
    Write-Host ""
}

function Build-Project {
    Write-Host ""
    Write-Host "Building compiler..." -ForegroundColor $ColorInfo
    Write-Host "=====================" -ForegroundColor $ColorInfo
    Write-Host ""
    
    # Create build directory if it doesn't exist
    if (-not (Test-Path "build")) {
        Write-Host "Creating build directory..." -ForegroundColor $ColorInfo
        New-Item -ItemType Directory -Path "build" | Out-Null
    }
    
    # Try building with CMake
    if (Test-Path "CMakeLists.txt") {
        Write-Host "Using CMake to build..." -ForegroundColor $ColorInfo
        
        Push-Location build
        
        # Run CMake
        cmake .. -DCMAKE_CXX_STANDARD=17
        if ($LASTEXITCODE -ne 0) {
            Write-Host "CMake configuration failed" -ForegroundColor $ColorError
            Pop-Location
            exit 1
        }
        
        # Build
        cmake --build . --config Release
        if ($LASTEXITCODE -ne 0) {
            Write-Host "Build failed" -ForegroundColor $ColorError
            Pop-Location
            exit 1
        }
        
        Pop-Location
        
        Write-Host ""
        Write-Host "Build successful!" -ForegroundColor $ColorSuccess
        
        # Find executable
        $exe = Get-Item -Path "build\Release\compiler.exe" -ErrorAction SilentlyContinue
        if (-not $exe) {
            $exe = Get-Item -Path "build\compiler.exe" -ErrorAction SilentlyContinue
        }
        if ($exe) {
            Write-Host "Executable: $($exe.FullName)" -ForegroundColor $ColorSuccess
        }
    }
    else {
        # Fallback to g++
        Write-Host "CMakeLists.txt not found, attempting g++ build..." -ForegroundColor $ColorWarning
        
        $sourceFiles = Get-ChildItem -Path "*.cpp" -Name | ForEach-Object { "`"$_`"" }
        $command = "g++ -std=c++17 -Wall -o compiler.exe $($sourceFiles -join ' ')"
        
        Invoke-Expression $command
        
        if ($LASTEXITCODE -ne 0) {
            Write-Host "Build failed" -ForegroundColor $ColorError
            exit 1
        }
        
        Write-Host "Build successful!" -ForegroundColor $ColorSuccess
        Write-Host "Executable: compiler.exe" -ForegroundColor $ColorSuccess
    }
    
    Write-Host ""
}

function Clean-Project {
    Write-Host ""
    Write-Host "Cleaning build artifacts..." -ForegroundColor $ColorInfo
    Write-Host "============================" -ForegroundColor $ColorInfo
    Write-Host ""
    
    if (Test-Path "build") {
        Write-Host "Removing build directory..." -ForegroundColor $ColorInfo
        Remove-Item -Recurse -Force -Path "build"
    }
    
    $exeFiles = Get-ChildItem -Path "*.exe" -ErrorAction SilentlyContinue
    if ($exeFiles) {
        Write-Host "Removing executable files..." -ForegroundColor $ColorInfo
        Remove-Item -Force -Path "*.exe"
    }
    
    $objFiles = Get-ChildItem -Path "*.o" -ErrorAction SilentlyContinue
    if ($objFiles) {
        Write-Host "Removing object files..." -ForegroundColor $ColorInfo
        Remove-Item -Force -Path "*.o"
    }
    
    Write-Host "Clean complete!" -ForegroundColor $ColorSuccess
    Write-Host ""
}

function Run-Tests {
    Write-Host ""
    Write-Host "Running unit tests..." -ForegroundColor $ColorInfo
    Write-Host "=====================" -ForegroundColor $ColorInfo
    Write-Host ""
    
    $compilerExe = $null
    
    if (Test-Path "build\Release\compiler.exe") {
        $compilerExe = "build\Release\compiler.exe"
    }
    elseif (Test-Path "build\compiler.exe") {
        $compilerExe = "build\compiler.exe"
    }
    elseif (Test-Path "compiler.exe") {
        $compilerExe = "compiler.exe"
    }
    
    if (-not $compilerExe) {
        Write-Host "Compiler not found. Please build first: .\compile.ps1 build" -ForegroundColor $ColorError
        exit 1
    }
    
    & $compilerExe --test
    
    Write-Host ""
}

function Run-Compiler {
    param(
        [string]$InputFile,
        [string[]]$Options
    )
    
    if (-not (Test-Path $InputFile)) {
        Write-Host "Error: Input file not found: $InputFile" -ForegroundColor $ColorError
        exit 1
    }
    
    $compilerExe = $null
    
    if (Test-Path "build\Release\compiler.exe") {
        $compilerExe = "build\Release\compiler.exe"
    }
    elseif (Test-Path "build\compiler.exe") {
        $compilerExe = "build\compiler.exe"
    }
    elseif (Test-Path "compiler.exe") {
        $compilerExe = "compiler.exe"
    }
    
    if (-not $compilerExe) {
        Write-Host "Compiler not found. Please build first: .\compile.ps1 build" -ForegroundColor $ColorError
        exit 1
    }
    
    Write-Host ""
    Write-Host "Running compiler..." -ForegroundColor $ColorInfo
    Write-Host "==================" -ForegroundColor $ColorInfo
    Write-Host "Input file: $InputFile" -ForegroundColor $ColorInfo
    
    if ($Options.Count -gt 0) {
        Write-Host "Options: $($Options -join ' ')" -ForegroundColor $ColorInfo
    }
    
    Write-Host ""
    
    & $compilerExe $Options $InputFile
    
    Write-Host ""
}

# Main switch
switch ($Command.ToLower()) {
    "build" {
        Build-Project
    }
    "clean" {
        Clean-Project
    }
    "test" {
        Run-Tests
    }
    "run" {
        if ($Arguments.Count -eq 0) {
            Write-Host "Error: Missing input file for 'run' command" -ForegroundColor $ColorError
            Write-Host "Usage: .\compile.ps1 run <input_file> [options]"
            exit 1
        }
        
        $inputFile = $Arguments[0]
        $options = @()
        
        if ($Arguments.Count -gt 1) {
            $options = $Arguments[1..($Arguments.Count-1)]
        }
        
        Run-Compiler -InputFile $inputFile -Options $options
    }
    "help" {
        Show-Help
    }
    default {
        Write-Host "Unknown command: $Command" -ForegroundColor $ColorError
        Write-Host "Use '.\compile.ps1 help' for available commands" -ForegroundColor $ColorError
        exit 1
    }
}

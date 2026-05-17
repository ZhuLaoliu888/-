@echo off
REM Compiler Build and Run Script for Windows
REM 编译器构建脚本

setlocal enabledelayedexpansion

REM 检查命令行参数
if "%1"=="" (
    call :show_help
    exit /b 0
)

if /i "%1"=="build" (
    call :build_project
) else if /i "%1"=="clean" (
    call :clean_project
) else if /i "%1"=="test" (
    call :run_tests
) else if /i "%1"=="run" (
    if "%2"=="" (
        echo Error: Missing input file for 'run' command
        echo Usage: compile.bat run ^<input_file^>
        exit /b 1
    )
    call :run_compiler "%2" %3 %4 %5
) else if /i "%1"=="help" (
    call :show_help
) else (
    echo Unknown command: %1
    echo Use 'compile.bat help' for available commands
    exit /b 1
)

exit /b 0

:show_help
echo.
echo Compiler Build System - Available Commands
echo ==========================================
echo.
echo Usage: compile.bat ^<command^> [options]
echo.
echo Commands:
echo   build              Build the compiler
echo   clean              Clean build artifacts
echo   test               Run unit tests
echo   run ^<file^>        Compile and run a source file
echo   help               Show this help message
echo.
echo Examples:
echo   compile.bat build
echo   compile.bat test
echo   compile.bat run testcases\test_var_decl.txt
echo   compile.bat run testcases\test_var_decl.txt --tokens --quads
echo.
goto :eof

:build_project
echo.
echo Building compiler...
echo =====================
echo.

REM Check if build directory exists
if not exist build (
    echo Creating build directory...
    mkdir build
)

REM Build using CMake
if exist CMakeLists.txt (
    echo Using CMake to build...
    cd build
    cmake .. -DCMAKE_CXX_STANDARD=17
    if errorlevel 1 (
        echo CMake configuration failed
        cd ..
        exit /b 1
    )
    
    cmake --build . --config Release
    if errorlevel 1 (
        echo Build failed
        cd ..
        exit /b 1
    )
    
    cd ..
    echo.
    echo Build successful!
    echo Executable: build\Release\compiler.exe (or build\compiler.exe)
) else (
    REM Fallback to g++ if no CMakeLists.txt
    echo CMakeLists.txt not found, attempting g++ build...
    g++ -std=c++17 -Wall -o compiler.exe *.cpp
    if errorlevel 1 (
        echo Build failed
        exit /b 1
    )
    echo Build successful!
    echo Executable: compiler.exe
)

echo.
goto :eof

:clean_project
echo.
echo Cleaning build artifacts...
echo ============================
echo.

if exist build (
    echo Removing build directory...
    rmdir /s /q build
)

if exist compiler.exe (
    echo Removing compiler.exe...
    del compiler.exe
)

if exist *.o (
    echo Removing object files...
    del *.o
)

echo Clean complete!
echo.
goto :eof

:run_tests
echo.
echo Running unit tests...
echo ======================
echo.

if exist build\Release\compiler.exe (
    build\Release\compiler.exe --test
) else if exist build\compiler.exe (
    build\compiler.exe --test
) else if exist compiler.exe (
    compiler.exe --test
) else (
    echo Compiler not found. Please build first: compile.bat build
    exit /b 1
)

echo.
goto :eof

:run_compiler
setlocal
set input_file=%~1
set args=%~2 %~3 %~4 %~5

if not exist "%input_file%" (
    echo Error: Input file not found: %input_file%
    exit /b 1
)

set compiler_exe=
if exist build\Release\compiler.exe (
    set compiler_exe=build\Release\compiler.exe
) else if exist build\compiler.exe (
    set compiler_exe=build\compiler.exe
) else if exist compiler.exe (
    set compiler_exe=compiler.exe
) else (
    echo Compiler not found. Please build first: compile.bat build
    exit /b 1
)

echo.
echo Running compiler...
echo ====================
echo Input file: %input_file%
echo Options: %args%
echo.

%compiler_exe% %args% "%input_file%"

echo.
endlocal
goto :eof

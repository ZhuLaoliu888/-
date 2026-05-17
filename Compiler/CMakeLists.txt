cmake_minimum_required(VERSION 3.10)
project(SimpleGrammarCompiler)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 婧愭枃浠?
set(SOURCES
    main.cpp
    Global.h
    SymTable.h
    SymTable.cpp
    Scanner.h
    Scanner.cpp
    Parser.h
    Parser.cpp
    Semantic.h
    Semantic.cpp
    Optimizer.h
    Optimizer.cpp
    CodeGen.h
    CodeGen.cpp
    Grammar.h
    Grammar.cpp
    Test.h
    Test.cpp
    UI.h
    UI.cpp
)

# 鍒涘缓鍙墽琛屾枃浠?
add_executable(compiler ${SOURCES})

# 缂栬瘧閫夐」
if(MSVC)
    target_compile_options(compiler PRIVATE /W4)
else()
    target_compile_options(compiler PRIVATE -Wall -Wextra -Wpedantic)
endif()

# 鍖呭惈鐩綍
target_include_directories(compiler PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# 杈撳嚭鐩綍
set_target_properties(compiler PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

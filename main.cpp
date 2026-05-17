#/*
运行与编译说明：

PowerShell（推荐，在 VS Code PowerShell 终端中执行）：
Set-Location -Path 'E:\Compiler'
cmake -S . -B build -DCMAKE_CXX_STANDARD=17
cmake --build build --config Release --target compiler
.\build\bin\Release\compiler.exe testcases\test_var_decl.txt

将 stdout/stderr 保存到文件（PowerShell 重定向）：
.\build\bin\Release\compiler.exe testcases\test_var_decl.txt *> run_out.txt

如果使用 cmd.exe（等价）:
cd /d E:\Compiler
cmake -S . -B build -DCMAKE_CXX_STANDARD=17
cmake --build build --config Release --target compiler
build\bin\Release\compiler.exe testcases\test_var_decl.txt

说明：如果要我现在执行其中一条，请回复“运行 第1条/第2条/第3条”。
*/
#include <iostream>
#include <string>
#include <vector>
#include "Global.h"
#include "SymTable.h"
#include "Scanner.h"
#include "Parser.h"
#include "Semantic.h"
#include "Optimizer.h"
#include "CodeGen.h"
#include "Test.h"
#include "Grammar.h"

void printUsage(const char* programName) {
    std::cout << "Usage: " << programName << " [options] <source_file>" << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -h, --help              Show this help message" << std::endl;
    std::cout << "  -O0, -O1, -O2          Optimization level (default: O1)" << std::endl;
    std::cout << "  -S                      Output assembly only" << std::endl;
    std::cout << "  -o <output>             Output file name" << std::endl;
    std::cout << "  --tokens                Show token stream" << std::endl;
    std::cout << "  --quads                 Show quadruples" << std::endl;
    std::cout << "  --optimized             Show optimized quadruples" << std::endl;
    std::cout << "  --code                  Show generated code" << std::endl;
    std::cout << "  --first                 Show FIRST sets" << std::endl;
    std::cout << "  --follow                Show FOLLOW sets" << std::endl;
    std::cout << "  --select                Show SELECT sets" << std::endl;
    std::cout << "  --ll1                  Build and show LL(1) parse table" << std::endl;
    std::cout << "  --slr                  Build and show SLR item sets" << std::endl;
    std::cout << "  --symtable             Show symbol table" << std::endl;
    std::cout << "  --basicblocks          Show basic block partitioning" << std::endl;
    std::cout << "  --live                 Show live variable info (per basic block)" << std::endl;
    std::cout << "  --insts                Show generated target instructions" << std::endl;
    std::cout << "  --test                  Run tests" << std::endl;
    std::cout << "  --grammar               Display grammar information" << std::endl;
}

struct CompilerOptions {
    std::string sourceFile;
    std::string outputFile;
    int optimizationLevel;
    bool showTokens;
    bool showQuads;
    bool showOptimized;
    bool showCode;
    bool showFirst;
    bool showFollow;
    bool showSelect;
    bool showLL1Table;
    bool showSLR;
    bool showSymTable;
    bool showBasicBlocks;
    bool showLive;
    bool showInsts;
    bool assemblyOnly;
    bool runTests;
    bool showGrammar;
    
    CompilerOptions()
        : optimizationLevel(1), showTokens(false), showQuads(false),
                    showOptimized(false), showCode(false), assemblyOnly(false),
          runTests(false), showGrammar(false) {
                showFirst = showFollow = showSelect = false;
                showLL1Table = showSLR = false;
                showSymTable = showBasicBlocks = showLive = showInsts = false;
    }
};

bool parseCommandLine(int argc, char* argv[], CompilerOptions& options) {
    if (argc < 2) {
        printUsage(argv[0]);
        return false;
    }
    
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        
        if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return false;
        } else if (arg == "-O0") {
            options.optimizationLevel = 0;
        } else if (arg == "-O1") {
            options.optimizationLevel = 1;
        } else if (arg == "-O2") {
            options.optimizationLevel = 2;
        } else if (arg == "-S") {
            options.assemblyOnly = true;
        } else if (arg == "-o" && i + 1 < argc) {
            options.outputFile = argv[++i];
        } else if (arg == "--tokens") {
            options.showTokens = true;
        } else if (arg == "--quads") {
            options.showQuads = true;
        } else if (arg == "--first") {
            options.showFirst = true;
        } else if (arg == "--follow") {
            options.showFollow = true;
        } else if (arg == "--select") {
            options.showSelect = true;
        } else if (arg == "--ll1") {
            options.showLL1Table = true;
        } else if (arg == "--slr") {
            options.showSLR = true;
        } else if (arg == "--symtable") {
            options.showSymTable = true;
        } else if (arg == "--basicblocks") {
            options.showBasicBlocks = true;
        } else if (arg == "--live") {
            options.showLive = true;
        } else if (arg == "--insts") {
            options.showInsts = true;
        } else if (arg == "--optimized") {
            options.showOptimized = true;
        } else if (arg == "--code") {
            options.showCode = true;
        } else if (arg == "--test") {
            options.runTests = true;
        } else if (arg == "--grammar") {
            options.showGrammar = true;
        } else if (arg[0] != '-') {
            options.sourceFile = arg;
        } else {
            std::cerr << "Unknown option: " << arg << std::endl;
            return false;
        }
    }
    
    if (options.sourceFile.empty() && !options.runTests && !options.showGrammar) {
        std::cerr << "Error: Source file required" << std::endl;
        return false;
    }
    
    return true;
}

int compileFile(const std::string& sourceFile, const CompilerOptions& options) {
    std::cout << "Compiling: " << sourceFile << std::endl;
    
    try {
        // ==================== 闃舵 1: 鍒濆鍖?====================
        SymbolTable symTable;
        
        // ==================== 闃舵 2: 璇嶆硶鍒嗘瀽 ====================
        std::cout << "\n--- Lexical Analysis ---" << std::endl;
        Scanner scanner(sourceFile, symTable);
        
        std::vector<Token> tokens;
        Token token;
        while (true) {
            token = scanner.getNextToken();
            if (token.type == TOKEN_EOF) break;
            tokens.push_back(token);
        }
        
        std::cout << "Tokens read: " << tokens.size() << std::endl;
        
        if (options.showTokens) {
            std::cout << "\nToken Stream:" << std::endl;
            for (size_t i = 0; i < tokens.size() && i < 20; i++) {
                std::cout << "  [" << i << "] " << tokens[i].value << std::endl;
            }
            if (tokens.size() > 20) {
                std::cout << "  ... (" << (tokens.size() - 20) << " more)" << std::endl;
            }
        }
        
        // ==================== 闃舵 3: 鏂囨硶涓庣鍙疯〃鍒濆鍖?====================
        Grammar grammar;
        Semantic semantic(symTable);
        
        // ==================== 闃舵 4: 璇硶鍒嗘瀽 ====================
        std::cout << "\n--- Syntax Analysis ---" << std::endl;
        Scanner scanner2(sourceFile, symTable);  // 閲嶇疆鎵弿鍣?
        Parser parser(scanner2, symTable, grammar, semantic);
        
        if (!parser.parseProgram()) {
            std::cerr << "Parsing failed!" << std::endl;
            return 1;
        }
        
        std::cout << "Parsing completed successfully" << std::endl;
        
        // ==================== 闃舵 5: 涓棿浠ｇ爜鐢熸垚 ====================
        std::cout << "\n--- Intermediate Code Generation ---" << std::endl;
        
        const std::vector<Quad>& quads = semantic.getQuads();
        std::cout << "Quadruples generated: " << quads.size() << std::endl;
        
        if (options.showQuads) {
            semantic.printQuads();
        }

        // 输出基本块/活跃信息供调试
        if (options.showBasicBlocks || options.showLive) {
            ControlFlowGraph* cfg = ControlFlowGraph::buildFromQuads(quads);
            cfg->computeLiveVariables();
            if (options.showBasicBlocks) cfg->print();
            if (options.showLive) cfg->print();
            delete cfg;
        }
        
        // ==================== 闃舵 6: 浠ｇ爜浼樺寲 ====================
        std::cout << "\n--- Code Optimization (Level " << options.optimizationLevel << ") ---" << std::endl;
        Optimizer optimizer(options.optimizationLevel);
        std::vector<Quad> optimized;
        optimizer.optimize(quads, optimized);
        
        std::cout << "Optimized quadruples: " << optimized.size() << std::endl;
        
        if (options.showOptimized) {
            // 鎵撳嵃浼樺寲鍚庣殑鍥涘厓寮?
            std::cout << "\nOptimized Quadruples:" << std::endl;
            for (size_t i = 0; i < optimized.size() && i < 20; i++) {
                std::cout << "  [" << i << "]" << std::endl;
            }
            if (optimized.size() > 20) {
                std::cout << "  ... (" << (optimized.size() - 20) << " more)" << std::endl;
            }
        }

        if (options.showFirst || options.showFollow || options.showSelect || options.showLL1Table || options.showSLR) {
            // 若用户要求语法集/表，先计算并打印
            grammar.computeFirstSet();
            grammar.computeFollowSet();
            grammar.computeSelectSet();
            if (options.showFirst) grammar.printFirstSet();
            if (options.showFollow) grammar.printFollowSet();
            if (options.showSelect) grammar.printSelectSet();

            if (options.showLL1Table) {
                LL1ParseTable table;
                if (table.build(grammar)) table.print();
            }
            if (options.showSLR) {
                SLRParser slr(grammar);
                slr.buildItemSets();
                slr.printItemSets();
            }
        }
        
        // ==================== 闃舵 7: 鐩爣浠ｇ爜鐢熸垚 ====================
        std::cout << "\n--- Code Generation ---" << std::endl;
        CodeGenerator codegen(optimized, symTable);
        codegen.generateCode();
        
        const auto& instructions = codegen.getInstructions();
        std::cout << "Instructions generated: " << instructions.size() << std::endl;
        
        if (options.showCode) {
            codegen.printCode();
        }

        if (options.showSymTable) {
            symTable.printSymbolTable();
        }

        if (options.showInsts) {
            codegen.printCode();
        }
        
        // ==================== 闃舵 8: 杈撳嚭 ====================
        if (!options.outputFile.empty()) {
            std::cout << "\n--- Writing Output ---" << std::endl;
            codegen.saveToFile(options.outputFile);
            std::cout << "Output saved to: " << options.outputFile << std::endl;
        }
        
        // ==================== 鏄剧ず缁熻淇℃伅 ====================
        std::cout << "\n========== Compilation Statistics ==========" << std::endl;
        std::cout << "Source file: " << sourceFile << std::endl;
        std::cout << "Tokens: " << tokens.size() << std::endl;
        std::cout << "Initial quads: " << quads.size() << std::endl;
        std::cout << "Optimized quads: " << optimized.size() << std::endl;
        std::cout << "Target instructions: " << instructions.size() << std::endl;
        std::cout << "Errors: " << errorCount << std::endl;
        std::cout << "Warnings: " << warningCount << std::endl;
        std::cout << "===========================================" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    }
}

void displayGrammarInfo() {
    std::cout << "\n========== Grammar Information ==========" << std::endl;
    
    Grammar* grammar = Grammar::createStandardGrammar();
    
    std::cout << "\nComputing FIRST sets..." << std::endl;
    grammar->computeFirstSet();
    
    std::cout << "Computing FOLLOW sets..." << std::endl;
    grammar->computeFollowSet();
    
    std::cout << "Computing SELECT sets..." << std::endl;
    grammar->computeSelectSet();
    
    grammar->printGrammar();
    grammar->printFirstSet();
    
    if (grammar->isLL1()) {
        std::cout << "Grammar is LL(1)!" << std::endl;
    } else {
        std::cout << "Grammar is NOT LL(1)" << std::endl;
    }
    
    delete grammar;
    std::cout << "========================================\n" << std::endl;
}

void runTests() {
    std::cout << "\n========== Compiler Unit Tests ==========" << std::endl;
    
    // 杩愯鍚勪釜娴嬭瘯
    extern void testLexicalAnalysis();
    extern void testSymbolTable();
    extern void testGrammar();
    extern void testSemanticAnalysis();
    extern void testOptimizer();
    extern void testCodeGeneration();
    
    testLexicalAnalysis();
    testSymbolTable();
    testGrammar();
    testSemanticAnalysis();
    testOptimizer();
    testCodeGeneration();
    
    std::cout << "========================================\n" << std::endl;
}

int main(int argc, char* argv[]) {
    std::cout << "\n=== Simple Grammar Compiler ===" << std::endl;
    std::cout << "Version 1.0" << std::endl;
    std::cout << "================================\n" << std::endl;
    
    CompilerOptions options;
    
    if (!parseCommandLine(argc, argv, options)) {
        return 1;
    }
    
    // 濡傛灉璇锋眰鏄剧ず鏂囨硶淇℃伅
    if (options.showGrammar) {
        displayGrammarInfo();
        return 0;
    }
    
    // 濡傛灉璇锋眰杩愯娴嬭瘯
    if (options.runTests) {
        runTests();
        return 0;
    }
    
    // 鍚﹀垯缂栬瘧婧愭枃浠?
    if (!options.sourceFile.empty()) {
        return compileFile(options.sourceFile, options);
    }
    
    return 0;
}


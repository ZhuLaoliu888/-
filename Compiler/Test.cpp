#include "Test.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstring>

namespace fs = std::filesystem;

// ==================== 娴嬭瘯鐢ㄤ緥瀹氫箟 ====================
const char* TestCases::test_var_decl = R"(
int x;
float y;
char z;
)";

const char* TestCases::test_array_decl = R"(
int arr[10];
float matrix[5];
)";

const char* TestCases::test_array_access = R"(
int arr[10];
arr[0] = 5;
arr[1] = arr[0] + 3;
)";

const char* TestCases::test_struct_decl = R"(
struct Point {
    int x;
    int y;
};
)";

const char* TestCases::test_struct_member = R"(
struct Point {
    int x;
    int y;
};
Point p;
)";

const char* TestCases::test_func_decl = R"(
int add(int a, int b) {
    return a + b;
}
)";

const char* TestCases::test_func_call = R"(
int add(int a, int b) {
    return a + b;
}
int main() {
    int result = add(3, 5);
    return 0;
}
)";

const char* TestCases::test_if_statement = R"(
int x;
if (x > 0) {
    x = x + 1;
}
)";

const char* TestCases::test_while_statement = R"(
int i;
while (i < 10) {
    i = i + 1;
}
)";

const char* TestCases::test_binary_expr = R"(
int x;
int y;
int z;
z = x + y;
z = x - y;
z = x * y;
z = x / y;
)";

const char* TestCases::test_unary_expr = R"(
int x;
int y;
y = -x;
)";

const char* TestCases::test_complex_expr = R"(
int x;
int y;
int z;
z = (x + y) * (x - y);
z = x * y + x / y - x % y;
)";

// ==================== TestDriver 瀹炵幇 ====================
TestDriver::TestDriver(const std::string& dir)
    : testCaseDir(dir) {
    loadTestCases();
}

TestDriver::~TestDriver() {
}

void TestDriver::runAllTests() {
    std::cout << "========== Running All Tests ==========" << std::endl;
    
    int passedCount = 0;
    int totalCount = testCases.size();
    
    for (const auto& testName : testCases) {
        if (runTestCase(testName)) {
            passedCount++;
        }
    }
    
    std::cout << "\n========== Test Summary ==========" << std::endl;
    std::cout << "Passed: " << passedCount << "/" << totalCount << std::endl;
    std::cout << "=================================\n" << std::endl;
}

bool TestDriver::runTestCase(const std::string& testName) {
    std::cout << "\n--- Running test: " << testName << " ---" << std::endl;
    
    // 鏋勯€犳祴璇曟枃浠惰矾寰?
    std::string testFile = testCaseDir + "/" + testName + ".txt";
    
    try {
        // 妫€鏌ユ祴璇曟枃浠舵槸鍚﹀瓨鍦?
        if (!fs::exists(testFile)) {
            std::cerr << "Test file not found: " << testFile << std::endl;
            return false;
        }
        
        // 鍒涘缓缂栬瘧鍣ㄧ粍浠?
        SymbolTable symTable;
        Scanner scanner(testFile, symTable);
        Grammar grammar;
        Semantic semantic(symTable);
        Parser parser(scanner, symTable, grammar, semantic);
        
        // 杩涜璇硶鍒嗘瀽
        bool parseResult = parser.parseProgram();
        
        if (!parseResult) {
            std::cerr << "Parse failed" << std::endl;
            return false;
        }
        
        // 鎵ц浼樺寲
        Optimizer optimizer(1);
        std::vector<Quad> optimized;
        optimizer.optimize(semantic.getQuads(), optimized);
        
        // 鐢熸垚浠ｇ爜
        CodeGenerator codegen(optimized, symTable);
        codegen.generateCode();
        
        // 杈撳嚭缁撴灉
        std::cout << "Test " << testName << " passed" << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return false;
    }
}

void TestDriver::listTestCases() const {
    std::cout << "Available test cases:" << std::endl;
    for (const auto& testName : testCases) {
        std::cout << "  - " << testName << std::endl;
    }
}

void TestDriver::loadTestCases() {
    try {
        if (!fs::exists(testCaseDir)) {
            std::cout << "Test case directory does not exist: " << testCaseDir << std::endl;
            return;
        }
        
        for (const auto& entry : fs::directory_iterator(testCaseDir)) {
            if (entry.path().extension() == ".txt") {
                std::string filename = entry.path().stem().string();
                testCases.push_back(filename);
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error loading test cases: " << e.what() << std::endl;
    }
}

bool TestDriver::compareOutput(const std::string& expected, const std::string& actual) const {
    return expected == actual;
}

void TestDriver::reportTestResult(const std::string& testName, bool passed) {
    if (passed) {
        std::cout << "[PASS] " << testName << std::endl;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
    }
}

// ==================== 鍗曞厓娴嬭瘯鍑芥暟 ====================

// 娴嬭瘯璇嶆硶鍒嗘瀽
void testLexicalAnalysis() {
    std::cout << "\n========== Testing Lexical Analysis ==========" << std::endl;
    
    // 鍒涘缓涓存椂娴嬭瘯鏂囦欢
    std::ofstream tmpFile("temp_test.txt");
    tmpFile << "int x = 5; float y = 3.14; string s = \"hello\";";
    tmpFile.close();
    
    SymbolTable symTable;
    Scanner scanner("temp_test.txt", symTable);
    
    Token token;
    int tokenCount = 0;
    while (true) {
        token = scanner.getNextToken();
        if (token.type == TOKEN_EOF) break;
        
        std::cout << "Token " << tokenCount << ": " << token.value << std::endl;
        tokenCount++;
    }
    
    std::cout << "Total tokens: " << tokenCount << std::endl;
    std::cout << "=============================================\n" << std::endl;
    
    // 娓呯悊
    fs::remove("temp_test.txt");
}

// 娴嬭瘯绗﹀彿琛?
void testSymbolTable() {
    std::cout << "\n========== Testing Symbol Table ==========" << std::endl;
    
    SymbolTable symTable;
    
    // 鎻掑叆绗﹀彿
    Type intType;
    intType.baseType = DT_INT;
    
    symTable.insertSymbol("x", SK_VAR, intType);
    symTable.insertSymbol("y", SK_VAR, intType);
    
    // 鏌ヨ绗﹀彿
    int idx = symTable.findSymbol("x");
    std::cout << "Symbol 'x' index: " << idx << std::endl;
    
    // 鎻掑叆甯告暟
    int constIdx = symTable.insertIntConst(42);
    std::cout << "Constant 42 index: " << constIdx << std::endl;
    
    // 鐢熸垚鏍囩
    std::string label = symTable.generateLabel();
    std::cout << "Generated label: " << label << std::endl;
    
    symTable.printSymbolTable();
    std::cout << "=========================================\n" << std::endl;
}

// 娴嬭瘯鏂囨硶
void testGrammar() {
    std::cout << "\n========== Testing Grammar ==========" << std::endl;
    
    Grammar* grammar = Grammar::createStandardGrammar();
    
    grammar->computeFirstSet();
    grammar->computeFollowSet();
    grammar->computeSelectSet();
    
    grammar->printGrammar();
    grammar->printFirstSet();
    
    delete grammar;
    std::cout << "====================================\n" << std::endl;
}

// 娴嬭瘯璇箟鍒嗘瀽
void testSemanticAnalysis() {
    std::cout << "\n========== Testing Semantic Analysis ==========" << std::endl;
    
    SymbolTable symTable;
    Semantic semantic(symTable);
    
    // 娴嬭瘯鍙橀噺澹版槑
    semantic.actionVarDeclaration("int", "x");
    
    // 娴嬭瘯璧嬪€?
    semantic.actionAssignment("x", "C0");  // x = 5
    
    // 娴嬭瘯绠楁湳杩愮畻
    semantic.actionBinaryOp("+", "x", "C1");
    
    semantic.printQuads();
    std::cout << "=============================================\n" << std::endl;
}

// 娴嬭瘯浼樺寲鍣?
void testOptimizer() {
    std::cout << "\n========== Testing Optimizer ==========" << std::endl;
    
    std::vector<Quad> quads;
    
    // 鍒涘缓娴嬭瘯鍥涘厓寮?
    Quad q1;
    q1.op = QUAD_ASSIGN;
    q1.arg1 = "C5";
    q1.result = "x";
    quads.push_back(q1);
    
    Optimizer optimizer(1);
    std::vector<Quad> optimized;
    optimizer.optimize(quads, optimized);
    
    std::cout << "Original quads: " << quads.size() << std::endl;
    std::cout << "Optimized quads: " << optimized.size() << std::endl;
    std::cout << "=======================================\n" << std::endl;
}

// 娴嬭瘯浠ｇ爜鐢熸垚
void testCodeGeneration() {
    std::cout << "\n========== Testing Code Generation ==========" << std::endl;
    
    SymbolTable symTable;
    std::vector<Quad> quads;
    
    // 鍒涘缓绠€鍗曠殑鍥涘厓寮忓簭鍒?
    Quad q1;
    q1.op = QUAD_ADD;
    q1.arg1 = "C3";
    q1.arg2 = "C5";
    q1.result = "T0";
    quads.push_back(q1);
    
    CodeGenerator codegen(quads, symTable);
    codegen.generateCode();
    codegen.printCode();
    
    std::cout << "=============================================\n" << std::endl;
}


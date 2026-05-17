#ifndef TEST_H
#define TEST_H

#include "Global.h"
#include "Scanner.h"
#include "Parser.h"
#include "Semantic.h"
#include "Optimizer.h"
#include "CodeGen.h"
#include <string>
#include <vector>

// ==================== 娴嬭瘯椹卞姩绋嬪簭 ====================
class TestDriver {
private:
    std::string testCaseDir;
    std::vector<std::string> testCases;
    
public:
    TestDriver(const std::string& dir = "testcases");
    ~TestDriver();
    
    // 杩愯鎵€鏈夋祴璇?
    void runAllTests();
    
    // 杩愯鍗曚釜娴嬭瘯
    bool runTestCase(const std::string& testName);
    
    // 鍒楀嚭鎵€鏈夋祴璇?
    void listTestCases() const;
    
private:
    // 杈呭姪鍑芥暟
    void loadTestCases();
    bool compareOutput(const std::string& expected, const std::string& actual) const;
    void reportTestResult(const std::string& testName, bool passed);
};

// ==================== 娴嬭瘯鐢ㄤ緥闆?====================
class TestCases {
public:
    // 鍩虹鍙橀噺澹版槑娴嬭瘯
    static const char* test_var_decl;
    
    // 鏁扮粍娴嬭瘯
    static const char* test_array_decl;
    static const char* test_array_access;
    
    // 缁撴瀯浣撴祴璇?
    static const char* test_struct_decl;
    static const char* test_struct_member;
    
    // 鍑芥暟娴嬭瘯
    static const char* test_func_decl;
    static const char* test_func_call;
    
    // 鎺у埗娴佹祴璇?
    static const char* test_if_statement;
    static const char* test_while_statement;
    
    // 琛ㄨ揪寮忔祴璇?
    static const char* test_binary_expr;
    static const char* test_unary_expr;
    
    // 澶嶆潅琛ㄨ揪寮忔祴璇?
    static const char* test_complex_expr;
};

#endif


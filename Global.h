#ifndef GLOBAL_H
#define GLOBAL_H

#include <string>
#include <vector>
#include <map>
#include <set>
#include <memory>

// ==================== Token 瀹氫箟 ====================
enum TokenType {
    // 鍏抽敭瀛?
    KW_IF, KW_ELSE, KW_WHILE, KW_FOR, KW_BREAK, KW_CONTINUE,
    KW_INT, KW_FLOAT, KW_CHAR, KW_STRING, KW_STRUCT, KW_FUNC,
    KW_RETURN, KW_VOID, KW_CONST,
    
    // 杩愮畻绗?
    OP_PLUS, OP_MINUS, OP_MUL, OP_DIV, OP_MOD,
    OP_ASSIGN, OP_EQ, OP_NE, OP_LT, OP_LE, OP_GT, OP_GE,
    OP_AND, OP_OR, OP_NOT,
    OP_BITAND, OP_BITOR, OP_BITXOR, OP_BITNOT, OP_LSHIFT, OP_RSHIFT,
    OP_PLUSASSIGN, OP_MINUSASSIGN, OP_MULASSIGN, OP_DIVASSIGN,
    OP_INC, OP_DEC,
    
    // 鐣岀
    DELIM_LPAREN, DELIM_RPAREN,     // ( )
    DELIM_LBRACE, DELIM_RBRACE,     // { }
    DELIM_LBRACKET, DELIM_RBRACKET, // [ ]
    DELIM_SEMICOLON, DELIM_COMMA, DELIM_DOT, DELIM_COLON,
    DELIM_ARROW, DELIM_QUESTION,
    
    // 甯搁噺鍜屾爣璇嗙
    ID,              // 鏍囪瘑绗?
    INT_CONST,       // 鏁村瀷甯告暟
    FLOAT_CONST,     // 娴偣甯告暟
    CHAR_CONST,      // 瀛楃甯告暟
    STRING_CONST,    // 瀛楃涓插父鏁?
    
    // 鐗规畩
    TOKEN_EOF,
    TOKEN_ERROR
};

struct Token {
    TokenType type;
    std::string value;        // 瀛楃涓茶〃绀?
    int line;
    int column;
    int symTableIndex;        // 绗﹀彿琛ㄧ储寮曪紙浠匢D锛?
    int constTableIndex;      // 甯告暟琛ㄧ储寮曪紙浠呭父鏁帮級
};

// ==================== 鏁版嵁绫诲瀷瀹氫箟 ====================
enum DataType {
    DT_VOID,
    DT_INT,
    DT_FLOAT,
    DT_CHAR,
    DT_STRING,
    DT_ARRAY,
    DT_STRUCT,
    DT_FUNCTION,
    DT_POINTER
};

struct Type {
    DataType baseType;
    int arraySize;           // 鏁扮粍澶у皬锛堣嫢涓烘暟缁勶級
    int structId;            // 缁撴瀯浣揑D锛堣嫢涓虹粨鏋勪綋锛?
    std::vector<Type> paramTypes;  // 鍙傛暟绫诲瀷鍒楄〃锛堣嫢涓哄嚱鏁帮級
    std::shared_ptr<Type> returnType;         // 杩斿洖绫诲瀷锛堣嫢涓哄嚱鏁帮級
    int pointerLevel;        // 鎸囬拡绾у埆
};

// ==================== 鍥涘厓寮忓畾涔?====================
enum QuadOp {
    // 璧嬪€?
    QUAD_ASSIGN,
    QUAD_ASSIGN_ARRAY,
    
    // 绠楁湳杩愮畻
    QUAD_ADD, QUAD_SUB, QUAD_MUL, QUAD_DIV, QUAD_MOD,
    QUAD_NEG,
    
    // 鍏崇郴杩愮畻
    QUAD_EQ, QUAD_NE, QUAD_LT, QUAD_LE, QUAD_GT, QUAD_GE,
    
    // 閫昏緫杩愮畻
    QUAD_AND, QUAD_OR, QUAD_NOT,
    
    // 璺宠浆
    QUAD_LABEL, QUAD_GOTO, QUAD_IFGOTO, QUAD_IFNOTGOTO,
    
    // 鍑芥暟
    QUAD_CALL, QUAD_PARAM, QUAD_RETURN,
    QUAD_FUNC_DEF, QUAD_FUNC_END,
    
    // 鍏朵粬
    QUAD_ARRAY_INDEX, QUAD_STRUCT_MEMBER,
    QUAD_NOP, QUAD_EXIT
};

struct Quad {
    QuadOp op;
    std::string arg1;
    std::string arg2;
    std::string result;
    int index;               // 鍥涘厓寮忕殑绱㈠紩
};

// ==================== 绗﹀彿绫诲瀷 ====================
enum SymbolKind {
    SK_VAR,       // 鍙橀噺
    SK_CONST,     // 甯告暟
    SK_ARRAY,     // 鏁扮粍
    SK_STRUCT,    // 缁撴瀯浣?
    SK_FUNCTION,  // 鍑芥暟
    SK_PARAM,     // 鍙傛暟
    SK_LABEL,     // 鏍囩
    SK_TYPEDEF    // 绫诲瀷瀹氫箟
};

// ==================== 娲诲姩璁板綍瀹氫箟 ====================
struct ActivationRecord {
    int frameSize;           // 甯уぇ灏?
    int localVarOffset;      // 灞€閮ㄥ彉閲忓亸绉?
    int paramOffset;         // 鍙傛暟鍋忕Щ
    int tempVarOffset;       // 涓存椂鍙橀噺鍋忕Щ
    std::map<std::string, int> varOffsets;  // 鍙橀噺鍋忕Щ鏄犲皠
};

// ==================== 鐩爣鎸囦护瀹氫箟 ====================
enum TargetOpCode {
    // 鏁版嵁绉诲姩
    INST_MOV,     // mov reg/mem, reg/mem
    INST_LOAD,    // load from memory
    INST_STORE,   // store to memory
    
    // 绠楁湳杩愮畻
    INST_ADD, INST_SUB, INST_MUL, INST_DIV, INST_MOD,
    INST_NEG,
    
    // 閫昏緫杩愮畻
    INST_AND, INST_OR, INST_XOR, INST_NOT,
    INST_LSHIFT, INST_RSHIFT,
    
    // 姣旇緝
    INST_CMP,
    
    // 璺宠浆
    INST_JMP,     // 鏃犳潯浠惰烦杞?
    INST_JEQ,     // 鐩哥瓑璺宠浆
    INST_JNE,     // 涓嶇浉绛夎烦杞?
    INST_JLT,     // 灏忎簬璺宠浆
    INST_JLE,     // 灏忎簬绛変簬璺宠浆
    INST_JGT,     // 澶т簬璺宠浆
    INST_JGE,     // 澶т簬绛変簬璺宠浆
    
    // 鍑芥暟
    INST_CALL,    // 鍑芥暟璋冪敤
    INST_RET,     // 鍑芥暟杩斿洖
    
    // 鏍堟搷浣?
    INST_PUSH,
    INST_POP,
    
    // 鍏朵粬
    INST_NOP,
    INST_HALT
};

struct TargetInst {
    TargetOpCode op;
    std::string operand1;
    std::string operand2;
    std::string operand3;  // 缁撴灉
};

// ==================== 鍏ㄥ眬甯搁噺 ====================
inline constexpr int NUM_REGS = 16;           // 瀵勫瓨鍣ㄦ暟閲?
inline constexpr int MAX_STACK_SIZE = 65536;  // 鏈€澶ф爤澶у皬

// 閿欒澶勭悊
extern int errorCount;
extern int warningCount;

void reportError(const std::string& msg, int line = -1);
void reportWarning(const std::string& msg, int line = -1);

#endif


#ifndef SCANNER_H
#define SCANNER_H

#include "Global.h"
#include "SymTable.h"
#include <fstream>
#include <sstream>

// ==================== 甯告暟澶勭悊鏈?====================
class ConstantProcessor {
public:
    // 妫€鏌ュ拰澶勭悊鏁存暟甯告暟
    static bool isValidInteger(const std::string& str, int& value);
    
    // 妫€鏌ュ拰澶勭悊娴偣甯告暟锛堟敮鎸佺瀛﹁鏁版硶锛?
    static bool isValidFloat(const std::string& str, float& value);
    
    // 澶勭悊瀛楃甯搁噺锛堝 'a'锛?
    static bool parseCharConstant(const std::string& str, char& value);
    
    // 澶勭悊瀛楃涓插父閲忥紙濡?"hello"锛?
    static bool parseStringConstant(const std::string& str, std::string& value);
};

// ==================== 鎵弿鍣ㄤ富绫?====================
class Scanner {
private:
    std::ifstream input;
    std::string currentLine;
    int lineNum;
    int colNum;
    int pos;  // 褰撳墠琛屼腑鐨勪綅缃?
    
    SymbolTable& symTable;
    
    // 鍏抽敭瀛楁槧灏?
    static const std::map<std::string, TokenType> keywords;
    
public:
    Scanner(const std::string& filename, SymbolTable& symTable);
    ~Scanner();
    
    // 鑾峰彇涓嬩竴涓猅oken
    Token getNextToken();
    
    // 閲嶇疆鎵弿鍣?
    void reset();
    
    // 鑾峰彇褰撳墠浣嶇疆淇℃伅
    int getLineNum() const { return lineNum; }
    int getColNum() const { return colNum; }
    
private:
    // 杈呭姪鍑芥暟
    char getCurrentChar() const;
    char peekChar(int offset = 1) const;
    void advance();
    void skipWhitespace();
    void skipComment();
    
    // Token璇嗗埆
    Token readIdentifierOrKeyword();
    Token readNumber();
    Token readCharConstant();
    Token readStringConstant();
    Token readOperatorOrDelimiter();
    
    // 宸ュ叿鍑芥暟
    bool isDigit(char c) const;
    bool isLetter(char c) const;
    bool isIdentifierStart(char c) const;
    bool isIdentifierPart(char c) const;
    bool isWhitespace(char c) const;
    
    // 璇诲彇涓嬩竴琛?
    bool readNextLine();
};

#endif


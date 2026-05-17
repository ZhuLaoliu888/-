#include "Scanner.h"
#include <cctype>
#include <iostream>

// ==================== 甯告暟澶勭悊鏈哄疄鐜?====================
bool ConstantProcessor::isValidInteger(const std::string& str, int& value) {
    try {
        size_t idx;
        value = std::stoi(str, &idx);
        return idx == str.length();
    } catch (...) {
        return false;
    }
}

bool ConstantProcessor::isValidFloat(const std::string& str, float& value) {
    try {
        size_t idx;
        value = std::stof(str, &idx);
        return idx == str.length();
    } catch (...) {
        return false;
    }
}

bool ConstantProcessor::parseCharConstant(const std::string& str, char& value) {
    // 鏍煎紡: 'c' 鍏朵腑c鏄崟涓瓧绗?
    if (str.length() != 3 || str[0] != '\'' || str[2] != '\'') {
        return false;
    }
    value = str[1];
    return true;
}

bool ConstantProcessor::parseStringConstant(const std::string& str, std::string& value) {
    // 鏍煎紡: "string"
    if (str.length() < 2 || str[0] != '"' || str[str.length() - 1] != '"') {
        return false;
    }
    value = str.substr(1, str.length() - 2);
    return true;
}

// ==================== 鎵弿鍣ㄥ叧閿瓧 ====================
const std::map<std::string, TokenType> Scanner::keywords = {
    {"if", KW_IF}, {"else", KW_ELSE}, {"while", KW_WHILE},
    {"for", KW_FOR}, {"break", KW_BREAK}, {"continue", KW_CONTINUE},
    {"int", KW_INT}, {"float", KW_FLOAT}, {"char", KW_CHAR},
    {"string", KW_STRING}, {"struct", KW_STRUCT}, {"func", KW_FUNC},
    {"return", KW_RETURN}, {"void", KW_VOID}, {"const", KW_CONST}
};

// ==================== 鎵弿鍣ㄥ疄鐜?====================
Scanner::Scanner(const std::string& filename, SymbolTable& symTable)
    : lineNum(1), colNum(0), pos(0), symTable(symTable) {
    input.open(filename);
    if (!input.is_open()) {
        reportError("Cannot open file: " + filename);
    }
}

Scanner::~Scanner() {
    if (input.is_open()) {
        input.close();
    }
}

Token Scanner::getNextToken() {
    skipWhitespace();
    
    if (pos >= (int)currentLine.length()) {
        if (!readNextLine()) {
            return {TOKEN_EOF, "", lineNum, colNum, -1, -1};
        }
    }
    
    char ch = getCurrentChar();
    
    // 澶勭悊涓嶅悓绫诲瀷鐨凾oken
    if (isIdentifierStart(ch)) {
        return readIdentifierOrKeyword();
    } else if (isDigit(ch)) {
        return readNumber();
    } else if (ch == '\'') {
        return readCharConstant();
    } else if (ch == '"') {
        return readStringConstant();
    } else if (ch == '/') {
        // 妫€鏌ユ槸鍚︿负娉ㄩ噴
        if (peekChar() == '/') {
            skipComment();
            return getNextToken();  // 閫掑綊鑾峰彇涓嬩竴涓猅oken
        } else {
            return readOperatorOrDelimiter();
        }
    } else {
        return readOperatorOrDelimiter();
    }
}

void Scanner::reset() {
    if (input.is_open()) {
        input.clear();
        input.seekg(0);
    }
    lineNum = 1;
    colNum = 0;
    pos = 0;
    currentLine.clear();
}

char Scanner::getCurrentChar() const {
    if (pos < (int)currentLine.length()) {
        return currentLine[pos];
    }
    return '\0';
}

char Scanner::peekChar(int offset) const {
    if (pos + offset < (int)currentLine.length()) {
        return currentLine[pos + offset];
    }
    return '\0';
}

void Scanner::advance() {
    if (pos < (int)currentLine.length()) {
        pos++;
        colNum++;
    }
}

void Scanner::skipWhitespace() {
    while (isWhitespace(getCurrentChar())) {
        advance();
    }
}

void Scanner::skipComment() {
    // 璺宠繃 //
    advance();
    advance();
    // 璺宠繃鍒拌灏?
    while (getCurrentChar() != '\0' && getCurrentChar() != '\n') {
        advance();
    }
}

Token Scanner::readIdentifierOrKeyword() {
    int startCol = colNum;
    std::string value;
    
    while (isIdentifierPart(getCurrentChar())) {
        value += getCurrentChar();
        advance();
    }
    
    // 妫€鏌ユ槸鍚︿负鍏抽敭瀛?
    auto it = keywords.find(value);
    if (it != keywords.end()) {
        return {it->second, value, lineNum, startCol, -1, -1};
    }
    
    // 浣滀负鏍囪瘑绗︼細涓嶈鍦ㄦ壂鎻忛樁娈垫彃鍏ョ鍙疯〃锛屼氦缁欒В鏋?璇箟闃舵澶勭悊
    return {ID, value, lineNum, startCol, -1, -1};
}

Token Scanner::readNumber() {
    int startCol = colNum;
    std::string value;
    bool isFloat = false;
    
    // 璇诲彇鏁板瓧
    while (isDigit(getCurrentChar())) {
        value += getCurrentChar();
        advance();
    }
    
    // 妫€鏌ュ皬鏁扮偣
    if (getCurrentChar() == '.' && isDigit(peekChar())) {
        isFloat = true;
        value += getCurrentChar();
        advance();
        
        while (isDigit(getCurrentChar())) {
            value += getCurrentChar();
            advance();
        }
    }
    
    // 妫€鏌ョ瀛﹁鏁版硶
    if (getCurrentChar() == 'e' || getCurrentChar() == 'E') {
        isFloat = true;
        value += getCurrentChar();
        advance();
        
        if (getCurrentChar() == '+' || getCurrentChar() == '-') {
            value += getCurrentChar();
            advance();
        }
        
        while (isDigit(getCurrentChar())) {
            value += getCurrentChar();
            advance();
        }
    }
    
    // 鎻掑叆甯告暟琛?
    int constIndex = -1;
    if (isFloat) {
        constIndex = symTable.insertConstant(DT_FLOAT, value);
        return {FLOAT_CONST, value, lineNum, startCol, -1, constIndex};
    } else {
        constIndex = symTable.insertConstant(DT_INT, value);
        return {INT_CONST, value, lineNum, startCol, -1, constIndex};
    }
}

Token Scanner::readCharConstant() {
    int startCol = colNum;
    std::string value;
    
    value += getCurrentChar();  // '
    advance();
    
    if (getCurrentChar() != '\0') {
        value += getCurrentChar();
        advance();
    }
    
    if (getCurrentChar() == '\'') {
        value += getCurrentChar();
        advance();
    }
    
    int constIndex = symTable.insertConstant(DT_CHAR, value);
    return {CHAR_CONST, value, lineNum, startCol, -1, constIndex};
}

Token Scanner::readStringConstant() {
    int startCol = colNum;
    std::string value;
    
    value += getCurrentChar();  // "
    advance();
    
    while (getCurrentChar() != '"' && getCurrentChar() != '\0') {
        if (getCurrentChar() == '\\') {
            value += getCurrentChar();
            advance();
            if (getCurrentChar() != '\0') {
                value += getCurrentChar();
                advance();
            }
        } else {
            value += getCurrentChar();
            advance();
        }
    }
    
    if (getCurrentChar() == '"') {
        value += getCurrentChar();
        advance();
    }
    
    int constIndex = symTable.insertConstant(DT_STRING, value);
    return {STRING_CONST, value, lineNum, startCol, -1, constIndex};
}

Token Scanner::readOperatorOrDelimiter() {
    int startCol = colNum;
    char ch = getCurrentChar();
    advance();
    
    // 涓ゅ瓧绗﹁繍绠楃妫€鏌?
    char nextCh = getCurrentChar();
    std::string twoChar;
    twoChar += ch;
    twoChar += nextCh;
    
    if (twoChar == "==") { advance(); return {OP_EQ, "==", lineNum, startCol, -1, -1}; }
    if (twoChar == "!=") { advance(); return {OP_NE, "!=", lineNum, startCol, -1, -1}; }
    if (twoChar == "<=") { advance(); return {OP_LE, "<=", lineNum, startCol, -1, -1}; }
    if (twoChar == ">=") { advance(); return {OP_GE, ">=", lineNum, startCol, -1, -1}; }
    if (twoChar == "&&") { advance(); return {OP_AND, "&&", lineNum, startCol, -1, -1}; }
    if (twoChar == "||") { advance(); return {OP_OR, "||", lineNum, startCol, -1, -1}; }
    if (twoChar == "++") { advance(); return {OP_INC, "++", lineNum, startCol, -1, -1}; }
    if (twoChar == "--") { advance(); return {OP_DEC, "--", lineNum, startCol, -1, -1}; }
    if (twoChar == "<<") { advance(); return {OP_LSHIFT, "<<", lineNum, startCol, -1, -1}; }
    if (twoChar == ">>") { advance(); return {OP_RSHIFT, ">>", lineNum, startCol, -1, -1}; }
    if (twoChar == "->") { advance(); return {DELIM_ARROW, "->", lineNum, startCol, -1, -1}; }
    if (twoChar == "+=") { advance(); return {OP_PLUSASSIGN, "+=", lineNum, startCol, -1, -1}; }
    if (twoChar == "-=") { advance(); return {OP_MINUSASSIGN, "-=", lineNum, startCol, -1, -1}; }
    if (twoChar == "*=") { advance(); return {OP_MULASSIGN, "*=", lineNum, startCol, -1, -1}; }
    if (twoChar == "/=") { advance(); return {OP_DIVASSIGN, "/=", lineNum, startCol, -1, -1}; }
    
    // 鍗曞瓧绗?
    switch (ch) {
        case '+': return {OP_PLUS, "+", lineNum, startCol, -1, -1};
        case '-': return {OP_MINUS, "-", lineNum, startCol, -1, -1};
        case '*': return {OP_MUL, "*", lineNum, startCol, -1, -1};
        case '/': return {OP_DIV, "/", lineNum, startCol, -1, -1};
        case '%': return {OP_MOD, "%", lineNum, startCol, -1, -1};
        case '=': return {OP_ASSIGN, "=", lineNum, startCol, -1, -1};
        case '<': return {OP_LT, "<", lineNum, startCol, -1, -1};
        case '>': return {OP_GT, ">", lineNum, startCol, -1, -1};
        case '!': return {OP_NOT, "!", lineNum, startCol, -1, -1};
        case '&': return {OP_BITAND, "&", lineNum, startCol, -1, -1};
        case '|': return {OP_BITOR, "|", lineNum, startCol, -1, -1};
        case '^': return {OP_BITXOR, "^", lineNum, startCol, -1, -1};
        case '~': return {OP_BITNOT, "~", lineNum, startCol, -1, -1};
        case '(': return {DELIM_LPAREN, "(", lineNum, startCol, -1, -1};
        case ')': return {DELIM_RPAREN, ")", lineNum, startCol, -1, -1};
        case '{': return {DELIM_LBRACE, "{", lineNum, startCol, -1, -1};
        case '}': return {DELIM_RBRACE, "}", lineNum, startCol, -1, -1};
        case '[': return {DELIM_LBRACKET, "[", lineNum, startCol, -1, -1};
        case ']': return {DELIM_RBRACKET, "]", lineNum, startCol, -1, -1};
        case ';': return {DELIM_SEMICOLON, ";", lineNum, startCol, -1, -1};
        case ',': return {DELIM_COMMA, ",", lineNum, startCol, -1, -1};
        case '.': return {DELIM_DOT, ".", lineNum, startCol, -1, -1};
        case ':': return {DELIM_COLON, ":", lineNum, startCol, -1, -1};
        case '?': return {DELIM_QUESTION, "?", lineNum, startCol, -1, -1};
        default:
            reportError("Unknown character: " + std::string(1, ch), lineNum);
            return {TOKEN_ERROR, std::string(1, ch), lineNum, startCol, -1, -1};
    }
}

bool Scanner::isDigit(char c) const {
    return c >= '0' && c <= '9';
}

bool Scanner::isLetter(char c) const {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool Scanner::isIdentifierStart(char c) const {
    return isLetter(c) || c == '_';
}

bool Scanner::isIdentifierPart(char c) const {
    return isLetter(c) || isDigit(c) || c == '_';
}

bool Scanner::isWhitespace(char c) const {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

bool Scanner::readNextLine() {
    if (std::getline(input, currentLine)) {
        lineNum++;
        colNum = 0;
        pos = 0;
        return true;
    }
    return false;
}


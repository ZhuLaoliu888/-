#ifndef PARSER_H
#define PARSER_H

#include "Global.h"
#include "Scanner.h"
#include "Grammar.h"
#include "Semantic.h"
#include <vector>
#include <stack>

// 鍓嶅悜澹版槑
class Semantic;

// ==================== 閫掑綊涓嬮檷瑙ｆ瀽鍣?====================
class Parser {
private:
    Scanner& scanner;
    SymbolTable& symTable;
    Grammar& grammar;
    Semantic& semantic;
    
    std::vector<Token> tokens;
    int tokenIndex;
    Token currentToken;
    
    // 鐢ㄤ簬閿欒鎭㈠
    std::vector<TokenType> syncSet;
    
public:
    Parser(Scanner& scanner, SymbolTable& symTable, Grammar& grammar, Semantic& semantic);
    ~Parser();
    
    // 涓昏鍒嗘瀽鍑芥暟
    bool parseProgram();
    
    // 閿欒澶勭悊
    void error(const std::string& msg);
    void synchronize();
    
private:
    // 宸ュ叿鍑芥暟
    void loadTokens();
    void advance();
    bool match(TokenType type);
    bool check(TokenType type) const;
    Token peek() const;
    
    // 閫掑綊涓嬮檷瀛愮▼搴?
    bool parseDeclaration();
    bool parseVarDeclaration();
    bool parseFuncDeclaration();
    bool parseStructDeclaration();
    
    bool parseStatement();
    bool parseIfStatement();
    bool parseWhileStatement();
    bool parseBlock();
    bool parseAssignmentStatement();
    bool parseReturnStatement();
    bool parseExpressionStatement();
    
    bool parseExpression();
    bool parseLogicalOr();
    bool parseLogicalAnd();
    bool parseEquality();
    bool parseRelational();
    bool parseAdditive();
    bool parseMultiplicative();
    bool parseUnary();
    bool parsePrimary();
    
    bool parseFunctionCall();
    bool parseArrayAccess();
    bool parseStructMember();
    
    std::string parseType();
    std::vector<std::string> parseParameterList();
    std::vector<std::string> parseArgumentList();
};

#endif


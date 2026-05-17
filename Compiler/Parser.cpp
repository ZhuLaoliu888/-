#include "Parser.h"
#include <iostream>

Parser::Parser(Scanner& scanner, SymbolTable& symTable, Grammar& grammar, Semantic& semantic)
    : scanner(scanner), symTable(symTable), grammar(grammar), semantic(semantic),
      tokenIndex(0) {
    loadTokens();
    if (!tokens.empty()) {
        currentToken = tokens[0];
    }
}

Parser::~Parser() {
}

bool Parser::parseProgram() {
    // Program -> DeclList
    return parseDeclaration();
}

void Parser::error(const std::string& msg) {
    std::cerr << "Parse Error at line " << currentToken.line << ": " << msg << std::endl;
    reportError(msg, currentToken.line);
}

void Parser::synchronize() {
    advance();
    while (currentToken.type != TOKEN_EOF) {
        if (currentToken.type == DELIM_SEMICOLON) {
            advance();
            return;
        }
        advance();
    }
}

void Parser::loadTokens() {
    scanner.reset();
    Token token;
    while (true) {
        token = scanner.getNextToken();
        tokens.push_back(token);
        if (token.type == TOKEN_EOF) {
            break;
        }
    }
    // (tokens loaded)
}

void Parser::advance() {
    if (tokenIndex < (int)tokens.size() - 1) {
        tokenIndex++;
        currentToken = tokens[tokenIndex];
    }
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

bool Parser::check(TokenType type) const {
    return currentToken.type == type;
}

Token Parser::peek() const {
    if (tokenIndex + 1 < (int)tokens.size()) {
        return tokens[tokenIndex + 1];
    }
    return {TOKEN_EOF, "", -1, -1, -1, -1};
}

bool Parser::parseDeclaration() {
    while (currentToken.type != TOKEN_EOF) {
        if (!parseVarDeclaration() && 
            !parseFuncDeclaration() && 
            !parseStructDeclaration()) {
            if (currentToken.type == TOKEN_EOF) {
                break;
            }
            error("Expected declaration");
            synchronize();
        }
    }
    return true;
}

bool Parser::parseVarDeclaration() {
    // VarDecl -> Type ID [[ NUM ]] ;
    if (check(KW_INT) || check(KW_FLOAT) || check(KW_CHAR) || check(KW_STRING)) {
        std::string type = parseType();
        
        if (!check(ID)) {
            error("Expected identifier");
            return false;
        }
        
        std::string name = currentToken.value;
        advance();
        
        if (match(DELIM_LBRACKET)) {
            // 鏁扮粍澹版槑
            if (!check(INT_CONST)) {
                error("Expected array size");
                return false;
            }
            
            int size = std::stoi(tokens[tokenIndex].value);
            semantic.actionArrayDeclaration(type, name, size);
            
            advance();
            if (!match(DELIM_RBRACKET)) {
                error("Expected ]");
                return false;
            }
        } else {
            // 鍙橀噺澹版槑
            semantic.actionVarDeclaration(type, name);
        }
        
        if (!match(DELIM_SEMICOLON)) {
            error("Expected ;");
            return false;
        }
        
        return true;
    }
    
    return false;
}

bool Parser::parseFuncDeclaration() {
    // FuncDecl -> Type ID ( ParamList ) Block
    if (!(check(KW_INT) || check(KW_FLOAT) || check(KW_CHAR) || check(KW_STRING) || check(KW_VOID))) {
        return false;
    }
    
    std::string returnType = parseType();
    
    if (!check(ID)) {
        return false;
    }
    
    std::string funcName = currentToken.value;
    advance();
    
    if (!match(DELIM_LPAREN)) {
        error("Expected (");
        return false;
    }
    
    semantic.actionFuncDeclaration(returnType, funcName);
    semantic.actionFuncDefStart(funcName);
    
    if (!check(DELIM_RPAREN)) {
        auto params = parseParameterList();
    }
    
    if (!match(DELIM_RPAREN)) {
        error("Expected )");
        return false;
    }
    
    symTable.enterScope();
    
    if (!parseBlock()) {
        error("Expected function body");
        return false;
    }
    
    semantic.actionFuncDefEnd(funcName);
    symTable.exitScope();
    
    return true;
}

bool Parser::parseStructDeclaration() {
    // StructDecl -> struct ID { FieldList } ;
    if (!match(KW_STRUCT)) {
        return false;
    }
    
    if (!check(ID)) {
        error("Expected struct name");
        return false;
    }
    
    std::string structName = currentToken.value;
    advance();
    
    semantic.actionStructDeclaration(structName);
    
    if (!match(DELIM_LBRACE)) {
        error("Expected {");
        return false;
    }
    
    // 瑙ｆ瀽缁撴瀯浣撳瓧娈?
    while (!check(DELIM_RBRACE) && !check(TOKEN_EOF)) {
        parseVarDeclaration();
    }
    
    if (!match(DELIM_RBRACE)) {
        error("Expected }");
        return false;
    }
    
    if (!match(DELIM_SEMICOLON)) {
        error("Expected ;");
        return false;
    }
    
    return true;
}

bool Parser::parseStatement() {
    if (parseIfStatement()) return true;
    if (parseWhileStatement()) return true;
    if (parseBlock()) return true;
    if (parseAssignmentStatement()) return true;
    if (parseReturnStatement()) return true;
    
    return false;
}

bool Parser::parseIfStatement() {
    // if (Expr) Stmt [else Stmt]
    if (!match(KW_IF)) {
        return false;
    }
    
    if (!match(DELIM_LPAREN)) {
        error("Expected (");
        return false;
    }
    
    std::string cond = std::to_string(semantic.emitQuad(QUAD_NOP, "", "", ""));
    parseExpression();
    semantic.actionIfStart(cond);
    
    if (!match(DELIM_RPAREN)) {
        error("Expected )");
        return false;
    }
    
    int ifAddr = semantic.getQuadCount();
    
    if (!parseStatement()) {
        error("Expected statement");
        return false;
    }
    
    if (match(KW_ELSE)) {
        int elseAddr = semantic.getQuadCount();
        if (!parseStatement()) {
            error("Expected statement");
            return false;
        }
        semantic.actionIfEnd(ifAddr, elseAddr);
    }
    
    return true;
}

bool Parser::parseWhileStatement() {
    // while (Expr) Stmt
    if (!match(KW_WHILE)) {
        return false;
    }
    
    semantic.actionWhileStart();
    int loopStart = semantic.getQuadCount();
    
    if (!match(DELIM_LPAREN)) {
        error("Expected (");
        return false;
    }
    
    std::string cond = std::to_string(semantic.emitQuad(QUAD_NOP, "", "", ""));
    parseExpression();
    
    if (!match(DELIM_RPAREN)) {
        error("Expected )");
        return false;
    }
    
    int loopExit = semantic.getQuadCount();
    
    if (!parseStatement()) {
        error("Expected statement");
        return false;
    }
    
    semantic.actionWhileEnd(loopStart, loopExit);
    
    return true;
}

bool Parser::parseBlock() {
    // Block -> { StmtList }
    if (!match(DELIM_LBRACE)) {
        return false;
    }
    
    while (!check(DELIM_RBRACE) && !check(TOKEN_EOF)) {
        if (!parseStatement()) {
            synchronize();
        }
    }
    
    if (!match(DELIM_RBRACE)) {
        error("Expected }");
        return false;
    }
    
    return true;
}

bool Parser::parseAssignmentStatement() {
    // ID = Expr ;
    if (!check(ID)) {
        return false;
    }
    
    std::string lhs = currentToken.value;
    int symIdx = currentToken.symTableIndex;
    advance();
    
    if (!match(OP_ASSIGN)) {
        return false;
    }
    
    std::string rhs = std::to_string(semantic.emitQuad(QUAD_NOP, "", "", ""));
    if (!parseExpression()) {
        error("Expected expression");
        return false;
    }
    
    semantic.actionAssignment(lhs, rhs);
    
    if (!match(DELIM_SEMICOLON)) {
        error("Expected ;");
        return false;
    }
    
    return true;
}

bool Parser::parseReturnStatement() {
    // return [Expr] ;
    if (!match(KW_RETURN)) {
        return false;
    }
    
    std::string value = "";
    if (!check(DELIM_SEMICOLON)) {
        parseExpression();
    }
    
    semantic.actionReturn(value);
    
    if (!match(DELIM_SEMICOLON)) {
        error("Expected ;");
        return false;
    }
    
    return true;
}

bool Parser::parseExpressionStatement() {
    return parseExpression();
}

bool Parser::parseExpression() {
    return parseLogicalOr();
}

bool Parser::parseLogicalOr() {
    if (!parseLogicalAnd()) {
        return false;
    }
    
    while (check(OP_OR)) {
        advance();
        std::string left = std::to_string(semantic.getQuadCount());
        parseLogicalAnd();
        semantic.actionBinaryOp("||", std::to_string(semantic.getQuadCount() - 1), 
                               std::to_string(semantic.getQuadCount()));
    }
    
    return true;
}

bool Parser::parseLogicalAnd() {
    if (!parseEquality()) {
        return false;
    }
    
    while (check(OP_AND)) {
        advance();
        parseEquality();
        semantic.actionBinaryOp("&&", std::to_string(semantic.getQuadCount() - 1), 
                               std::to_string(semantic.getQuadCount()));
    }
    
    return true;
}

bool Parser::parseEquality() {
    if (!parseRelational()) {
        return false;
    }
    
    while (check(OP_EQ) || check(OP_NE)) {
        std::string op = currentToken.value;
        advance();
        parseRelational();
        semantic.actionBinaryOp(op, std::to_string(semantic.getQuadCount() - 1), 
                               std::to_string(semantic.getQuadCount()));
    }
    
    return true;
}

bool Parser::parseRelational() {
    if (!parseAdditive()) {
        return false;
    }
    
    while (check(OP_LT) || check(OP_LE) || check(OP_GT) || check(OP_GE)) {
        std::string op = currentToken.value;
        advance();
        parseAdditive();
        semantic.actionBinaryOp(op, std::to_string(semantic.getQuadCount() - 1), 
                               std::to_string(semantic.getQuadCount()));
    }
    
    return true;
}

bool Parser::parseAdditive() {
    if (!parseMultiplicative()) {
        return false;
    }
    
    while (check(OP_PLUS) || check(OP_MINUS)) {
        std::string op = currentToken.value;
        advance();
        parseMultiplicative();
        semantic.actionBinaryOp(op, std::to_string(semantic.getQuadCount() - 1), 
                               std::to_string(semantic.getQuadCount()));
    }
    
    return true;
}

bool Parser::parseMultiplicative() {
    if (!parseUnary()) {
        return false;
    }
    
    while (check(OP_MUL) || check(OP_DIV) || check(OP_MOD)) {
        std::string op = currentToken.value;
        advance();
        parseUnary();
        semantic.actionBinaryOp(op, std::to_string(semantic.getQuadCount() - 1), 
                               std::to_string(semantic.getQuadCount()));
    }
    
    return true;
}

bool Parser::parseUnary() {
    if (check(OP_NOT) || check(OP_MINUS)) {
        std::string op = currentToken.value;
        advance();
        parseUnary();
        semantic.actionUnaryOp(op, std::to_string(semantic.getQuadCount() - 1));
        return true;
    }
    
    return parsePrimary();
}

bool Parser::parsePrimary() {
    if (match(ID)) {
        std::string id = tokens[tokenIndex - 1].value;
        semantic.actionIdentifier(id);
        return true;
    }
    
    if (match(INT_CONST)) {
        semantic.actionConstant(tokens[tokenIndex - 1].value, DT_INT);
        return true;
    }
    
    if (match(FLOAT_CONST)) {
        semantic.actionConstant(tokens[tokenIndex - 1].value, DT_FLOAT);
        return true;
    }
    
    if (match(CHAR_CONST)) {
        semantic.actionConstant(tokens[tokenIndex - 1].value, DT_CHAR);
        return true;
    }
    
    if (match(STRING_CONST)) {
        semantic.actionConstant(tokens[tokenIndex - 1].value, DT_STRING);
        return true;
    }
    
    if (match(DELIM_LPAREN)) {
        if (!parseExpression()) {
            error("Expected expression");
            return false;
        }
        if (!match(DELIM_RPAREN)) {
            error("Expected )");
            return false;
        }
        return true;
    }
    
    return false;
}

bool Parser::parseFunctionCall() {
    // ID ( ArgList )
    if (!check(ID)) {
        return false;
    }
    
    std::string funcName = currentToken.value;
    advance();
    
    if (!match(DELIM_LPAREN)) {
        return false;
    }
    
    std::vector<std::string> args;
    if (!check(DELIM_RPAREN)) {
        args = parseArgumentList();
    }
    
    semantic.actionFunctionCall(funcName, args);
    
    if (!match(DELIM_RPAREN)) {
        error("Expected )");
        return false;
    }
    
    return true;
}

bool Parser::parseArrayAccess() {
    // ID [ Expr ]
    if (!check(ID)) {
        return false;
    }
    
    std::string arrayName = currentToken.value;
    advance();
    
    if (!match(DELIM_LBRACKET)) {
        return false;
    }
    
    parseExpression();
    
    semantic.actionArrayAccess(arrayName, std::to_string(semantic.getQuadCount() - 1));
    
    if (!match(DELIM_RBRACKET)) {
        error("Expected ]");
        return false;
    }
    
    return true;
}

bool Parser::parseStructMember() {
    // ID . ID
    if (!check(ID)) {
        return false;
    }
    
    std::string structName = currentToken.value;
    advance();
    
    if (!match(DELIM_DOT)) {
        return false;
    }
    
    if (!check(ID)) {
        error("Expected member name");
        return false;
    }
    
    std::string memberName = currentToken.value;
    advance();
    
    semantic.actionStructMember(structName, memberName);
    
    return true;
}

std::string Parser::parseType() {
    if (check(KW_INT)) {
        advance();
        return "int";
    } else if (check(KW_FLOAT)) {
        advance();
        return "float";
    } else if (check(KW_CHAR)) {
        advance();
        return "char";
    } else if (check(KW_STRING)) {
        advance();
        return "string";
    } else if (check(KW_VOID)) {
        advance();
        return "void";
    }
    
    return "";
}

std::vector<std::string> Parser::parseParameterList() {
    std::vector<std::string> params;
    
    std::string type = parseType();
    if (check(ID)) {
        params.push_back(currentToken.value);
        advance();
    }
    
    while (match(DELIM_COMMA)) {
        type = parseType();
        if (check(ID)) {
            params.push_back(currentToken.value);
            advance();
        }
    }
    
    return params;
}

std::vector<std::string> Parser::parseArgumentList() {
    std::vector<std::string> args;
    
    parseExpression();
    args.push_back(std::to_string(semantic.getQuadCount() - 1));
    
    while (match(DELIM_COMMA)) {
        parseExpression();
        args.push_back(std::to_string(semantic.getQuadCount() - 1));
    }
    
    return args;
}


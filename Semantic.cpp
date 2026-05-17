#include "Semantic.h"
#include <iostream>
#include <sstream>

Semantic::Semantic(SymbolTable& symTable)
    : symTable(symTable), nextQuadIndex(0), tempVarCount(0), labelCount(0) {
}

Semantic::~Semantic() {
}

int Semantic::emitQuad(QuadOp op, const std::string& arg1,
                       const std::string& arg2, const std::string& result) {
    Quad q;
    q.op = op;
    q.arg1 = arg1;
    q.arg2 = arg2;
    q.result = result;
    q.index = quads.size();
    
    quads.push_back(q);
    return quads.size() - 1;
}

void Semantic::patchQuad(int index, const std::string& newResult) {
    if (index >= 0 && index < (int)quads.size()) {
        quads[index].result = newResult;
    }
}

std::string Semantic::generateTempVar() {
    return "T" + std::to_string(tempVarCount++);
}

std::string Semantic::generateLabel() {
    return "L" + std::to_string(labelCount++);
}

void Semantic::clear() {
    quads.clear();
    nextQuadIndex = 0;
    tempVarCount = 0;
    labelCount = 0;
}

void Semantic::printQuads() const {
    std::cout << "\n========== Quadruples ==========" << std::endl;
    for (size_t i = 0; i < quads.size(); i++) {
        std::cout << i << ": ";
        std::cout << getQuadOpString(quads[i].op) << " ";
        std::cout << quads[i].arg1 << " ";
        std::cout << quads[i].arg2 << " ";
        std::cout << quads[i].result << std::endl;
    }
    std::cout << "================================\n" << std::endl;
}

// ==================== 缈昏瘧鏂囨硶鍔ㄤ綔 ====================

void Semantic::actionVarDeclaration(const std::string& type, const std::string& name) {
    // 灏嗙被鍨嬪瓧绗︿覆杞崲涓篋ataType
    DataType dt = DT_INT;
    if (type == "float") dt = DT_FLOAT;
    else if (type == "char") dt = DT_CHAR;
    else if (type == "string") dt = DT_STRING;
    
    Type t;
    t.baseType = dt;
    t.arraySize = 0;
    
    symTable.insertSymbol(name, SK_VAR, t);
}

void Semantic::actionArrayDeclaration(const std::string& type, const std::string& name, int size) {
    DataType dt = DT_INT;
    if (type == "float") dt = DT_FLOAT;
    else if (type == "char") dt = DT_CHAR;
    else if (type == "string") dt = DT_STRING;
    
    Type t;
    t.baseType = DT_ARRAY;
    t.arraySize = size;
    
    symTable.insertSymbol(name, SK_ARRAY, t);
}

void Semantic::actionStructDeclaration(const std::string& name) {
    Type t;
    t.baseType = DT_STRUCT;
    
    symTable.insertSymbol(name, SK_STRUCT, t);
}

void Semantic::actionFuncDeclaration(const std::string& returnType, const std::string& name) {
    DataType returnDt = DT_INT;
    if (returnType == "float") returnDt = DT_FLOAT;
    else if (returnType == "void") returnDt = DT_VOID;
    else if (returnType == "char") returnDt = DT_CHAR;
    
    Type t;
    t.baseType = DT_FUNCTION;
    t.returnType = std::make_shared<Type>();
    t.returnType->baseType = returnDt;
    
    symTable.insertSymbol(name, SK_FUNCTION, t);
}

void Semantic::actionFuncDefStart(const std::string& funcName) {
    symTable.enterScope();
    emitQuad(QUAD_FUNC_DEF, funcName, "", "");
}

void Semantic::actionFuncDefEnd(const std::string& funcName) {
    emitQuad(QUAD_FUNC_END, funcName, "", "");
    symTable.exitScope();
}

void Semantic::actionIfStart(const std::string& cond) {
    // If鏉′欢澶勭悊
}

void Semantic::actionIfElse(int ifAddr) {
    // 鐢熸垚鏃犳潯浠惰烦杞埌If鍚?
    emitQuad(QUAD_GOTO, std::to_string(ifAddr), "", "");
}

void Semantic::actionIfEnd(int ifAddr, int elseAddr) {
    // 鍥炲～If璇彞鐨勬潯浠惰烦杞?
}

void Semantic::actionWhileStart() {
    // While寰幆寮€濮?
}

void Semantic::actionWhileCondition(const std::string& cond) {
    // While鏉′欢澶勭悊
}

void Semantic::actionWhileEnd(int loopStart, int loopExit) {
    // 鐢熸垚鍥炲埌寰幆寮€濮嬬殑璺宠浆
    emitQuad(QUAD_GOTO, std::to_string(loopStart), "", "");
}

void Semantic::actionAssignment(const std::string& lhs, const std::string& rhs) {
    emitQuad(QUAD_ASSIGN, rhs, "", lhs);
}

void Semantic::actionArrayAssignment(const std::string& array, const std::string& index, const std::string& value) {
    emitQuad(QUAD_ASSIGN_ARRAY, value, index, array);
}

void Semantic::actionReturn(const std::string& value) {
    emitQuad(QUAD_RETURN, value, "", "");
}

std::string Semantic::actionBinaryOp(const std::string& op, const std::string& left, const std::string& right) {
    std::string result = generateTempVar();
    
    QuadOp qop = stringToQuadOp(op);
    emitQuad(qop, left, right, result);
    
    return result;
}

std::string Semantic::actionUnaryOp(const std::string& op, const std::string& operand) {
    std::string result = generateTempVar();
    
    if (op == "!") {
        emitQuad(QUAD_NOT, operand, "", result);
    } else if (op == "-") {
        emitQuad(QUAD_NEG, operand, "", result);
    }
    
    return result;
}

std::string Semantic::actionFunctionCall(const std::string& funcName, const std::vector<std::string>& args) {
    std::string result = generateTempVar();
    
    for (const auto& arg : args) {
        emitQuad(QUAD_PARAM, arg, "", "");
    }
    
    emitQuad(QUAD_CALL, funcName, std::to_string(args.size()), result);
    
    return result;
}

std::string Semantic::actionArrayAccess(const std::string& array, const std::string& index) {
    std::string result = generateTempVar();
    emitQuad(QUAD_ARRAY_INDEX, array, index, result);
    return result;
}

std::string Semantic::actionStructMember(const std::string& struct_, const std::string& member) {
    std::string result = generateTempVar();
    emitQuad(QUAD_STRUCT_MEMBER, struct_, member, result);
    return result;
}

std::string Semantic::actionIdentifier(const std::string& name) {
    return name;
}

std::string Semantic::actionConstant(const std::string& value, DataType type) {
    int constIdx = symTable.insertConstant(type, value);
    return "C" + std::to_string(constIdx);
}

bool Semantic::typeCheck(const std::string& expr1, const std::string& expr2, const std::string& op) {
    // 绠€鍗曠殑绫诲瀷妫€鏌ュ疄鐜?
    return true;
}

Type Semantic::getExpressionType(const std::string& expr) {
    Type t;
    t.baseType = DT_INT;  // 榛樿绫诲瀷
    return t;
}

QuadOp Semantic::stringToQuadOp(const std::string& op) {
    if (op == "+") return QUAD_ADD;
    else if (op == "-") return QUAD_SUB;
    else if (op == "*") return QUAD_MUL;
    else if (op == "/") return QUAD_DIV;
    else if (op == "%") return QUAD_MOD;
    else if (op == "==") return QUAD_EQ;
    else if (op == "!=") return QUAD_NE;
    else if (op == "<") return QUAD_LT;
    else if (op == "<=") return QUAD_LE;
    else if (op == ">") return QUAD_GT;
    else if (op == ">=") return QUAD_GE;
    else if (op == "&&") return QUAD_AND;
    else if (op == "||") return QUAD_OR;
    
    return QUAD_NOP;
}

std::string Semantic::getQuadOpString(QuadOp op) const {
    switch (op) {
        case QUAD_ASSIGN: return "ASSIGN";
        case QUAD_ASSIGN_ARRAY: return "ASSIGN_ARRAY";
        case QUAD_ADD: return "ADD";
        case QUAD_SUB: return "SUB";
        case QUAD_MUL: return "MUL";
        case QUAD_DIV: return "DIV";
        case QUAD_MOD: return "MOD";
        case QUAD_NEG: return "NEG";
        case QUAD_EQ: return "EQ";
        case QUAD_NE: return "NE";
        case QUAD_LT: return "LT";
        case QUAD_LE: return "LE";
        case QUAD_GT: return "GT";
        case QUAD_GE: return "GE";
        case QUAD_AND: return "AND";
        case QUAD_OR: return "OR";
        case QUAD_NOT: return "NOT";
        case QUAD_LABEL: return "LABEL";
        case QUAD_GOTO: return "GOTO";
        case QUAD_IFGOTO: return "IFGOTO";
        case QUAD_IFNOTGOTO: return "IFNOTGOTO";
        case QUAD_CALL: return "CALL";
        case QUAD_PARAM: return "PARAM";
        case QUAD_RETURN: return "RETURN";
        case QUAD_FUNC_DEF: return "FUNC_DEF";
        case QUAD_FUNC_END: return "FUNC_END";
        case QUAD_ARRAY_INDEX: return "ARRAY_INDEX";
        case QUAD_STRUCT_MEMBER: return "STRUCT_MEMBER";
        case QUAD_NOP: return "NOP";
        case QUAD_EXIT: return "EXIT";
        default: return "UNKNOWN";
    }
}


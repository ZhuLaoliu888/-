#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "Global.h"
#include "SymTable.h"
#include <vector>
#include <stack>

// ==================== 璇箟鍒嗘瀽涓庝腑闂翠唬鐮佺敓鎴?====================
class Semantic {
private:
    SymbolTable& symTable;
    std::vector<Quad> quads;         // 鍥涘厓寮忓簭鍒?
    int nextQuadIndex;
    int tempVarCount;
    int labelCount;
    
    // 宓屽缁撴瀯璺熻釜
    std::stack<int> loopLabelStack;  // for break/continue
    std::stack<std::string> contextStack;  // 褰撳墠涓婁笅鏂?
    
public:
    Semantic(SymbolTable& symTable);
    ~Semantic();
    
    // 鍥涘厓寮忔搷浣?
    int emitQuad(QuadOp op, const std::string& arg1, 
                const std::string& arg2, const std::string& result);
    void patchQuad(int index, const std::string& newResult);
    std::string generateTempVar();
    std::string generateLabel();
    
    // 鑾峰彇鍥涘厓寮?
    const std::vector<Quad>& getQuads() const { return quads; }
    std::vector<Quad>& getQuads() { return quads; }
    int getQuadCount() const { return quads.size(); }
    
    // 娓呯┖
    void clear();
    
    // 鎵撳嵃鍥涘厓寮?
    void printQuads() const;
    
    // ==================== 缈昏瘧鏂囨硶鍔ㄤ綔 ====================
    
    // 澹版槑澶勭悊
    void actionVarDeclaration(const std::string& type, const std::string& name);
    void actionArrayDeclaration(const std::string& type, const std::string& name, int size);
    void actionStructDeclaration(const std::string& name);
    void actionFuncDeclaration(const std::string& returnType, const std::string& name);
    void actionFuncDefStart(const std::string& funcName);
    void actionFuncDefEnd(const std::string& funcName);
    
    // 璇彞澶勭悊
    void actionIfStart(const std::string& cond);
    void actionIfElse(int ifAddr);
    void actionIfEnd(int ifAddr, int elseAddr);
    void actionWhileStart();
    void actionWhileCondition(const std::string& cond);
    void actionWhileEnd(int loopStart, int loopExit);
    
    void actionAssignment(const std::string& lhs, const std::string& rhs);
    void actionArrayAssignment(const std::string& array, const std::string& index, const std::string& value);
    void actionReturn(const std::string& value);
    
    // 琛ㄨ揪寮忓鐞?
    std::string actionBinaryOp(const std::string& op, const std::string& left, const std::string& right);
    std::string actionUnaryOp(const std::string& op, const std::string& operand);
    std::string actionFunctionCall(const std::string& funcName, const std::vector<std::string>& args);
    std::string actionArrayAccess(const std::string& array, const std::string& index);
    std::string actionStructMember(const std::string& struct_, const std::string& member);
    
    // 甯告暟鍜屾爣璇嗙
    std::string actionIdentifier(const std::string& name);
    std::string actionConstant(const std::string& value, DataType type);
    
    // 绫诲瀷妫€鏌?
    bool typeCheck(const std::string& expr1, const std::string& expr2, const std::string& op);
    Type getExpressionType(const std::string& expr);
    
private:
    QuadOp stringToQuadOp(const std::string& op);
    std::string getQuadOpString(QuadOp op) const;
};

#endif


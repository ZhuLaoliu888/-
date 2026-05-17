#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "Global.h"
#include "Semantic.h"
#include <vector>
#include <set>
#include <map>
#include <memory>

// ==================== 鍩烘湰鍧楀畾涔?====================
struct BasicBlock {
    int id;
    std::vector<int> quadIndices;  // 鍥涘厓寮忕储寮?
    std::set<int> successors;      // 鍚庨┍鍩烘湰鍧桰D
    std::set<int> predecessors;    // 鍓嶉┍鍩烘湰鍧桰D
    std::set<std::string> liveIn;  // 娲昏穬鍙橀噺(鍏?
    std::set<std::string> liveOut; // 娲昏穬鍙橀噺(鍑?
};

// ==================== 鎺у埗娴佸浘 ====================
class ControlFlowGraph {
private:
    std::vector<BasicBlock> blocks;
    std::map<int, int> blockMap;  // 鍥涘厓寮忕储寮?-> 鍩烘湰鍧桰D
    
public:
    ControlFlowGraph();
    
    // 鍩烘湰鍧楃鐞?
    void addBlock(const BasicBlock& block);
    BasicBlock* getBlock(int id);
    const std::vector<BasicBlock>& getBlocks() const { return blocks; }
    
    // 鏋勫缓CFG
    static ControlFlowGraph* buildFromQuads(const std::vector<Quad>& quads);
    
    // 娲昏穬鍒嗘瀽
    void computeLiveVariables();
    
    // 杈撳嚭
    void print() const;
    
private:
    void computeLiveVariablesRound();
    std::set<std::string> getUseSet(const Quad& quad);
    std::set<std::string> getDefSet(const Quad& quad);
};

// ==================== 浼樺寲鍣?====================
class Optimizer {
private:
    std::vector<Quad> quads;
    std::unique_ptr<ControlFlowGraph> cfg;
    int optimizationLevel;  // 0: None, 1: Basic, 2: Aggressive
    
public:
    Optimizer(int level = 1);
    ~Optimizer();
    
    // 璁剧疆浼樺寲绾у埆
    void setOptimizationLevel(int level) { optimizationLevel = level; }
    
    // 浼樺寲涓诲嚱鏁?
    void optimize(const std::vector<Quad>& input, std::vector<Quad>& output);
    
    // 鑾峰彇浼樺寲缁撴灉
    const std::vector<Quad>& getOptimizedQuads() const { return quads; }
    
    // 杈撳嚭浼樺寲淇℃伅
    void printOptimizedQuads() const;
    
private:
    // 鍚勭浼樺寲PASS
    void constantFolding();           // 甯稿€兼姌鍙?
    void commonSubexprElimination();  // 鍏叡瀛愯〃杈惧紡娑堥櫎
    void deadCodeElimination();       // 姝讳唬鐮佹秷闄?
    void loopOptimization();          // 寰幆浼樺寲
    void copyPropagation();           // 澶嶅埗浼犳挱
    
    // 杈呭姪鍑芥暟
    bool isConstant(const std::string& val) const;
    int evaluateConstant(const Quad& quad, const std::string& op);
    void removeUnusedQuads(const std::set<int>& liveQuads);
    
    // 杈呭姪鍑芥暟
    std::string quadToString(const Quad& quad) const;
};

#endif


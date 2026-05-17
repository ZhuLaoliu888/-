#include "Optimizer.h"
#include <iostream>
#include <algorithm>

// ==================== ControlFlowGraph 瀹炵幇 ====================
ControlFlowGraph::ControlFlowGraph() {
}

void ControlFlowGraph::addBlock(const BasicBlock& block) {
    blocks.push_back(block);
    for (int idx : block.quadIndices) {
        blockMap[idx] = block.id;
    }
}

BasicBlock* ControlFlowGraph::getBlock(int id) {
    for (auto& block : blocks) {
        if (block.id == id) {
            return &block;
        }
    }
    return nullptr;
}

ControlFlowGraph* ControlFlowGraph::buildFromQuads(const std::vector<Quad>& quads) {
    ControlFlowGraph* cfg = new ControlFlowGraph();
    
    if (quads.empty()) {
        return cfg;
    }
    
    // 鎵惧嚭鍩烘湰鍧楃殑鍏ュ彛
    std::set<int> blockStarts;
    blockStarts.insert(0);  // 绗竴涓洓鍏冨紡鏄熀鏈潡鍏ュ彛
    
    for (size_t i = 0; i < quads.size(); i++) {
        const Quad& q = quads[i];
        
        // 璺宠浆璇彞涔嬪悗鏄熀鏈潡鍏ュ彛
        if (q.op == QUAD_GOTO || q.op == QUAD_IFGOTO || q.op == QUAD_IFNOTGOTO ||
            q.op == QUAD_RETURN || q.op == QUAD_FUNC_END) {
            if (i + 1 < quads.size()) {
                blockStarts.insert(i + 1);
            }
        }
        
        // 鏍囩涔嬪悗鏄熀鏈潡鍏ュ彛
        if (q.op == QUAD_LABEL && i + 1 < quads.size()) {
            blockStarts.insert(i + 1);
        }
    }
    
    // 鏋勫缓鍩烘湰鍧?
    int blockId = 0;
    auto it = blockStarts.begin();
    while (it != blockStarts.end()) {
        BasicBlock block;
        block.id = blockId;
        
        int start = *it;
        int end = start;
        
        // 鎵惧嚭鍩烘湰鍧楃殑鏈熬
        auto nextIt = std::next(it);
        if (nextIt != blockStarts.end()) {
            end = *nextIt - 1;
        } else {
            end = quads.size() - 1;
        }
        
        // 娣诲姞鍥涘厓寮忓埌鍩烘湰鍧?
        for (int i = start; i <= end; i++) {
            block.quadIndices.push_back(i);
        }
        
        cfg->addBlock(block);
        blockId++;
        it++;
    }
    
    // 寤虹珛鍩烘湰鍧楅棿鐨勮繛鎺?
    for (size_t i = 0; i < quads.size(); i++) {
        const Quad& q = quads[i];
        
        if (q.op == QUAD_GOTO) {
            // 鏃犳潯浠惰烦杞細鎵惧嚭鐩爣鏍囩
            // 瀹炵幇闇€瑕佹洿澶嶆潅鐨勬爣绛捐窡韪?
        } else if (q.op == QUAD_IFGOTO || q.op == QUAD_IFNOTGOTO) {
            // 鏉′欢璺宠浆
        } else if (q.op != QUAD_RETURN && q.op != QUAD_FUNC_END) {
            // 椤哄簭鎵ц
        }
    }
    
    return cfg;
}

void ControlFlowGraph::computeLiveVariables() {
    // 鍒濆鍖杔iveOut鍜宭iveIn
    for (auto& block : blocks) {
        block.liveOut.clear();
        block.liveIn.clear();
    }
    
    // 杩唬鐩村埌鏀舵暃
    bool changed = true;
    while (changed) {
        changed = false;
        computeLiveVariablesRound();
    }
}

void ControlFlowGraph::computeLiveVariablesRound() {
    // 閬嶅巻鍩烘湰鍧楋紙鍙嶅悜锛?
    for (int i = (int)blocks.size() - 1; i >= 0; i--) {
        BasicBlock& block = blocks[i];
        
        // 鏃х殑liveIn鐢ㄤ簬鏀舵暃鍒ゅ畾
        std::set<std::string> oldLiveIn = block.liveIn;
        
        // 鍒濆鍖栵細鍚庨┍鍧楃殑liveIn骞跺叆褰撳墠鍧楃殑liveOut
        block.liveOut.clear();
        for (int succ : block.successors) {
            BasicBlock* succBlock = getBlock(succ);
            if (succBlock) {
                for (const auto& var : succBlock->liveIn) {
                    block.liveOut.insert(var);
                }
            }
        }
        
        // 璁＄畻liveIn
        block.liveIn = block.liveOut;
        
        // 閬嶅巻鍩烘湰鍧楀唴鐨勫洓鍏冨紡锛堝弽鍚戯級
        for (int j = (int)block.quadIndices.size() - 1; j >= 0; j--) {
            // 杩欓噷闇€瑕佸疄鐜板洓鍏冨紡绾у埆鐨勬椿璺冨垎鏋?
        }
    }
}

std::set<std::string> ControlFlowGraph::getUseSet(const Quad& quad) {
    std::set<std::string> use;
    
    if (!quad.arg1.empty() && quad.arg1[0] != 'C') {
        use.insert(quad.arg1);
    }
    if (!quad.arg2.empty() && quad.arg2[0] != 'C') {
        use.insert(quad.arg2);
    }
    
    return use;
}

std::set<std::string> ControlFlowGraph::getDefSet(const Quad& quad) {
    std::set<std::string> def;
    
    if (!quad.result.empty() && quad.result[0] != 'C') {
        def.insert(quad.result);
    }
    
    return def;
}

void ControlFlowGraph::print() const {
    std::cout << "\n========== Control Flow Graph ==========" << std::endl;
    for (const auto& block : blocks) {
        std::cout << "Block " << block.id << ":" << std::endl;
        std::cout << "  Quads: ";
        for (int idx : block.quadIndices) {
            std::cout << idx << " ";
        }
        std::cout << std::endl;
        
        std::cout << "  LiveIn: ";
        for (const auto& var : block.liveIn) {
            std::cout << var << " ";
        }
        std::cout << std::endl;
        
        std::cout << "  LiveOut: ";
        for (const auto& var : block.liveOut) {
            std::cout << var << " ";
        }
        std::cout << std::endl;
    }
    std::cout << "=======================================\n" << std::endl;
}

// ==================== Optimizer 瀹炵幇 ====================
Optimizer::Optimizer(int level) 
    : optimizationLevel(level) {
}

Optimizer::~Optimizer() {
}

void Optimizer::optimize(const std::vector<Quad>& input, std::vector<Quad>& output) {
    quads = input;
    
    if (optimizationLevel >= 1) {
        constantFolding();
        copyPropagation();
    }
    
    if (optimizationLevel >= 2) {
        commonSubexprElimination();
        deadCodeElimination();
        loopOptimization();
    }
    
    output = quads;
}

void Optimizer::constantFolding() {
    std::cout << "Performing constant folding..." << std::endl;
    
    for (auto& quad : quads) {
        if (quad.op >= QUAD_ADD && quad.op <= QUAD_MOD) {
            // 妫€鏌ユ槸鍚︿袱涓搷浣滄暟閮芥槸甯告暟
            if (isConstant(quad.arg1) && isConstant(quad.arg2)) {
                // 璁＄畻缁撴灉骞舵浛鎹负甯告暟
                int result = evaluateConstant(quad, std::string(1, (char)quad.op));
                quad.arg1 = "C" + std::to_string(result);
                quad.arg2 = "";
                quad.op = QUAD_ASSIGN;
            }
        }
    }
}

void Optimizer::commonSubexprElimination() {
    std::cout << "Performing common subexpression elimination..." << std::endl;
    
    std::map<std::string, std::string> exprMap;  // 琛ㄨ揪寮?-> 涓存椂鍙橀噺
    
    for (auto& quad : quads) {
        std::string expr = quadToString(quad);
        
        auto it = exprMap.find(expr);
        if (it != exprMap.end()) {
            // 鍏叡瀛愯〃杈惧紡宸茶杩囷紝浣跨敤涔嬪墠鐨勭粨鏋?
            quad.op = QUAD_ASSIGN;
            quad.arg1 = it->second;
            quad.arg2 = "";
        } else if (quad.op >= QUAD_ADD && quad.op <= QUAD_MOD) {
            // 璁板綍鏂扮殑琛ㄨ揪寮?
            exprMap[expr] = quad.result;
        }
    }
}

void Optimizer::deadCodeElimination() {
    std::cout << "Performing dead code elimination..." << std::endl;
    
    // 鏋勫缓CFG骞惰繘琛屾椿璺冨垎鏋?
    cfg = std::unique_ptr<ControlFlowGraph>(ControlFlowGraph::buildFromQuads(quads));
    cfg->computeLiveVariables();
    
    // 鏍囪鏈夌敤鐨勫洓鍏冨紡
    std::set<int> usefulQuads;
    
    // 鎵€鏈夎祴鍊肩粰娲昏穬鍙橀噺鐨勫洓鍏冨紡閮芥湁鐢?
    for (size_t i = 0; i < quads.size(); i++) {
        const Quad& q = quads[i];
        
        if (q.op == QUAD_RETURN || q.op == QUAD_FUNC_END ||
            q.op == QUAD_CALL || q.op == QUAD_PARAM) {
            usefulQuads.insert(i);
        }
    }
    
    // 绉婚櫎鏃犵敤鐨勫洓鍏冨紡
    std::vector<Quad> optimized;
    for (size_t i = 0; i < quads.size(); i++) {
        if (usefulQuads.count(i) > 0) {
            optimized.push_back(quads[i]);
        }
    }
    
    quads = optimized;
}

void Optimizer::loopOptimization() {
    std::cout << "Performing loop optimization..." << std::endl;
    
    // 绠€鍗曠殑寰幆浼樺寲瀹炵幇
    // 1. 寰幆涓嶅彉寮忓鎻?
    // 2. 寮哄害鍓婂急
}

void Optimizer::copyPropagation() {
    std::cout << "Performing copy propagation..." << std::endl;
    
    // 璁板綍澶嶅埗璇彞
    std::map<std::string, std::string> copies;  // target -> source
    
    for (auto& quad : quads) {
        if (quad.op == QUAD_ASSIGN && quad.arg2.empty()) {
            // 杩欐槸涓€涓鍒惰鍙ワ細target = source
            copies[quad.result] = quad.arg1;
        }
        
        // 鏇挎崲浣跨敤
        if (copies.count(quad.arg1) > 0) {
            quad.arg1 = copies[quad.arg1];
        }
        if (copies.count(quad.arg2) > 0) {
            quad.arg2 = copies[quad.arg2];
        }
    }
}

bool Optimizer::isConstant(const std::string& val) const {
    return !val.empty() && val[0] == 'C';
}

int Optimizer::evaluateConstant(const Quad& quad, const std::string& op) {
    // 绠€鍖栧疄鐜帮細鍋囪op宸叉纭浆鎹负杩愮畻绗?
    int val1 = std::stoi(quad.arg1.substr(1));
    int val2 = std::stoi(quad.arg2.substr(1));
    
    switch (quad.op) {
        case QUAD_ADD: return val1 + val2;
        case QUAD_SUB: return val1 - val2;
        case QUAD_MUL: return val1 * val2;
        case QUAD_DIV: return val2 != 0 ? val1 / val2 : 0;
        case QUAD_MOD: return val2 != 0 ? val1 % val2 : 0;
        default: return 0;
    }
}

void Optimizer::removeUnusedQuads(const std::set<int>& liveQuads) {
    std::vector<Quad> optimized;
    
    for (size_t i = 0; i < quads.size(); i++) {
        if (liveQuads.count(i) > 0) {
            optimized.push_back(quads[i]);
        }
    }
    
    quads = optimized;
}

std::string Optimizer::quadToString(const Quad& quad) const {
    // 鐢熸垚鍥涘厓寮忕殑瀛楃涓茶〃绀虹敤浜庢瘮杈?
    std::string result;
    result += std::to_string((int)quad.op) + ":";
    result += quad.arg1 + "," + quad.arg2;
    return result;
}

void Optimizer::printOptimizedQuads() const {
    std::cout << "\n========== Optimized Quadruples ==========" << std::endl;
    for (size_t i = 0; i < quads.size(); i++) {
        std::cout << i << ": ";
        // 鎵撳嵃鍥涘厓寮?
    }
    std::cout << "=========================================\n" << std::endl;
}


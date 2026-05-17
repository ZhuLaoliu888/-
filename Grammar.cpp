#include "Grammar.h"
#include <algorithm>

// ==================== Grammar 瀹炵幇 ====================
Grammar::Grammar() : nextProdId(0) {
}

Grammar::~Grammar() {
}

void Grammar::addProduction(const std::string& leftSide, const std::vector<std::string>& rightSide) {
    addNonTerminal(leftSide);
    
    Production prod;
    prod.id = nextProdId++;
    prod.leftSide = leftSide;
    prod.rightSide = rightSide;
    
    for (const auto& sym : rightSide) {
        if (sym[0] != '\'' && isNonTerminal(sym)) {
            // 宸叉槸闈炵粓缁撶
        } else if (sym[0] != '\'') {
            // 鍙兘闇€瑕佹坊鍔犱负缁堢粨绗?
            addTerminal(sym);
        }
    }
    
    productions.push_back(prod);
}

void Grammar::addNonTerminal(const std::string& nt) {
    nonTerminals.insert(nt);
}

void Grammar::addTerminal(const std::string& t) {
    if (!isNonTerminal(t)) {
        terminals.insert(t);
    }
}

bool Grammar::isNonTerminal(const std::string& symbol) const {
    return nonTerminals.count(symbol) > 0;
}

bool Grammar::isTerminal(const std::string& symbol) const {
    return terminals.count(symbol) > 0 || symbol[0] == '\'' || symbol == "$";
}

const Production* Grammar::getProduction(int id) const {
    for (const auto& prod : productions) {
        if (prod.id == id) {
            return &prod;
        }
    }
    return nullptr;
}

void Grammar::computeFirstSet() {
    // 鍒濆鍖朏IRST闆?
    for (const auto& nt : nonTerminals) {
        firstSet[nt] = std::set<std::string>();
    }
    
    for (const auto& t : terminals) {
        firstSet[t].insert(t);
    }
    
    // 杩唬鐩村埌鏀舵暃
    bool changed = true;
    while (changed) {
        changed = computeFirstSetRound();
    }
}

bool Grammar::computeFirstSetRound() {
    bool changed = false;
    
    for (const auto& prod : productions) {
        std::set<std::string> newFirst;
        bool allCanNull = true;
        
        for (const auto& sym : prod.rightSide) {
            if (isNonTerminal(sym)) {
                auto& symFirst = firstSet[sym];
                for (const auto& t : symFirst) {
                    if (t != "epsilon") {
                        if (newFirst.insert(t).second) {
                            changed = true;
                        }
                    }
                }
                if (symFirst.count("epsilon") == 0) {
                    allCanNull = false;
                    break;
                }
            } else {
                if (newFirst.insert(sym).second) {
                    changed = true;
                }
                allCanNull = false;
                break;
            }
        }
        
        if (allCanNull) {
            if (newFirst.insert("epsilon").second) {
                changed = true;
            }
        }
        
        for (const auto& t : newFirst) {
            if (firstSet[prod.leftSide].insert(t).second) {
                changed = true;
            }
        }
    }
    
    return changed;
}

std::set<std::string> Grammar::getFirstSet(const std::string& symbol) {
    auto it = firstSet.find(symbol);
    if (it != firstSet.end()) {
        return it->second;
    }
    return std::set<std::string>();
}

std::set<std::string> Grammar::getFirstSetOfSequence(const std::vector<std::string>& sequence) {
    std::set<std::string> result;
    
    bool allCanNull = true;
    for (const auto& sym : sequence) {
        auto symFirst = getFirstSet(sym);
        for (const auto& t : symFirst) {
            if (t != "epsilon") {
                result.insert(t);
            }
        }
        if (symFirst.count("epsilon") == 0) {
            allCanNull = false;
            break;
        }
    }
    
    if (allCanNull) {
        result.insert("epsilon");
    }
    
    return result;
}

void Grammar::computeFollowSet() {
    // 鍒濆鍖朏OLLOW闆?
    for (const auto& nt : nonTerminals) {
        followSet[nt] = std::set<std::string>();
    }
    
    // 寮€濮嬬鍙风殑FOLLOW闆嗗寘鍚?
    if (!nonTerminals.empty()) {
        followSet[*nonTerminals.begin()].insert("$");
    }
    
    // 杩唬鐩村埌鏀舵暃
    bool changed = true;
    while (changed) {
        changed = computeFollowSetRound();
    }
}

bool Grammar::computeFollowSetRound() {
    bool changed = false;
    
    for (const auto& prod : productions) {
        for (size_t i = 0; i < prod.rightSide.size(); i++) {
            const auto& sym = prod.rightSide[i];
            
            if (isNonTerminal(sym)) {
                // 鑾峰彇绗﹀彿鍚庨潰鐨凢IRST闆?
                std::vector<std::string> after(prod.rightSide.begin() + i + 1, prod.rightSide.end());
                auto afterFirst = getFirstSetOfSequence(after);
                
                for (const auto& t : afterFirst) {
                    if (t != "epsilon") {
                        if (followSet[sym].insert(t).second) {
                            changed = true;
                        }
                    }
                }
                
                if (afterFirst.count("epsilon") > 0) {
                    for (const auto& t : followSet[prod.leftSide]) {
                        if (followSet[sym].insert(t).second) {
                            changed = true;
                        }
                    }
                }
            }
        }
    }
    
    return changed;
}

std::set<std::string> Grammar::getFollowSet(const std::string& nonTerminal) {
    auto it = followSet.find(nonTerminal);
    if (it != followSet.end()) {
        return it->second;
    }
    return std::set<std::string>();
}

void Grammar::computeSelectSet() {
    // SELECT(A -> alpha) = FIRST(alpha) 濡傛灉alpha涓嶈兘鎺ㄥ鍑篹psilon
    // SELECT(A -> alpha) = (FIRST(alpha) - {epsilon}) 鈭?FOLLOW(A) 濡傛灉alpha鑳芥帹瀵煎嚭epsilon
    
    for (auto& prod : productions) {
        std::set<std::string> selectSet;
        auto firstAlpha = getFirstSetOfSequence(prod.rightSide);
        
        for (const auto& t : firstAlpha) {
            if (t != "epsilon") {
                selectSet.insert(t);
            }
        }
        
        if (firstAlpha.count("epsilon") > 0) {
            auto followSet = getFollowSet(prod.leftSide);
            for (const auto& t : followSet) {
                selectSet.insert(t);
            }
        }
        
        this->selectSet[prod.leftSide] = selectSet;
    }
}

std::set<std::string> Grammar::getSelectSet(int productionId) const {
    const Production* prod = getProduction(productionId);
    if (prod) {
        auto it = selectSet.find(prod->leftSide);
        if (it != selectSet.end()) {
            return it->second;
        }
    }
    return std::set<std::string>();
}

bool Grammar::isLL1() const {
    std::map<std::string, std::map<std::string, int>> table;
    
    for (const auto& prod : productions) {
        auto selectIt = selectSet.find(prod.leftSide);
        if (selectIt != selectSet.end()) {
            for (const auto& terminal : selectIt->second) {
                if (table[prod.leftSide][terminal] != 0 &&
                    table[prod.leftSide][terminal] != prod.id) {
                    return false;  // 鍐茬獊
                }
                table[prod.leftSide][terminal] = prod.id;
            }
        }
    }
    
    return true;
}

void Grammar::printGrammar() const {
    std::cout << "\n========== Grammar ==========" << std::endl;
    std::cout << "Productions:" << std::endl;
    for (const auto& prod : productions) {
        std::cout << prod.leftSide << " -> ";
        for (size_t i = 0; i < prod.rightSide.size(); i++) {
            if (i > 0) std::cout << " ";
            std::cout << prod.rightSide[i];
        }
        std::cout << std::endl;
    }
    std::cout << "============================\n" << std::endl;
}

void Grammar::printFirstSet() const {
    std::cout << "\n========== FIRST Sets ==========" << std::endl;
    for (const auto& pair : firstSet) {
        std::cout << "FIRST(" << pair.first << ") = { ";
        for (const auto& t : pair.second) {
            std::cout << t << " ";
        }
        std::cout << "}" << std::endl;
    }
    std::cout << "================================\n" << std::endl;
}

void Grammar::printFollowSet() const {
    std::cout << "\n========== FOLLOW Sets ==========" << std::endl;
    for (const auto& pair : followSet) {
        std::cout << "FOLLOW(" << pair.first << ") = { ";
        for (const auto& t : pair.second) {
            std::cout << t << " ";
        }
        std::cout << "}" << std::endl;
    }
    std::cout << "=================================\n" << std::endl;
}

void Grammar::printSelectSet() const {
    std::cout << "\n========== SELECT Sets ==========" << std::endl;
    for (const auto& pair : selectSet) {
        std::cout << "SELECT(" << pair.first << ") = { ";
        for (const auto& t : pair.second) {
            std::cout << t << " ";
        }
        std::cout << "}" << std::endl;
    }
    std::cout << "==================================\n" << std::endl;
}

Grammar* Grammar::createStandardGrammar() {
    Grammar* g = new Grammar();
    
    // 鏂囨硶瀹氫箟
    g->addProduction("Program", {"DeclList"});
    g->addProduction("DeclList", {"Decl", "DeclList"});
    g->addProduction("DeclList", {"Decl"});
    
    g->addProduction("Decl", {"VarDecl"});
    g->addProduction("Decl", {"FuncDecl"});
    g->addProduction("Decl", {"StructDecl"});
    
    // 鍙橀噺澹版槑
    g->addProduction("VarDecl", {"Type", "ID", ";"});
    g->addProduction("VarDecl", {"Type", "ID", "[", "NUM", "]", ";"});  // 鏁扮粍
    g->addProduction("Type", {"'int'"});
    g->addProduction("Type", {"'float'"});
    g->addProduction("Type", {"'char'"});
    g->addProduction("Type", {"'string'"});
    
    // 鍑芥暟澹版槑
    g->addProduction("FuncDecl", {"Type", "ID", "(", "ParamList", ")", "Block"});
    g->addProduction("FuncDecl", {"Type", "ID", "(", ")", "Block"});
    g->addProduction("ParamList", {"Param", ",", "ParamList"});
    g->addProduction("ParamList", {"Param"});
    g->addProduction("Param", {"Type", "ID"});
    
    // 缁撴瀯浣?
    g->addProduction("StructDecl", {"'struct'", "ID", "{", "FieldList", "}", ";"});
    g->addProduction("FieldList", {"Field", "FieldList"});
    g->addProduction("FieldList", {"Field"});
    g->addProduction("Field", {"Type", "ID", ";"});
    
    // 璇彞
    g->addProduction("Block", {"{", "StmtList", "}"});
    g->addProduction("StmtList", {"Stmt", "StmtList"});
    g->addProduction("StmtList", {"epsilon"});
    
    g->addProduction("Stmt", {"IfStmt"});
    g->addProduction("Stmt", {"WhileStmt"});
    g->addProduction("Stmt", {"AssignStmt"});
    g->addProduction("Stmt", {"Block"});
    g->addProduction("Stmt", {"ReturnStmt"});
    
    // If璇彞
    g->addProduction("IfStmt", {"'if'", "(", "Expr", ")", "Stmt"});
    g->addProduction("IfStmt", {"'if'", "(", "Expr", ")", "Stmt", "'else'", "Stmt"});
    
    // While璇彞
    g->addProduction("WhileStmt", {"'while'", "(", "Expr", ")", "Stmt"});
    
    // 璧嬪€艰鍙?
    g->addProduction("AssignStmt", {"ID", "=", "Expr", ";"});
    g->addProduction("AssignStmt", {"ID", "[", "Expr", "]", "=", "Expr", ";"});
    
    // Return璇彞
    g->addProduction("ReturnStmt", {"'return'", "Expr", ";"});
    g->addProduction("ReturnStmt", {"'return'", ";"});
    
    // 琛ㄨ揪寮?
    g->addProduction("Expr", {"LogicalOrExpr"});
    g->addProduction("LogicalOrExpr", {"LogicalAndExpr", "'||'", "LogicalOrExpr"});
    g->addProduction("LogicalOrExpr", {"LogicalAndExpr"});
    g->addProduction("LogicalAndExpr", {"EqualityExpr", "'&&'", "LogicalAndExpr"});
    g->addProduction("LogicalAndExpr", {"EqualityExpr"});
    g->addProduction("EqualityExpr", {"RelationalExpr", "EqualOp", "EqualityExpr"});
    g->addProduction("EqualityExpr", {"RelationalExpr"});
    g->addProduction("EqualOp", {"'=='"});
    g->addProduction("EqualOp", {"'!='"});
    g->addProduction("RelationalExpr", {"AddExpr", "RelOp", "RelationalExpr"});
    g->addProduction("RelationalExpr", {"AddExpr"});
    g->addProduction("RelOp", {"'<'"});
    g->addProduction("RelOp", {"'>'"});
    g->addProduction("RelOp", {"'<='"});
    g->addProduction("RelOp", {"'>='"});
    g->addProduction("AddExpr", {"MulExpr", "AddOp", "AddExpr"});
    g->addProduction("AddExpr", {"MulExpr"});
    g->addProduction("AddOp", {"'+'"});
    g->addProduction("AddOp", {"'-'"});
    g->addProduction("MulExpr", {"UnaryExpr", "MulOp", "MulExpr"});
    g->addProduction("MulExpr", {"UnaryExpr"});
    g->addProduction("MulOp", {"'*'"});
    g->addProduction("MulOp", {"'/'"});
    g->addProduction("MulOp", {"'%'"});
    g->addProduction("UnaryExpr", {"UnaryOp", "UnaryExpr"});
    g->addProduction("UnaryExpr", {"PrimaryExpr"});
    g->addProduction("UnaryOp", {"'!'"});
    g->addProduction("UnaryOp", {"'-'"});
    g->addProduction("PrimaryExpr", {"ID"});
    g->addProduction("PrimaryExpr", {"NUM"});
    g->addProduction("PrimaryExpr", {"'('", "Expr", "'"});
    g->addProduction("PrimaryExpr", {"ID", "(", "ArgList", ")"});
    g->addProduction("PrimaryExpr", {"ID", "(", ")"});
    g->addProduction("ArgList", {"Expr", ",", "ArgList"});
    g->addProduction("ArgList", {"Expr"});
    
    return g;
}

// ==================== LL1ParseTable 瀹炵幇 ====================
bool LL1ParseTable::build(const Grammar& grammar) {
    if (!grammar.isLL1()) {
        std::cerr << "Grammar is not LL(1)" << std::endl;
        return false;
    }
    
    for (const auto& prod : grammar.getProductions()) {
        auto selectSet = grammar.getSelectSet(prod.id);
        for (const auto& terminal : selectSet) {
            if (table[prod.leftSide][terminal] != 0) {
                std::cerr << "Conflict at [" << prod.leftSide << ", " << terminal << "]" << std::endl;
                return false;
            }
            table[prod.leftSide][terminal] = prod.id;
        }
    }
    
    return true;
}

int LL1ParseTable::query(const std::string& nonTerminal, const std::string& terminal) const {
    auto it1 = table.find(nonTerminal);
    if (it1 != table.end()) {
        auto it2 = it1->second.find(terminal);
        if (it2 != it1->second.end()) {
            return it2->second;
        }
    }
    return -1;  // 閿欒
}

void LL1ParseTable::print() const {
    std::cout << "\n========== LL(1) Parse Table ==========" << std::endl;
    for (const auto& row : table) {
        std::cout << "NT: " << row.first << std::endl;
        for (const auto& cell : row.second) {
            std::cout << "  [" << cell.first << "] = " << cell.second << std::endl;
        }
    }
    std::cout << "======================================\n" << std::endl;
}

// ==================== SLRParser 瀹炵幇 ====================
SLRParser::SLRParser(const Grammar& grammar) : grammar(grammar) {
}

void SLRParser::buildItemSets() {
    // 鑾峰彇寮€濮嬬鍙?
    std::string startSymbol = "Program";  // 鍋囪
    
    // 鍒濆椤归泦
    ItemSet initial;
    if (!grammar.getProductions().empty()) {
        Item startItem;
        startItem.productionId = 0;
        startItem.dotPos = 0;
        initial.insert(startItem);
    }
    
    initial = computeClosure(initial);
    itemSets.push_back(initial);
    itemSetMap[initial] = 0;
    
    // 鏋勫缓椤归泦鏃?
    for (size_t i = 0; i < itemSets.size(); i++) {
        std::map<std::string, ItemSet> goToMap;
        
        // 鏀堕泦鎵€鏈夊彲鑳界殑绗﹀彿
        for (const auto& item : itemSets[i]) {
            const Production* prod = grammar.getProduction(item.productionId);
            if (prod && item.dotPos < (int)prod->rightSide.size()) {
                const auto& nextSym = prod->rightSide[item.dotPos];
                
                ItemSet newItems;
                for (const auto& item2 : itemSets[i]) {
                    const Production* prod2 = grammar.getProduction(item2.productionId);
                    if (prod2 && item2.dotPos < (int)prod2->rightSide.size() &&
                        prod2->rightSide[item2.dotPos] == nextSym) {
                        Item newItem;
                        newItem.productionId = item2.productionId;
                        newItem.dotPos = item2.dotPos + 1;
                        newItems.insert(newItem);
                    }
                }
                
                if (!newItems.empty()) {
                    goToMap[nextSym] = newItems;
                }
            }
        }
        
        // 澶勭悊姣忎釜goto椤归泦
        for (auto& pair : goToMap) {
            ItemSet closure = computeClosure(pair.second);
            
            if (itemSetMap.find(closure) == itemSetMap.end()) {
                int newIdx = itemSets.size();
                itemSets.push_back(closure);
                itemSetMap[closure] = newIdx;
            }
        }
    }
}

ItemSet SLRParser::closure(const ItemSet& items) {
    return computeClosure(items);
}

ItemSet SLRParser::goTo(const ItemSet& items, const std::string& symbol) {
    ItemSet result;
    
    for (const auto& item : items) {
        const Production* prod = grammar.getProduction(item.productionId);
        if (prod && item.dotPos < (int)prod->rightSide.size() &&
            prod->rightSide[item.dotPos] == symbol) {
            Item newItem;
            newItem.productionId = item.productionId;
            newItem.dotPos = item.dotPos + 1;
            result.insert(newItem);
        }
    }
    
    return computeClosure(result);
}

ItemSet SLRParser::computeClosure(const ItemSet& items) const {
    ItemSet result = items;
    bool changed = true;
    
    while (changed) {
        changed = false;
        ItemSet toAdd;
        
        for (const auto& item : result) {
            const Production* prod = grammar.getProduction(item.productionId);
            if (prod && item.dotPos < (int)prod->rightSide.size()) {
                const auto& nextSym = prod->rightSide[item.dotPos];
                
                // 鏌ユ壘浠extSym涓哄乏閮ㄧ殑鎵€鏈変骇鐢熷紡
                for (const auto& prod2 : grammar.getProductions()) {
                    if (prod2.leftSide == nextSym) {
                        Item newItem;
                        newItem.productionId = prod2.id;
                        newItem.dotPos = 0;

                        if (result.find(newItem) == result.end()) {
                            toAdd.insert(newItem);
                            changed = true;
                        }
                    }
                }
            }
        }
        
        for (const auto& item : toAdd) {
            result.insert(item);
        }
    }
    
    return result;
}

void SLRParser::printItemSets() const {
    std::cout << "\n========== Item Sets ==========" << std::endl;
    for (size_t i = 0; i < itemSets.size(); i++) {
        std::cout << "I" << i << ":" << std::endl;
        for (const auto& item : itemSets[i]) {
            const Production* prod = grammar.getProduction(item.productionId);
            if (prod) {
                std::cout << "  " << prod->leftSide << " -> ";
                for (size_t j = 0; j < prod->rightSide.size(); j++) {
                    if (j == (size_t)item.dotPos) std::cout << ". ";
                    std::cout << prod->rightSide[j] << " ";
                }
                if ((size_t)item.dotPos == prod->rightSide.size()) {
                    std::cout << ".";
                }
                std::cout << std::endl;
            }
        }
    }
    std::cout << "==============================\n" << std::endl;
}


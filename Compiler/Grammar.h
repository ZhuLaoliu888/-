#ifndef GRAMMAR_H
#define GRAMMAR_H

#include "Global.h"
#include <set>
#include <map>
#include <iostream>

// ==================== 浜х敓寮忓畾涔?====================
struct Production {
    int id;
    std::string leftSide;  // 闈炵粓缁撶
    std::vector<std::string> rightSide;  // 浜х敓寮忓彸閮?
    int selectSetIdx;  // SELECT闆嗗悎绱㈠紩
};

// ==================== 鏂囨硶瀹氫箟绫?====================
class Grammar {
private:
    std::vector<Production> productions;
    std::set<std::string> nonTerminals;
    std::set<std::string> terminals;
    std::map<std::string, std::set<std::string>> firstSet;
    std::map<std::string, std::set<std::string>> followSet;
    std::map<std::string, std::set<std::string>> selectSet;
    
    int nextProdId;

public:
    Grammar();
    ~Grammar();
    
    // 浜х敓寮忕鐞?
    void addProduction(const std::string& leftSide, const std::vector<std::string>& rightSide);
    const std::vector<Production>& getProductions() const { return productions; }
    const Production* getProduction(int id) const;
    
    // 绗﹀彿绠＄悊
    void addNonTerminal(const std::string& nt);
    void addTerminal(const std::string& t);
    bool isNonTerminal(const std::string& symbol) const;
    bool isTerminal(const std::string& symbol) const;
    
    const std::set<std::string>& getNonTerminals() const { return nonTerminals; }
    const std::set<std::string>& getTerminals() const { return terminals; }
    
    // FIRST闆嗚绠?
    void computeFirstSet();
    std::set<std::string> getFirstSet(const std::string& symbol);
    std::set<std::string> getFirstSetOfSequence(const std::vector<std::string>& sequence);
    
    // FOLLOW闆嗚绠?
    void computeFollowSet();
    std::set<std::string> getFollowSet(const std::string& nonTerminal);
    
    // SELECT闆嗚绠楋紙鐢ㄤ簬LL(1)锛?
    void computeSelectSet();
    std::set<std::string> getSelectSet(int productionId) const;
    
    // LL(1)鍐茬獊妫€娴?
    bool isLL1() const;
    
    // 鏂囨硶淇℃伅鎵撳嵃
    void printGrammar() const;
    void printFirstSet() const;
    void printFollowSet() const;
    void printSelectSet() const;
    
    // 鏋勯€犲唴缃枃娉曪紙鍖呭惈if銆亀hile銆佺粨鏋勪綋銆佹暟缁勩€佸嚱鏁扮瓑锛?
    static Grammar* createStandardGrammar();
    
private:
    bool computeFirstSetRound();
    bool computeFollowSetRound();
};

// ==================== LL(1)鍒嗘瀽琛?====================
class LL1ParseTable {
public:
    // 鍒嗘瀽琛細[闈炵粓缁撶][缁堢粨绗 -> 浜х敓寮廔D
    std::map<std::string, std::map<std::string, int>> table;
    
    bool build(const Grammar& grammar);
    int query(const std::string& nonTerminal, const std::string& terminal) const;
    void print() const;
    
private:
    bool hasConflict(const Grammar& grammar);
};

// ==================== SLR鍒嗘瀽琛ㄧ敓鎴?====================
struct Item {
    int productionId;
    int dotPos;  // 鐐圭殑浣嶇疆
    
    bool operator<(const Item& other) const {
        if (productionId != other.productionId) return productionId < other.productionId;
        return dotPos < other.dotPos;
    }
};

typedef std::set<Item> ItemSet;

class SLRParser {
private:
    const Grammar& grammar;
    std::vector<ItemSet> itemSets;
    std::map<ItemSet, int> itemSetMap;
    
public:
    SLRParser(const Grammar& grammar);
    
    void buildItemSets();
    ItemSet closure(const ItemSet& items);
    ItemSet goTo(const ItemSet& items, const std::string& symbol);
    
    void printItemSets() const;
    
private:
    ItemSet computeClosure(const ItemSet& items) const;
};

#endif


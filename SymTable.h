#ifndef SYMTABLE_H
#define SYMTABLE_H

#include "Global.h"
#include <iostream>

// ==================== 绗﹀彿琛ㄩ」瀹氫箟 ====================
struct SymbolEntry {
    std::string name;
    SymbolKind kind;
    Type type;
    int level;               // 宓屽绾у埆
    int offset;              // 瀛樺偍鍋忕Щ
    int value;               // 瀵瑰父鏁板拰鏍囩
    bool isDefined;
    bool isInitialized;
    std::vector<std::string> paramNames;  // 鍑芥暟鍙傛暟鍚?
};

// ==================== 甯告暟琛ㄥ畾涔?====================
struct ConstantEntry {
    DataType type;
    std::string value;
    int intVal;
    float floatVal;
    char charVal;
};

// ==================== 瀛楃涓茶〃瀹氫箟 ====================
struct StringEntry {
    std::string content;
    int address;  // 鐩爣浠ｇ爜涓殑鍦板潃
};

// ==================== 绗﹀彿琛ㄧ被 ====================
class SymbolTable {
private:
    std::vector<std::vector<SymbolEntry>> table;  // 澶氱骇浣滅敤鍩?
    std::vector<ConstantEntry> constTable;
    std::vector<StringEntry> stringTable;
    int currentLevel;
    int nextOffset;
    int nextLabelNum;

public:
    SymbolTable();
    ~SymbolTable();
    
    // 浣滅敤鍩熺鐞?
    void enterScope();
    void exitScope();
    int getCurrentLevel() const { return currentLevel; }
    
    // 绗﹀彿鏌ヨ鍜屾彃鍏?
    int findSymbol(const std::string& name, bool searchAll = true);
    int findSymbolInScope(const std::string& name);
    bool insertSymbol(const std::string& name, SymbolKind kind, 
                     const Type& type, int offset = -1);
    
    // 绗﹀彿琛ㄨ闂?
    SymbolEntry* getSymbol(int index);
    const SymbolEntry* getSymbolConst(int index) const;
    
    // 甯告暟琛ㄧ鐞?
    int insertConstant(DataType type, const std::string& value);
    int insertIntConst(int value);
    int insertFloatConst(float value);
    int insertCharConst(char value);
    ConstantEntry* getConstant(int index);
    
    // 瀛楃涓茶〃绠＄悊
    int insertString(const std::string& str);
    std::string getString(int index);
    
    // 鏍囩鐢熸垚
    std::string generateLabel();
    std::string generateTempVar();
    
    // 鍋忕Щ绠＄悊
    int getNextOffset() const { return nextOffset; }
    void setNextOffset(int offset) { nextOffset = offset; }
    
    // 鎵撳嵃绗﹀彿琛?
    void printSymbolTable() const;
    
    // 娓呯┖
    void clear();
    
private:
    int getSymbolIndex(int scopeLevel, const std::string& name);
};

// ==================== 娲诲姩璁板綍绠＄悊 ====================
class ActivationRecordManager {
private:
    std::vector<ActivationRecord> recordStack;
    
public:
    ActivationRecordManager();
    ~ActivationRecordManager();
    
    void pushRecord(const ActivationRecord& record);
    void popRecord();
    ActivationRecord& getCurrentRecord();
    
    int allocateLocal(int size);
    int allocateParam(int size);
    int allocateTemp(int size);
    
    void printActiveRecord() const;
};

#endif


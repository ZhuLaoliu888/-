#include "SymTable.h"
#include <algorithm>

int errorCount = 0;
int warningCount = 0;

void reportError(const std::string& msg, int line) {
    errorCount++;
    if (line >= 0) {
        std::cerr << "Error at line " << line << ": " << msg << std::endl;
    } else {
        std::cerr << "Error: " << msg << std::endl;
    }
}

void reportWarning(const std::string& msg, int line) {
    warningCount++;
    if (line >= 0) {
        std::cerr << "Warning at line " << line << ": " << msg << std::endl;
    } else {
        std::cerr << "Warning: " << msg << std::endl;
    }
}

// ==================== SymbolTable 瀹炵幇 ====================
SymbolTable::SymbolTable() 
    : currentLevel(0), nextOffset(0), nextLabelNum(0) {
    enterScope();  // 鍏ㄥ眬浣滅敤鍩?
}

SymbolTable::~SymbolTable() {
    clear();
}

void SymbolTable::enterScope() {
    std::vector<SymbolEntry> newScope;
    table.push_back(newScope);
    currentLevel++;
}

void SymbolTable::exitScope() {
    if (currentLevel > 1) {
        table.pop_back();
        currentLevel--;
    }
}

int SymbolTable::findSymbol(const std::string& name, bool searchAll) {
    if (searchAll) {
        // 浠庡綋鍓嶇骇鍒悜涓婃悳绱?
        for (int i = table.size() - 1; i >= 0; i--) {
            for (size_t j = 0; j < table[i].size(); j++) {
                if (table[i][j].name == name) {
                    return table.size() * 1000 + i * 100 + j;  // 缂栫爜绱㈠紩
                }
            }
        }
    } else {
        return findSymbolInScope(name);
    }
    return -1;
}

int SymbolTable::findSymbolInScope(const std::string& name) {
    int idx = table.size() - 1;
    for (size_t j = 0; j < table[idx].size(); j++) {
        if (table[idx][j].name == name) {
            return idx * 100 + j;
        }
    }
    return -1;
}

bool SymbolTable::insertSymbol(const std::string& name, SymbolKind kind,
                               const Type& type, int offset) {
    // 妫€鏌ラ噸澶嶅畾涔?
    if (findSymbolInScope(name) != -1) {
        reportError("Duplicate symbol definition: " + name);
        return false;
    }
    
    SymbolEntry entry;
    entry.name = name;
    entry.kind = kind;
    entry.type = type;
    entry.level = currentLevel;
    entry.offset = (offset < 0) ? nextOffset : offset;
    entry.isDefined = false;
    entry.isInitialized = false;
    
    int scopeIdx = table.size() - 1;
    table[scopeIdx].push_back(entry);
    
    // 鏇存柊涓嬩竴涓亸绉?
    if (offset < 0) {
        nextOffset += sizeof(int);  // 绠€鍖栧鐞?
    }
    
    return true;
}

SymbolEntry* SymbolTable::getSymbol(int index) {
    int level = (index / 100) % 10;
    int pos = index % 100;
    
    if (level >= 0 && level < (int)table.size() &&
        pos >= 0 && pos < (int)table[level].size()) {
        return &table[level][pos];
    }
    return nullptr;
}

const SymbolEntry* SymbolTable::getSymbolConst(int index) const {
    int level = (index / 100) % 10;
    int pos = index % 100;
    
    if (level >= 0 && level < (int)table.size() &&
        pos >= 0 && pos < (int)table[level].size()) {
        return &table[level][pos];
    }
    return nullptr;
}

int SymbolTable::insertConstant(DataType type, const std::string& value) {
    ConstantEntry entry;
    entry.type = type;
    entry.value = value;
    
    // 瑙ｆ瀽鍊?
    if (type == DT_INT) {
        entry.intVal = std::stoi(value);
    } else if (type == DT_FLOAT) {
        entry.floatVal = std::stof(value);
    } else if (type == DT_CHAR) {
        entry.charVal = value[0];
    }
    
    constTable.push_back(entry);
    return constTable.size() - 1;
}

int SymbolTable::insertIntConst(int value) {
    return insertConstant(DT_INT, std::to_string(value));
}

int SymbolTable::insertFloatConst(float value) {
    return insertConstant(DT_FLOAT, std::to_string(value));
}

int SymbolTable::insertCharConst(char value) {
    return insertConstant(DT_CHAR, std::string(1, value));
}

ConstantEntry* SymbolTable::getConstant(int index) {
    if (index >= 0 && index < (int)constTable.size()) {
        return &constTable[index];
    }
    return nullptr;
}

int SymbolTable::insertString(const std::string& str) {
    StringEntry entry;
    entry.content = str;
    entry.address = 0;  // 灏嗙敱鐩爣浠ｇ爜鐢熸垚鍣ㄨ缃?
    
    stringTable.push_back(entry);
    return stringTable.size() - 1;
}

std::string SymbolTable::getString(int index) {
    if (index >= 0 && index < (int)stringTable.size()) {
        return stringTable[index].content;
    }
    return "";
}

std::string SymbolTable::generateLabel() {
    return "L" + std::to_string(nextLabelNum++);
}

std::string SymbolTable::generateTempVar() {
    static int tempCount = 0;
    return "T" + std::to_string(tempCount++);
}

void SymbolTable::printSymbolTable() const {
    std::cout << "\n========== Symbol Table ==========" << std::endl;
    for (size_t i = 0; i < table.size(); i++) {
        std::cout << "\n--- Scope Level " << i << " ---" << std::endl;
        for (size_t j = 0; j < table[i].size(); j++) {
            const SymbolEntry& entry = table[i][j];
            std::cout << "Name: " << entry.name << ", Kind: " << (int)entry.kind
                     << ", Offset: " << entry.offset << std::endl;
        }
    }
    std::cout << "================================\n" << std::endl;
}

void SymbolTable::clear() {
    table.clear();
    constTable.clear();
    stringTable.clear();
    currentLevel = 0;
    nextOffset = 0;
}

// ==================== ActivationRecordManager 瀹炵幇 ====================
ActivationRecordManager::ActivationRecordManager() {
}

ActivationRecordManager::~ActivationRecordManager() {
}

void ActivationRecordManager::pushRecord(const ActivationRecord& record) {
    recordStack.push_back(record);
}

void ActivationRecordManager::popRecord() {
    if (!recordStack.empty()) {
        recordStack.pop_back();
    }
}

ActivationRecord& ActivationRecordManager::getCurrentRecord() {
    return recordStack.back();
}

int ActivationRecordManager::allocateLocal(int size) {
    if (!recordStack.empty()) {
        int offset = recordStack.back().localVarOffset;
        recordStack.back().localVarOffset += size;
        return offset;
    }
    return 0;
}

int ActivationRecordManager::allocateParam(int size) {
    if (!recordStack.empty()) {
        int offset = recordStack.back().paramOffset;
        recordStack.back().paramOffset += size;
        return offset;
    }
    return 0;
}

int ActivationRecordManager::allocateTemp(int size) {
    if (!recordStack.empty()) {
        int offset = recordStack.back().tempVarOffset;
        recordStack.back().tempVarOffset += size;
        return offset;
    }
    return 0;
}

void ActivationRecordManager::printActiveRecord() const {
    std::cout << "\n========== Activation Records ==========" << std::endl;
    for (size_t i = 0; i < recordStack.size(); i++) {
        std::cout << "Record " << i << ": FrameSize=" << recordStack[i].frameSize
                 << ", LocalOffset=" << recordStack[i].localVarOffset << std::endl;
    }
    std::cout << "======================================\n" << std::endl;
}


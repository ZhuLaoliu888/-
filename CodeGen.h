#ifndef CODEGEN_H
#define CODEGEN_H

#include "Global.h"
#include "Optimizer.h"
#include <vector>
#include <map>
#include <set>
#include <memory>

// ==================== 铏氭嫙鏈烘寚浠ら泦 ====================
struct Instruction {
    TargetOpCode op;
    std::string operand1;
    std::string operand2;
    std::string operand3;  // 缁撴灉
};

// ==================== 瀵勫瓨鍣ㄥ垎閰?====================
class RegisterAllocator {
private:
    int numRegs;
    std::vector<bool> regAvailable;
    std::map<std::string, int> varToReg;  // 鍙橀噺 -> 瀵勫瓨鍣ㄥ彿
    std::map<int, std::string> regToVar;  // 瀵勫瓨鍣ㄥ彿 -> 鍙橀噺
    
public:
    RegisterAllocator(int numRegs = 16);
    ~RegisterAllocator();
    
    // 瀵勫瓨鍣ㄥ垎閰?
    int allocateReg(const std::string& var);
    void freeReg(int regNum);
    void freeAllRegs();
    
    // 鏌ヨ
    int getReg(const std::string& var) const;
    std::string getRegName(int regNum) const;
    
    // 婧㈠嚭澶勭悊
    void spillReg(int regNum);  // 淇濆瓨瀵勫瓨鍣ㄥ唴瀹瑰埌鍐呭瓨
    
private:
    std::string regNames[16];  // 瀵勫瓨鍣ㄥ悕绉?
};

// ==================== 鐩爣浠ｇ爜鐢熸垚 ====================
class CodeGenerator {
private:
    const std::vector<Quad>& quads;
    SymbolTable& symTable;
    std::vector<Instruction> instructions;
    std::unique_ptr<RegisterAllocator> regAllocator;
    std::unique_ptr<ControlFlowGraph> cfg;
    
    // 瀛樺偍绠＄悊
    std::map<std::string, int> varOffset;  // 鍙橀噺 -> 鏍堝亸绉?
    int stackOffset;
    
public:
    CodeGenerator(const std::vector<Quad>& quads, SymbolTable& symTable);
    ~CodeGenerator();
    
    // 浠ｇ爜鐢熸垚
    void generateCode();
    
    // 鑾峰彇鐢熸垚鐨勪唬鐮?
    const std::vector<Instruction>& getInstructions() const { return instructions; }
    
    // 杈撳嚭
    void printCode() const;
    void saveToFile(const std::string& filename) const;
    
private:
    // 鍚勭鍥涘厓寮忓埌鎸囦护鐨勮浆鎹?
    void emitInstruction(TargetOpCode op, const std::string& op1,
                        const std::string& op2, const std::string& result);
    
    // 澶勭悊鍚勭被鍥涘厓寮?
    void translateAssign(const Quad& quad);
    void translateBinaryOp(const Quad& quad);
    void translateUnaryOp(const Quad& quad);
    void translateCall(const Quad& quad);
    void translateReturn(const Quad& quad);
    void translateJump(const Quad& quad);
    void translateArrayAccess(const Quad& quad);
    
    // 杈呭姪鍑芥暟
    std::string getRValue(const std::string& operand);
    std::string getLValue(const std::string& operand);
    void allocateStorage(const Quad& quad);
    
    // 娲昏穬淇℃伅鐢熸垚
    void computeLiveInfo();
    void allocateRegisters();
};

// ==================== 铏氭嫙鏈?瑙ｉ噴鍣?====================
class VirtualMachine {
private:
    std::vector<Instruction> code;
    std::vector<int> memory;  // 绠€鍗曠殑鍐呭瓨妯″瀷
    std::vector<int> registers;  // 瀵勫瓨鍣?
    int pc;  // 绋嬪簭璁℃暟鍣?
    int sp;  // 鏍堟寚閽?
    bool halted;
    
public:
    VirtualMachine(int memSize = 65536, int regNum = 16);
    ~VirtualMachine();
    
    // 鍔犺浇浠ｇ爜
    void loadCode(const std::vector<Instruction>& code);
    
    // 鎵ц
    void execute();
    void step();
    void run();
    
    // 鐘舵€佹煡璇?
    bool isHalted() const { return halted; }
    int getProgramCounter() const { return pc; }
    int getRegister(int regNum) const;
    void setRegister(int regNum, int value);
    
    // 璋冭瘯
    void printState() const;
    void printMemory(int start, int length) const;
    
private:
    // 鎸囦护鎵ц
    void executeInstruction(const Instruction& inst);
    void execMov(const Instruction& inst);
    void execAdd(const Instruction& inst);
    void execSub(const Instruction& inst);
    void execMul(const Instruction& inst);
    void execDiv(const Instruction& inst);
    void execJmp(const Instruction& inst);
    void execCall(const Instruction& inst);
    void execRet(const Instruction& inst);
    
    // 杈呭姪鍑芥暟
    int getOperandValue(const std::string& operand);
    void setOperandValue(const std::string& operand, int value);
};

#endif


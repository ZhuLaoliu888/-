#include "CodeGen.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>

// ==================== RegisterAllocator 瀹炵幇 ====================
RegisterAllocator::RegisterAllocator(int numRegs)
    : numRegs(numRegs), regAvailable(numRegs, true) {
    // 鍒濆鍖栧瘎瀛樺櫒鍚嶇О
    for (int i = 0; i < numRegs && i < 16; i++) {
        regNames[i] = "R" + std::to_string(i);
    }
}

RegisterAllocator::~RegisterAllocator() {
}

int RegisterAllocator::allocateReg(const std::string& var) {
    // 鏌ユ壘绌洪棽瀵勫瓨鍣?
    for (int i = 0; i < numRegs; i++) {
        if (regAvailable[i]) {
            regAvailable[i] = false;
            varToReg[var] = i;
            regToVar[i] = var;
            return i;
        }
    }
    
    // 娌℃湁绌洪棽瀵勫瓨鍣紝闇€瑕佹孩鍑?
    spillReg(0);
    regAvailable[0] = false;
    varToReg[var] = 0;
    regToVar[0] = var;
    return 0;
}

void RegisterAllocator::freeReg(int regNum) {
    if (regNum >= 0 && regNum < numRegs) {
        regAvailable[regNum] = true;
        auto it = regToVar.find(regNum);
        if (it != regToVar.end()) {
            varToReg.erase(it->second);
            regToVar.erase(it);
        }
    }
}

void RegisterAllocator::freeAllRegs() {
    for (int i = 0; i < numRegs; i++) {
        regAvailable[i] = true;
    }
    varToReg.clear();
    regToVar.clear();
}

int RegisterAllocator::getReg(const std::string& var) const {
    auto it = varToReg.find(var);
    if (it != varToReg.end()) {
        return it->second;
    }
    return -1;
}

std::string RegisterAllocator::getRegName(int regNum) const {
    if (regNum >= 0 && regNum < numRegs) {
        return regNames[regNum];
    }
    return "INVALID";
}

void RegisterAllocator::spillReg(int regNum) {
    // 绠€鍗曞疄鐜帮細灏嗗瘎瀛樺櫒鍐呭淇濆瓨鍒版爤
    std::cout << "Spilling register R" << regNum << std::endl;
}

// ==================== CodeGenerator 瀹炵幇 ====================
CodeGenerator::CodeGenerator(const std::vector<Quad>& quads, SymbolTable& symTable)
    : quads(quads), symTable(symTable), stackOffset(0) {
    regAllocator = std::make_unique<RegisterAllocator>(16);
    
    // 鏋勫缓CFG
    cfg = std::unique_ptr<ControlFlowGraph>(ControlFlowGraph::buildFromQuads(quads));
}

CodeGenerator::~CodeGenerator() {
}

void CodeGenerator::generateCode() {
    std::cout << "Generating target code..." << std::endl;
    
    // 璁＄畻娲昏穬淇℃伅
    computeLiveInfo();
    
    // 鍒嗛厤瀛樺偍鍜屽瘎瀛樺櫒
    allocateRegisters();
    
    // 涓烘瘡涓洓鍏冨紡鐢熸垚鐩爣浠ｇ爜
    for (const auto& quad : quads) {
        switch (quad.op) {
            case QUAD_ASSIGN:
                translateAssign(quad);
                break;
            case QUAD_ADD: case QUAD_SUB: case QUAD_MUL: case QUAD_DIV: case QUAD_MOD:
            case QUAD_EQ: case QUAD_NE: case QUAD_LT: case QUAD_LE: case QUAD_GT: case QUAD_GE:
            case QUAD_AND: case QUAD_OR:
                translateBinaryOp(quad);
                break;
            case QUAD_NEG: case QUAD_NOT:
                translateUnaryOp(quad);
                break;
            case QUAD_CALL:
                translateCall(quad);
                break;
            case QUAD_RETURN:
                translateReturn(quad);
                break;
            case QUAD_IFGOTO: case QUAD_IFNOTGOTO:
                translateJump(quad);
                break;
            case QUAD_ARRAY_INDEX:
                translateArrayAccess(quad);
                break;
            default:
                break;
        }
    }
    
    // 娣诲姞绋嬪簭缁撴潫鎸囦护
    emitInstruction(INST_HALT, "", "", "");
}

void CodeGenerator::emitInstruction(TargetOpCode op, const std::string& op1,
                                   const std::string& op2, const std::string& result) {
    Instruction inst;
    inst.op = op;
    inst.operand1 = op1;
    inst.operand2 = op2;
    inst.operand3 = result;
    instructions.push_back(inst);
}

void CodeGenerator::translateAssign(const Quad& quad) {
    // target = source
    std::string srcVal = getRValue(quad.arg1);
    std::string dstVal = getLValue(quad.result);
    
    emitInstruction(INST_MOV, srcVal, "", dstVal);
}

void CodeGenerator::translateBinaryOp(const Quad& quad) {
    // result = arg1 op arg2
    std::string src1 = getRValue(quad.arg1);
    std::string src2 = getRValue(quad.arg2);
    std::string dst = getLValue(quad.result);
    
    TargetOpCode opCode;
    switch (quad.op) {
        case QUAD_ADD: opCode = INST_ADD; break;
        case QUAD_SUB: opCode = INST_SUB; break;
        case QUAD_MUL: opCode = INST_MUL; break;
        case QUAD_DIV: opCode = INST_DIV; break;
        case QUAD_MOD: opCode = INST_MOD; break;
        case QUAD_EQ: opCode = INST_CMP; break;
        default: opCode = INST_NOP; break;
    }
    
    emitInstruction(opCode, src1, src2, dst);
}

void CodeGenerator::translateUnaryOp(const Quad& quad) {
    std::string src = getRValue(quad.arg1);
    std::string dst = getLValue(quad.result);
    
    TargetOpCode opCode = (quad.op == QUAD_NEG) ? INST_NEG : INST_NOT;
    
    emitInstruction(opCode, src, "", dst);
}

void CodeGenerator::translateCall(const Quad& quad) {
    // 璋冪敤鍑芥暟
    int argCount = std::stoi(quad.arg2);
    
    // 鍙傛暟宸查€氳繃PARAM鎸囦护鍘嬫爤
    emitInstruction(INST_CALL, quad.arg1, std::to_string(argCount), quad.result);
}

void CodeGenerator::translateReturn(const Quad& quad) {
    if (!quad.arg1.empty()) {
        std::string retVal = getRValue(quad.arg1);
        emitInstruction(INST_MOV, retVal, "", "R0");  // 杩斿洖鍊兼斁鍦≧0
    }
    
    emitInstruction(INST_RET, "", "", "");
}

void CodeGenerator::translateJump(const Quad& quad) {
    std::string cond = getRValue(quad.arg1);
    std::string target = quad.result;
    
    if (quad.op == QUAD_IFGOTO) {
        emitInstruction(INST_JNE, cond, "", target);
    } else {
        emitInstruction(INST_JEQ, cond, "", target);
    }
}

void CodeGenerator::translateArrayAccess(const Quad& quad) {
    // result = array[index]
    std::string arrayBase = getRValue(quad.arg1);
    std::string index = getRValue(quad.arg2);
    std::string dst = getLValue(quad.result);
    
    // 璁＄畻鍦板潃锛歛rrayBase + index * elementSize
    emitInstruction(INST_ADD, arrayBase, index, dst);
}

std::string CodeGenerator::getRValue(const std::string& operand) {
    // 鑾峰彇鎿嶄綔鏁扮殑鍊硷紙鍙兘鍦ㄥ瘎瀛樺櫒鎴栧唴瀛樹腑锛?
    if (!operand.empty() && operand[0] == 'C') {
        // 甯告暟
        return operand;
    } else if (!operand.empty() && operand[0] == 'T') {
        // 涓存椂鍙橀噺
        int reg = regAllocator->getReg(operand);
        if (reg >= 0) {
            return regAllocator->getRegName(reg);
        }
    } else {
        // 鍙橀噺
        int reg = regAllocator->getReg(operand);
        if (reg >= 0) {
            return regAllocator->getRegName(reg);
        }
    }
    return operand;
}

std::string CodeGenerator::getLValue(const std::string& operand) {
    // 鑾峰彇宸﹀€间綅缃紙蹇呴』鍙祴鍊硷級
    int reg = regAllocator->allocateReg(operand);
    return regAllocator->getRegName(reg);
}

void CodeGenerator::computeLiveInfo() {
    if (cfg) {
        cfg->computeLiveVariables();
    }
}

void CodeGenerator::allocateRegisters() {
    // 绠€鍗曠殑绾挎€ф壂鎻忓瘎瀛樺櫒鍒嗛厤
    for (const auto& quad : quads) {
        if (!quad.result.empty()) {
            regAllocator->allocateReg(quad.result);
        }
    }
}

void CodeGenerator::printCode() const {
    std::cout << "\n========== Generated Code ==========" << std::endl;
    for (size_t i = 0; i < instructions.size(); i++) {
        const auto& inst = instructions[i];
        std::cout << i << ": ";
        
        switch (inst.op) {
            case INST_MOV: std::cout << "MOV"; break;
            case INST_ADD: std::cout << "ADD"; break;
            case INST_SUB: std::cout << "SUB"; break;
            case INST_MUL: std::cout << "MUL"; break;
            case INST_DIV: std::cout << "DIV"; break;
            case INST_JMP: std::cout << "JMP"; break;
            case INST_CALL: std::cout << "CALL"; break;
            case INST_RET: std::cout << "RET"; break;
            case INST_HALT: std::cout << "HALT"; break;
            default: std::cout << "???"; break;
        }
        
        std::cout << " " << inst.operand1 << " " << inst.operand2 << " " << inst.operand3 << std::endl;
    }
    std::cout << "====================================\n" << std::endl;
}

void CodeGenerator::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        reportError("Cannot open output file: " + filename);
        return;
    }
    
    for (size_t i = 0; i < instructions.size(); i++) {
        const auto& inst = instructions[i];
        file << i << " ";
        file << inst.op << " ";
        file << inst.operand1 << " ";
        file << inst.operand2 << " ";
        file << inst.operand3 << "\n";
    }
    
    file.close();
}

// ==================== VirtualMachine 瀹炵幇 ====================
VirtualMachine::VirtualMachine(int memSize, int regNum)
    : memory(memSize, 0), registers(regNum, 0), pc(0), sp(memSize - 1), halted(false) {
}

VirtualMachine::~VirtualMachine() {
}

void VirtualMachine::loadCode(const std::vector<Instruction>& code) {
    this->code = code;
    pc = 0;
}

void VirtualMachine::execute() {
    while (!halted && pc < (int)code.size()) {
        step();
    }
}

void VirtualMachine::step() {
    if (pc < (int)code.size()) {
        executeInstruction(code[pc]);
        if (code[pc].op != INST_HALT) {
            pc++;
        }
    }
}

void VirtualMachine::run() {
    execute();
    printState();
}

int VirtualMachine::getRegister(int regNum) const {
    if (regNum >= 0 && regNum < (int)registers.size()) {
        return registers[regNum];
    }
    return 0;
}

void VirtualMachine::setRegister(int regNum, int value) {
    if (regNum >= 0 && regNum < (int)registers.size()) {
        registers[regNum] = value;
    }
}

void VirtualMachine::printState() const {
    std::cout << "\n========== VM State ==========" << std::endl;
    std::cout << "PC: " << pc << ", SP: " << sp << std::endl;
    std::cout << "Registers: ";
    for (size_t i = 0; i < registers.size(); i++) {
        std::cout << "R" << i << "=" << registers[i] << " ";
    }
    std::cout << std::endl;
    std::cout << "==============================\n" << std::endl;
}

void VirtualMachine::printMemory(int start, int length) const {
    std::cout << "Memory [" << start << "-" << (start + length - 1) << "]: ";
    for (int i = start; i < start + length && i < (int)memory.size(); i++) {
        std::cout << memory[i] << " ";
    }
    std::cout << std::endl;
}

void VirtualMachine::executeInstruction(const Instruction& inst) {
    switch (inst.op) {
        case INST_MOV: execMov(inst); break;
        case INST_ADD: execAdd(inst); break;
        case INST_SUB: execSub(inst); break;
        case INST_MUL: execMul(inst); break;
        case INST_DIV: execDiv(inst); break;
        case INST_JMP: execJmp(inst); break;
        case INST_CALL: execCall(inst); break;
        case INST_RET: execRet(inst); break;
        case INST_HALT: halted = true; break;
        default: break;
    }
}

void VirtualMachine::execMov(const Instruction& inst) {
    int srcVal = getOperandValue(inst.operand1);
    setOperandValue(inst.operand3, srcVal);
}

void VirtualMachine::execAdd(const Instruction& inst) {
    int val1 = getOperandValue(inst.operand1);
    int val2 = getOperandValue(inst.operand2);
    setOperandValue(inst.operand3, val1 + val2);
}

void VirtualMachine::execSub(const Instruction& inst) {
    int val1 = getOperandValue(inst.operand1);
    int val2 = getOperandValue(inst.operand2);
    setOperandValue(inst.operand3, val1 - val2);
}

void VirtualMachine::execMul(const Instruction& inst) {
    int val1 = getOperandValue(inst.operand1);
    int val2 = getOperandValue(inst.operand2);
    setOperandValue(inst.operand3, val1 * val2);
}

void VirtualMachine::execDiv(const Instruction& inst) {
    int val1 = getOperandValue(inst.operand1);
    int val2 = getOperandValue(inst.operand2);
    if (val2 != 0) {
        setOperandValue(inst.operand3, val1 / val2);
    }
}

void VirtualMachine::execJmp(const Instruction& inst) {
    // 绠€鍖栧疄鐜帮細鐩存帴璺宠浆鍒板湴鍧€
    pc = std::stoi(inst.operand3);
}

void VirtualMachine::execCall(const Instruction& inst) {
    // 绠€鍖栧疄鐜帮細淇濆瓨杩斿洖鍦板潃鍒版爤骞惰烦杞?
}

void VirtualMachine::execRet(const Instruction& inst) {
    // 绠€鍖栧疄鐜帮細浠庢爤鎭㈠杩斿洖鍦板潃
}

int VirtualMachine::getOperandValue(const std::string& operand) {
    if (operand.empty()) return 0;
    
    if (operand[0] == 'R') {
        // 瀵勫瓨鍣?
        int regNum = std::stoi(operand.substr(1));
        return getRegister(regNum);
    } else if (operand[0] == 'M') {
        // 鍐呭瓨
        int addr = std::stoi(operand.substr(1));
        if (addr >= 0 && addr < (int)memory.size()) {
            return memory[addr];
        }
    } else {
        // 甯告暟
        return std::stoi(operand);
    }
    
    return 0;
}

void VirtualMachine::setOperandValue(const std::string& operand, int value) {
    if (operand.empty()) return;
    
    if (operand[0] == 'R') {
        // 瀵勫瓨鍣?
        int regNum = std::stoi(operand.substr(1));
        setRegister(regNum, value);
    } else if (operand[0] == 'M') {
        // 鍐呭瓨
        int addr = std::stoi(operand.substr(1));
        if (addr >= 0 && addr < (int)memory.size()) {
            memory[addr] = value;
        }
    }
}


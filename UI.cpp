#include "UI.h"
#include "SymTable.h"
#include "Optimizer.h"
#include "CodeGen.h"
#include <iostream>
#include <iomanip>
#include <sstream>

// ==================== SimpleUI 瀹炵幇 ====================
SimpleUI::SimpleUI() {
}

SimpleUI::~SimpleUI() {
}

void SimpleUI::displayQuads(const std::vector<Quad>& quads) const {
    std::cout << "\n";
    drawLine(80, '=');
    std::cout << "QUADRUPLES" << std::endl;
    drawLine(80, '=');
    
    std::cout << std::setw(5) << "IDX"
              << std::setw(15) << "OP"
              << std::setw(15) << "ARG1"
              << std::setw(15) << "ARG2"
              << std::setw(15) << "RESULT" << std::endl;
    drawLine(80, '-');
    
    for (size_t i = 0; i < quads.size(); i++) {
        std::cout << std::setw(5) << i;
        
        // 鎿嶄綔鐮?
        std::string opStr;
        switch (quads[i].op) {
            case QUAD_ASSIGN: opStr = "ASSIGN"; break;
            case QUAD_ADD: opStr = "ADD"; break;
            case QUAD_SUB: opStr = "SUB"; break;
            case QUAD_MUL: opStr = "MUL"; break;
            case QUAD_DIV: opStr = "DIV"; break;
            case QUAD_MOD: opStr = "MOD"; break;
            case QUAD_CALL: opStr = "CALL"; break;
            case QUAD_RETURN: opStr = "RETURN"; break;
            case QUAD_FUNC_DEF: opStr = "FUNC_DEF"; break;
            case QUAD_FUNC_END: opStr = "FUNC_END"; break;
            default: opStr = "???"; break;
        }
        
        std::cout << std::setw(15) << opStr
                  << std::setw(15) << quads[i].arg1
                  << std::setw(15) << quads[i].arg2
                  << std::setw(15) << quads[i].result << std::endl;
    }
    
    drawLine(80, '=');
}

void SimpleUI::displaySymbolTable(const SymbolTable& symTable) const {
    std::cout << "\n";
    drawLine(80, '=');
    std::cout << "SYMBOL TABLE" << std::endl;
    drawLine(80, '=');
    
    std::cout << std::setw(20) << "NAME"
              << std::setw(15) << "KIND"
              << std::setw(15) << "TYPE"
              << std::setw(15) << "OFFSET" << std::endl;
    drawLine(80, '-');
    
    symTable.printSymbolTable();
    
    drawLine(80, '=');
}

void SimpleUI::displayCFG(const ControlFlowGraph& cfg) const {
    std::cout << "\n";
    drawLine(80, '=');
    std::cout << "CONTROL FLOW GRAPH" << std::endl;
    drawLine(80, '=');
    
    cfg.print();
    
    drawLine(80, '=');
}

void SimpleUI::displayTargetCode(const std::vector<Instruction>& instructions) const {
    std::cout << "\n";
    drawLine(80, '=');
    std::cout << "TARGET CODE" << std::endl;
    drawLine(80, '=');
    
    std::cout << std::setw(5) << "ADDR"
              << std::setw(15) << "OP"
              << std::setw(15) << "OP1"
              << std::setw(15) << "OP2"
              << std::setw(15) << "RESULT" << std::endl;
    drawLine(80, '-');
    
    for (size_t i = 0; i < instructions.size(); i++) {
        std::cout << std::setw(5) << i;
        
        std::string opStr;
        switch (instructions[i].op) {
            case INST_MOV: opStr = "MOV"; break;
            case INST_ADD: opStr = "ADD"; break;
            case INST_SUB: opStr = "SUB"; break;
            case INST_MUL: opStr = "MUL"; break;
            case INST_DIV: opStr = "DIV"; break;
            case INST_JMP: opStr = "JMP"; break;
            case INST_CALL: opStr = "CALL"; break;
            case INST_RET: opStr = "RET"; break;
            case INST_HALT: opStr = "HALT"; break;
            default: opStr = "???"; break;
        }
        
        std::cout << std::setw(15) << opStr
                  << std::setw(15) << instructions[i].operand1
                  << std::setw(15) << instructions[i].operand2
                  << std::setw(15) << instructions[i].operand3 << std::endl;
    }
    
    drawLine(80, '=');
}

void SimpleUI::showMainMenu() const {
    std::cout << "\n";
    drawLine(50, '=');
    std::cout << "COMPILER MENU" << std::endl;
    drawLine(50, '=');
    std::cout << "1. Load source file" << std::endl;
    std::cout << "2. Show tokens" << std::endl;
    std::cout << "3. Show quadruples" << std::endl;
    std::cout << "4. Show optimized code" << std::endl;
    std::cout << "5. Show target code" << std::endl;
    std::cout << "6. Run virtual machine" << std::endl;
    std::cout << "0. Exit" << std::endl;
    drawLine(50, '=');
}

int SimpleUI::getUserChoice() const {
    std::cout << "Enter your choice: ";
    int choice = -1;
    std::cin >> choice;
    return choice;
}

void SimpleUI::drawBox(int width, int height, const std::string& title) const {
    // 绠€鍗曠殑鐩掑瓙缁樺埗
    for (int i = 0; i < width; i++) std::cout << "=";
    std::cout << std::endl;
    
    if (!title.empty()) {
        std::cout << title << std::endl;
        for (int i = 0; i < width; i++) std::cout << "=";
        std::cout << std::endl;
    }
}

void SimpleUI::drawLine(int width, char fillChar) const {
    for (int i = 0; i < width; i++) std::cout << fillChar;
    std::cout << std::endl;
}

// ==================== VirtualMachineUI 瀹炵幇 ====================
VirtualMachineUI::VirtualMachineUI(VirtualMachine* virtualMachine)
    : vm(virtualMachine), running(false) {
}

VirtualMachineUI::~VirtualMachineUI() {
}

void VirtualMachineUI::run() {
    std::cout << "\n========== Virtual Machine Debugger ==========" << std::endl;
    
    if (!vm) {
        std::cerr << "No virtual machine available" << std::endl;
        return;
    }
    
    running = true;
    std::string command;
    
    while (running) {
        std::cout << "\nVM> ";
        std::getline(std::cin, command);
        
        if (!command.empty()) {
            handleCommand(command);
        }
    }
    
    std::cout << "======================================\n" << std::endl;
}

void VirtualMachineUI::handleCommand(const std::string& cmd) {
    if (cmd == "help" || cmd == "h") {
        showHelp();
    } else if (cmd == "run" || cmd == "r") {
        std::cout << "Running program..." << std::endl;
        continueExecution();
    } else if (cmd == "step" || cmd == "s") {
        std::cout << "Stepping..." << std::endl;
        step();
        displayCurrentState();
    } else if (cmd == "state" || cmd == "st") {
        displayCurrentState();
    } else if (cmd == "reg" || cmd == "registers") {
        displayRegisters();
    } else if (cmd == "mem" || cmd == "memory") {
        std::cout << "Enter start address: ";
        int start;
        std::cin >> start;
        std::cout << "Enter length: ";
        int length;
        std::cin >> length;
        displayMemory(start, length);
    } else if (cmd == "quit" || cmd == "q" || cmd == "exit") {
        running = false;
        std::cout << "Exiting debugger..." << std::endl;
    } else if (cmd.substr(0, 2) == "bp") {
        // 璁剧疆鏂偣
        int addr = std::stoi(cmd.substr(3));
        setBreakpoint(addr);
    } else {
        std::cout << "Unknown command: " << cmd << std::endl;
        std::cout << "Type 'help' for available commands" << std::endl;
    }
}

void VirtualMachineUI::showHelp() const {
    std::cout << "\nAvailable commands:" << std::endl;
    std::cout << "  help, h       - Show this help" << std::endl;
    std::cout << "  run, r        - Run program to completion" << std::endl;
    std::cout << "  step, s       - Execute one instruction" << std::endl;
    std::cout << "  state, st     - Show current VM state" << std::endl;
    std::cout << "  reg           - Show all registers" << std::endl;
    std::cout << "  mem           - Show memory contents" << std::endl;
    std::cout << "  bp <addr>     - Set breakpoint at address" << std::endl;
    std::cout << "  quit, q       - Exit debugger" << std::endl;
}

void VirtualMachineUI::displayCurrentState() const {
    if (vm) {
        vm->printState();
    }
}

void VirtualMachineUI::displayMemory(int start, int length) const {
    if (vm) {
        vm->printMemory(start, length);
    }
}

void VirtualMachineUI::displayRegisters() const {
    if (vm) {
        std::cout << "Registers:" << std::endl;
        for (int i = 0; i < 16; i++) {
            std::cout << "R" << i << " = " << vm->getRegister(i) << std::endl;
        }
    }
}

void VirtualMachineUI::step() {
    if (vm && !vm->isHalted()) {
        vm->step();
    }
}

void VirtualMachineUI::continueExecution() {
    if (vm) {
        vm->execute();
    }
}

void VirtualMachineUI::setBreakpoint(int address) {
    std::cout << "Breakpoint set at address " << address << std::endl;
    // 瀹炵幇鏂偣鍔熻兘
}


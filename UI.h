#ifndef UI_H
#define UI_H

#include "Global.h"
#include <string>
#include <vector>

// Forward declare Instruction (defined in CodeGen.h)
struct Instruction;

// ==================== 绠€鍗曠殑鍙鍖栫晫闈?====================
// 娉細杩欐槸涓€涓畝鍖栫殑鏂囨湰鍩虹鍙鍖?
// 瀹屾暣鐨凣UI瀹炵幇鍙互浣跨敤Qt鎴栧叾浠栧浘褰㈠簱

class SimpleUI {
public:
    SimpleUI();
    ~SimpleUI();
    
    // 鏄剧ず鍥涘厓寮?
    void displayQuads(const std::vector<Quad>& quads) const;
    
    // 鏄剧ず绗﹀彿琛?
    void displaySymbolTable(const class SymbolTable& symTable) const;
    
    // 鏄剧ず鎺у埗娴佸浘
    void displayCFG(const class ControlFlowGraph& cfg) const;
    
    // 鏄剧ず鐩爣浠ｇ爜
    void displayTargetCode(const std::vector<Instruction>& instructions) const;
    
    // 浜や簰寮忚彍鍗?
    void showMainMenu() const;
    int getUserChoice() const;
    
private:
    void drawBox(int width, int height, const std::string& title = "") const;
    void drawLine(int width, char fillChar = '=') const;
};

// ==================== 瑙ｉ噴鍣?铏氭嫙鏈虹晫闈?====================
class VirtualMachineUI {
private:
    class VirtualMachine* vm;
    bool running;
    
public:
    VirtualMachineUI(class VirtualMachine* virtualMachine);
    ~VirtualMachineUI();
    
    // 鍚姩浜や簰寮忚櫄鎷熸満
    void run();
    
    // 璋冭瘯鍛戒护
    void handleCommand(const std::string& cmd);
    
    // 鏄剧ず甯姪
    void showHelp() const;
    
private:
    void displayCurrentState() const;
    void displayMemory(int start, int length) const;
    void displayRegisters() const;
    void step();
    void continueExecution();
    void setBreakpoint(int address);
};

#endif


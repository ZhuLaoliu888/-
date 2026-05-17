# 缂栬瘧鍣ㄩ」鐩枃妗?

## 1. 椤圭洰姒傝堪

鏈」鐩疄鐜颁簡涓€涓畬鏁寸殑绠€鍗曟枃娉曠紪璇戝櫒锛屽寘鎷紪璇戠殑鎵€鏈変富瑕侀樁娈碉細
- 璇嶆硶鍒嗘瀽
- 璇硶鍒嗘瀽  
- 璇箟鍒嗘瀽
- 涓棿浠ｇ爜鐢熸垚
- 浠ｇ爜浼樺寲
- 鐩爣浠ｇ爜鐢熸垚

## 2. 鏍稿績鏁版嵁缁撴瀯

### 2.1 Token缁撴瀯
```cpp
struct Token {
    TokenType type;
    std::string value;
    int line, column;
    int symTableIndex;
    int constTableIndex;
};
```

### 2.2 鍥涘厓寮忕粨鏋?
```cpp
struct Quad {
    QuadOp op;
    std::string arg1, arg2, result;
    int index;
};
```

### 2.3 绗﹀彿琛ㄩ」
```cpp
struct SymbolEntry {
    std::string name;
    SymbolKind kind;
    Type type;
    int level;
    int offset;
    // ...鍏朵粬瀛楁
};
```

## 3. 鍚勬ā鍧楄瑙?

### 3.1 璇嶆硶鍒嗘瀽鍣?(Scanner)

**鑱岃矗锛?*
- 灏嗘簮浠ｇ爜杞崲涓篢oken娴?
- 澶勭悊鍏抽敭瀛椼€佹爣璇嗙銆佸父鏁般€佽繍绠楃銆佺晫绗?

**鍏抽敭鏂规硶锛?*
- `getNextToken()` - 鑾峰彇涓嬩竴涓猅oken
- `readIdentifierOrKeyword()` - 璇嗗埆鏍囪瘑绗︽垨鍏抽敭瀛?
- `readNumber()` - 璇诲彇鏁板瓧甯告暟
- `readCharConstant()` - 澶勭悊瀛楃甯搁噺
- `readStringConstant()` - 澶勭悊瀛楃涓插父閲?

**甯告暟澶勭悊鏈猴細**
- 鏀寔鏁村瀷甯告暟锛?23, -45
- 鏀寔娴偣甯告暟锛?.14, 1.23e-4
- 鏀寔瀛楃甯搁噺锛?a'
- 鏀寔瀛楃涓插父閲忥細"hello world"

### 3.2 绗﹀彿琛ㄧ郴缁?(SymTable)

**鑱岃矗锛?*
- 绠＄悊鎵€鏈夋爣璇嗙淇℃伅
- 绠＄悊甯告暟鍜屽瓧绗︿覆
- 鏀寔宓屽浣滅敤鍩?
- 鐢熸垚娲诲姩璁板綍

**鏍稿績鎺ュ彛锛?*
```cpp
// 绗﹀彿绠＄悊
int findSymbol(const std::string& name);
bool insertSymbol(const std::string& name, SymbolKind kind, const Type& type);
SymbolEntry* getSymbol(int index);

// 甯告暟绠＄悊
int insertConstant(DataType type, const std::string& value);
int insertIntConst(int value);
int insertFloatConst(float value);

// 浣滅敤鍩熺鐞?
void enterScope();
void exitScope();
```

### 3.3 璇硶鍒嗘瀽鍣?(Parser)

**鏂规硶锛?* 閫掑綊涓嬮檷鍒嗘瀽

**瑕嗙洊鐨勮瑷€鐗规€э細**
- 鍙橀噺澹版槑锛歚int x; float y[10];`
- 鍑芥暟澹版槑锛歚int add(int a, int b) { ... }`
- 缁撴瀯浣擄細`struct Point { int x; int y; };`
- If璇彞锛歚if (cond) stmt; else stmt;`
- While寰幆锛歚while (cond) stmt;`
- 璧嬪€硷細`x = expr;`
- 杩斿洖锛歚return expr;`
- 琛ㄨ揪寮忥細瀹屾暣鐨勭畻鏈€佸叧绯汇€侀€昏緫琛ㄨ揪寮?

**鍒嗘瀽鍑芥暟缁撴瀯锛?*
```
parseProgram()
  鈫?parseDeclaration()
      鈫?parseVarDeclaration()
      鈫?parseFuncDeclaration()
      鈫?parseStructDeclaration()
  鈫?parseStatement()
      鈫?parseIfStatement()
      鈫?parseWhileStatement()
      鈫?parseBlock()
      鈫?parseAssignmentStatement()
      鈫?parseReturnStatement()
  鈫?parseExpression()
      鈫?parseLogicalOr()
      鈫?parseLogicalAnd()
      鈫?parseEquality()
      鈫?parseRelational()
      鈫?parseAdditive()
      鈫?parseMultiplicative()
      鈫?parseUnary()
      鈫?parsePrimary()
```

### 3.4 璇箟鍒嗘瀽 (Semantic)

**鑱岃矗锛?*
- 鐢熸垚鍥涘厓寮忎腑闂翠唬鐮?
- 绫诲瀷妫€鏌?
- 缈昏瘧鏂囨硶鍔ㄤ綔

**鐢熸垚鐨勫洓鍏冨紡鎿嶄綔鐮侊細**
- `QUAD_ASSIGN` - 璧嬪€?
- `QUAD_ADD/SUB/MUL/DIV/MOD` - 绠楁湳杩愮畻
- `QUAD_EQ/NE/LT/LE/GT/GE` - 鍏崇郴杩愮畻
- `QUAD_AND/OR/NOT` - 閫昏緫杩愮畻
- `QUAD_CALL` - 鍑芥暟璋冪敤
- `QUAD_RETURN` - 鍑芥暟杩斿洖
- `QUAD_FUNC_DEF/FUNC_END` - 鍑芥暟瀹氫箟杈圭晫
- `QUAD_IFGOTO/IFNOTGOTO` - 鏉′欢璺宠浆
- `QUAD_GOTO` - 鏃犳潯浠惰烦杞?
- `QUAD_LABEL` - 鏍囩
- `QUAD_ARRAY_INDEX` - 鏁扮粍璁块棶
- `QUAD_STRUCT_MEMBER` - 缁撴瀯浣撴垚鍛樿闂?

### 3.5 浠ｇ爜浼樺寲鍣?(Optimizer)

**浼樺寲鎶€鏈細**

1. **甯稿€兼姌鍙?(Constant Folding)**
   - 濡傛灉涓や釜鎿嶄綔鏁伴兘鏄父鏁帮紝鍦ㄧ紪璇戞椂璁＄畻缁撴灉
   - 渚嬶細`5 + 3` 鈫?`8`

2. **鍏叡瀛愯〃杈惧紡娑堥櫎 (CSE)**
   - 妫€娴嬬浉鍚岀殑瀛愯〃杈惧紡锛岄噸鐢ㄨ绠楃粨鏋?
   - 渚嬶細`a + b` 鍜?`a + b` 鍙绠椾竴娆?

3. **姝讳唬鐮佹秷闄?(DCE)**
   - 绉婚櫎涓嶄細琚娇鐢ㄧ殑浠ｇ爜
   - 浣跨敤娲昏穬鍒嗘瀽纭畾娲昏穬鍙橀噺

4. **澶嶅埗浼犳挱 (Copy Propagation)**
   - 灏嗗鍒惰鍙ヤ腑鐨勬簮鏇挎崲鎺夌洰鏍?
   - 渚嬶細`x = y; z = x;` 鈫?`x = y; z = y;`

5. **寰幆浼樺寲**
   - 寰幆涓嶅彉寮忓鎻?
   - 寮哄害鍓婂急

### 3.6 鐩爣浠ｇ爜鐢熸垚 (CodeGen)

**铏氭嫙鏈烘寚浠ら泦锛?*
```cpp
INST_MOV    - 鏁版嵁绉诲姩
INST_ADD    - 鍔犳硶
INST_SUB    - 鍑忔硶
INST_MUL    - 涔樻硶
INST_DIV    - 闄ゆ硶
INST_MOD    - 姹備綑
INST_CMP    - 姣旇緝
INST_JMP    - 鏃犳潯浠惰烦杞?
INST_JEQ/JNE/JLT/JLE/JGT/JGE - 鏉′欢璺宠浆
INST_CALL   - 鍑芥暟璋冪敤
INST_RET    - 鍑芥暟杩斿洖
INST_PUSH/POP - 鏍堟搷浣?
INST_HALT   - 绋嬪簭缁撴潫
```

**瀵勫瓨鍣ㄥ垎閰嶏細**
- 绠€鍗曠殑绾挎€ф壂鎻忕畻娉?
- 鏀寔瀵勫瓨鍣ㄦ孩鍑哄埌鍐呭瓨
- 16涓€氱敤瀵勫瓨鍣?(R0-R15)

### 3.7 铏氭嫙鏈?(VirtualMachine)

**鍔熻兘锛?*
- 鎵ц鐩爣浠ｇ爜
- 绠＄悊鍐呭瓨鍜屽瘎瀛樺櫒
- 鏀寔鍩烘湰鐨勮皟璇曟搷浣?

**铏氭嫙鏈虹姸鎬侊細**
```cpp
std::vector<int> registers;     // 16涓瘎瀛樺櫒
std::vector<int> memory;        // 64KB鍐呭瓨
int pc;                         // 绋嬪簭璁℃暟鍣?
int sp;                         // 鏍堟寚閽?
```

## 4. 缂栬瘧娴佺▼绀轰緥

### 4.1 婧愪唬鐮?
```
int add(int a, int b) {
    return a + b;
}

int main() {
    int x;
    x = add(3, 5);
    return 0;
}
```

### 4.2 Token娴?
```
KW_INT ID(add) LPAREN KW_INT ID(a) COMMA KW_INT ID(b) RPAREN ...
```

### 4.3 涓棿浠ｇ爜锛堝洓鍏冨紡锛?
```
0: FUNC_DEF add
1: PARAM a
2: PARAM b
3: ADD a b T0
4: RETURN T0
5: FUNC_END add
6: FUNC_DEF main
7: ASSIGN C3 C0
8: CALL add 2 T1
9: RETURN 0
10: FUNC_END main
```

### 4.4 浼樺寲鍚庣殑浠ｇ爜
```
锛堝鏋滄棤娲昏穬鍙橀噺锛屾煇浜涜祴鍊煎彲鑳借绉婚櫎锛?
```

### 4.5 鐩爣浠ｇ爜
```
0: MOV 3 R0
1: MOV 5 R1
2: CALL add
3: MOV R0 x
4: ...
```

## 5. 鏂囨硶瀹氫箟

### 5.1 閫掑綊涓嬮檷鏂囨硶

```
Program     鈫?DeclList
DeclList    鈫?Decl DeclList | Decl
Decl        鈫?VarDecl | FuncDecl | StructDecl

VarDecl     鈫?Type ID [[ NUM ]] ;
FuncDecl    鈫?Type ID ( [ParamList] ) Block
StructDecl  鈫?struct ID { FieldList } ;

Block       鈫?{ [StmtList] }
StmtList    鈫?Stmt StmtList | 蔚
Stmt        鈫?IfStmt | WhileStmt | Block | AssignStmt | ReturnStmt

IfStmt      鈫?if ( Expr ) Stmt [else Stmt]
WhileStmt   鈫?while ( Expr ) Stmt
AssignStmt  鈫?ID = Expr ;
ReturnStmt  鈫?return [Expr] ;

Expr        鈫?LogicalOrExpr
LogicalOrExpr 鈫?LogicalAndExpr (|| LogicalAndExpr)*
LogicalAndExpr 鈫?EqualityExpr (&& EqualityExpr)*
EqualityExpr 鈫?RelationalExpr ((== | !=) RelationalExpr)*
RelationalExpr 鈫?AddExpr ((<|>|<=|>=) AddExpr)*
AddExpr     鈫?MulExpr ((+|-) MulExpr)*
MulExpr     鈫?UnaryExpr ((*|/|%) UnaryExpr)*
UnaryExpr   鈫?(!|-) UnaryExpr | PrimaryExpr
PrimaryExpr 鈫?ID | NUM | ( Expr ) | FuncCall | ArrayAccess
```

## 6. 娴嬭瘯绯荤粺

### 6.1 鍗曞厓娴嬭瘯
- 璇嶆硶鍒嗘瀽娴嬭瘯
- 绗﹀彿琛ㄦ祴璇?
- 璇箟鍒嗘瀽娴嬭瘯
- 浼樺寲鍣ㄦ祴璇?
- 浠ｇ爜鐢熸垚娴嬭瘯

### 6.2 闆嗘垚娴嬭瘯
- 瀹屾暣鐨勭紪璇戞祦绋嬫祴璇?
- 鍚勪釜娴嬭瘯鐢ㄤ緥

## 7. 浣跨敤绀轰緥

### 7.1 鍩烘湰缂栬瘧
```bash
./compiler source.txt
```

### 7.2 璋冭瘯缂栬瘧
```bash
./compiler --tokens --quads --code source.txt
```

### 7.3 浼樺寲缂栬瘧
```bash
./compiler -O2 source.txt
```

### 7.4 杩愯娴嬭瘯
```bash
./compiler --test
```

## 8. 鎵╁睍鎬?

### 8.1 鍙墿灞曠殑璇█鐗规€?
- 鏇村鐨勮繍绠楃锛堜綅杩愮畻銆佷綅绉荤瓑锛?
- 鎸囬拡鍜屾寚閽堣繍绠?
- 鍔ㄦ€佸唴瀛樺垎閰?
- 寮傚父澶勭悊
- 闈㈠悜瀵硅薄鐗规€э紙绫汇€佺户鎵匡級

### 8.2 鍙墿灞曠殑浼樺寲
- 鏁版嵁娴佸垎鏋?
- 鍊肩紪鍙?
- SSA褰㈠紡
- 寰幆灞曞紑
- 鍐呰仈鍑芥暟

### 8.3 鍙墿灞曠殑鍚庣
- 涓嶅悓鐨勭洰鏍囨灦鏋勶紙x86銆丄RM绛夛級
- JIT缂栬瘧
- LLVM闆嗘垚

## 9. 鎬ц兘鎸囨爣

- **缂栬瘧閫熷害**锛氬彇鍐充簬婧愭枃浠跺ぇ灏忥紝閫氬父绾挎€ф椂闂?
- **鍐呭瓨浣跨敤**锛氬彇鍐充簬婧愭枃浠跺ぇ灏忓拰浼樺寲绾у埆
- **浠ｇ爜澶у皬**锛氬師浠ｇ爜绾?000琛孋++浠ｇ爜
- **鏀寔鐨勪唬鐮?*锛氬彲缂栬瘧鍜屾墽琛岀畝鍗曠▼搴忥紙鍑犵櫨琛屽埌鍑犲崈琛岋級

## 10. 宸茬煡闄愬埗

1. 绗﹀彿琛ㄤ娇鐢ㄧ畝鍗曠殑绾挎€ф煡鎵撅紝澶ц妯＄▼搴忓彲鑳芥€ц兘涓嶄匠
2. 娌℃湁瀹炵幇鎸囬拡鍜屽姩鎬佸唴瀛?
3. 鍑芥暟宓屽瀹氫箟鏀寔鏈夐檺
4. 娴偣绮惧害澶勭悊绠€鍖?
5. 铏氭嫙鏈烘寚浠ら泦鐩稿绠€鍗?

## 11. 鏈潵鏀硅繘鏂瑰悜

1. 瀹炵幇鏇村鏉傜殑浼樺寲绠楁硶锛堝寰幆涓嶅彉寮忔娴嬶級
2. 鏀寔鏇村鐨勮瑷€鐗规€?
3. 鎬ц兘浼樺寲锛堝搱甯岃〃鐢ㄤ簬绗﹀彿琛ㄦ煡璇級
4. 鐢熸垚鐪熷疄鐨勬満鍣ㄤ唬鐮?
5. 璋冭瘯淇℃伅鏀寔
6. 鏇村畬鍠勭殑閿欒鎭㈠

---

**鏂囨。鏇存柊鏃堕棿锛?* 2024骞?
**鐗堟湰锛?* 1.0

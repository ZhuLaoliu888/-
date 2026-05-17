# 椤圭洰璐＄尞璇存槑

## 浜哄憳鍒嗗伐涓庤础鐚害

鏈」鐩敱5鍚嶆垚鍛樼粍鎴愶紝姣忎汉璐熻矗缂栬瘧鍣ㄧ殑涓嶅悓鏍稿績妯″潡銆?

### 涓€銆侀儜鏄婄繑 (璐＄尞搴?30%) - 璇箟鍒嗘瀽銆佷紭鍖栥€佺洰鏍囦唬鐮佺敓鎴?

**璐熻矗妯″潡锛?*
- Semantic.h / Semantic.cpp
- Optimizer.h / Optimizer.cpp  
- CodeGen.h / CodeGen.cpp

**鏍稿績鑱岃矗锛?*

1. **璇箟鍒嗘瀽涓庝腑闂翠唬鐮佺敓鎴?(Semantic)**
   - 瀹炵幇瀹屾暣鐨勭炕璇戞枃娉曞姩浣?
     - 鍙橀噺澹版槑銆佽祴鍊笺€佽〃杈惧紡
     - 鎺у埗娴佽鍙ワ紙if/while锛?
     - 鏁扮粍銆佺粨鏋勪綋銆佸嚱鏁板鐞?
   - 鐢熸垚缁熶竴鐨勫洓鍏冨紡涓棿浠ｇ爜琛ㄧず
   - 璋冪敤绗﹀彿琛ㄦ帴鍙ｅ～鍐欐爣璇嗙淇℃伅
   - 澶勭悊浣滅敤鍩熷祵濂?
   - 鐢熸垚鍑芥暟瀹氫箟銆佽皟鐢ㄣ€佽繑鍥炵殑鍥涘厓寮忓簭鍒?
   - 绫诲瀷妫€鏌ュ拰璇箟閿欒鎶ュ憡

2. **浼樺寲鍣?(Optimizer)**
   - 鍩烘湰鍧楀垝鍒嗙畻娉?
   - 鏋勫缓鎺у埗娴佸浘锛圕FG锛?
   - 瀹炵幇鍚勭浼樺寲PASS锛?
     - 甯稿€艰〃杈惧紡鎶樺彔
     - 鍏叡瀛愯〃杈惧紡娑堥櫎锛圕SE锛?
     - 鍒犻櫎鏃犵敤璧嬪€硷紙姝讳唬鐮佹秷闄わ級
     - 寰幆浼樺寲
     - 澶嶅埗浼犳挱
   - 杈撳嚭浼樺寲鍚庣殑鍥涘厓寮忓簭鍒?

3. **鐩爣浠ｇ爜鐢熸垚 (CodeGen)**
   - 瀹氫箟铏氭嫙鏈烘寚浠ら泦锛圧ISC椋庢牸锛?
   - 娲昏穬淇℃伅鍒嗘瀽鍜岀敓鎴?
   - 浠庡洓鍏冨紡鐢熸垚鐩爣鎸囦护
   - 瀵勫瓨鍣ㄥ垎閰嶏紙绾挎€ф壂鎻忔垨璐┆锛?
   - 瀛樺偍绠＄悊锛堝眬閮ㄥ彉閲忋€佷复鏃跺彉閲忋€佹暟缁?缁撴瀯浣撳鍧€锛?
   - 瀹炵幇铏氭嫙鏈烘墽琛屽紩鎿?

**鍏抽敭浠ｇ爜鐗囨锛?*

```cpp
// 鍥涘厓寮忕敓鎴?
int emitQuad(QuadOp op, const std::string& arg1,
            const std::string& arg2, const std::string& result);

// 浼樺寲鎵ц
void Optimizer::optimize(const std::vector<Quad>& input, 
                         std::vector<Quad>& output);

// 浠ｇ爜鐢熸垚
void CodeGenerator::generateCode();
```

**璐＄尞鐐瑰垎鏋愶細**
- 浠ｇ爜閲忓法澶э紙绾?000琛岋級
- 绠楁硶澶嶆潅搴︽渶楂橈紙CFG銆佹椿璺冨垎鏋愩€佸瘎瀛樺櫒鍒嗛厤锛?
- 鏄紪璇戝櫒鐨勫績鑴忓拰涓灑
- 鐩存帴褰卞搷缂栬瘧缁撴灉鐨勬纭€у拰鏁堢巼
- 鍥犳璐＄尞搴︽渶楂橈紙30%锛?

---

### 浜屻€侀儜瀛愬ⅷ (璐＄尞搴?25%) - 璇硶鍒嗘瀽鍣?

**璐熻矗妯″潡锛?*
- Parser.h / Parser.cpp
- ParseTable.h锛堣嚜鍔ㄧ敓鎴愮浉鍏宠緟鍔╋級

**鏍稿績鑱岃矗锛?*

1. **璇硶鍒嗘瀽鍣ㄤ富妗嗘灦 (Parser)**
   - 閲囩敤閫掑綊涓嬮檷娉曚綔涓轰富妗嗘灦
   - 涓烘墍鏈夐潪缁堢粨绗︾紪鍐欏垎鏋愬嚱鏁?
   - 瀵硅〃杈惧紡绛変紭鍏堢骇澶嶆潅鐨勯儴鍒嗭紝缁撳悎杩愮畻绗︿紭鍏堢骇鍒嗘瀽
   - 瑕嗙洊鎵╁睍鏂囨硶锛?
     - if銆亀hile銆佸鍚堣鍙?
     - 鏁扮粍澹版槑涓庤闂?
     - 缁撴瀯浣撳畾涔変笌鎴愬憳璁块棶
     - 鍑芥暟瀹氫箟涓庤皟鐢?
   - 璋冪敤璇箟鍔ㄤ綔鍑芥暟杩涜缈昏瘧
   - 閿欒鎭㈠涓庢姤鍛?

2. **鍒嗘瀽琛ㄨ嚜鍔ㄧ敓鎴愶紙涓庨儜鏄婄繑鍗忎綔锛?*
   - 灏嗘枃娉曡浆鍖栦负LL(1)鎴朣LR鍒嗘瀽琛?
   - 瀹炵幇select闆嗗悎鑷姩璁＄畻
   - FIRST銆丗OLLOW銆丼ELECT鐢熸垚鍣?
   - 鐢熸垚鍙敱LL鎴朙R鍒嗘瀽鍣ㄤ娇鐢ㄧ殑鍒嗘瀽琛?

**鍒嗘瀽鍑芥暟缁撴瀯锛?*

```cpp
bool Parser::parseProgram();
bool Parser::parseDeclaration();
bool Parser::parseStatement();
bool Parser::parseExpression();
bool Parser::parseLogicalOr();
bool Parser::parseAdditive();
// ... 绛夌瓑
```

**鐗圭偣锛?*
- 瀹炵幇浜嗗畬鏁寸殑琛ㄨ揪寮忎紭鍏堢骇瑙ｆ瀽
- 鏀寔鎵€鏈夎瑷€鐗规€х殑瑙ｆ瀽
- 娓呮櫚鐨勯敊璇畾浣嶄俊鎭?
- 涓庤涔夊垎鏋愯В鑰?

**璐＄尞鐐瑰垎鏋愶細**
- 璇硶鍒嗘瀽鍣ㄦ槸鍓嶇鐨勯鏋?
- 浠ｇ爜閲忚緝澶э紙绾?00琛岋級
- 闇€瑕佷笌鑷姩宸ュ叿闆嗘垚
- 鏀拺鍏ㄩ儴璇█鐗规€х殑瑙ｆ瀽
- 璐＄尞搴?5%

---

### 涓夈€侀粍闆煄 (璐＄尞搴?15%) - 璇嶆硶鍒嗘瀽鍣?

**璐熻矗妯″潡锛?*
- Scanner.h / Scanner.cpp

**鏍稿績鑱岃矗锛?*

1. **鎵弿鍣ㄦ牳蹇?(Scanner)**
   - 璇嗗埆鍚勭被鍗曡瘝锛?
     - 鍏抽敭瀛楋紙if銆亀hile銆乮nt绛夛級
     - 鏍囪瘑绗︼紙鍙橀噺鍚嶃€佸嚱鏁板悕绛夛級
     - 鏁村瀷甯告暟銆佸疄鏁板父鏁?
     - 瀛楃甯搁噺銆佸瓧绗︿覆甯搁噺
     - 鐣岀鍜岃繍绠楃
   
2. **甯告暟澶勭悊鏈?(ConstantProcessor)**
   - 鏁存暟甯告暟锛氭敮鎸佸崄杩涘埗锛屽彲閫夌殑璐熷彿
   - 瀹炴暟甯告暟锛氬寘鎷瀛﹁鏁版硶锛?.23e-4锛?
   - 瀛楃甯搁噺锛氬崟寮曞彿鎷捣鐨勫崟瀛楃
   - 瀛楃涓插父閲忥細鍙屽紩鍙锋嫭璧风殑瀛楃搴忓垪
   
3. **鍏朵粬鍔熻兘**
   - 澶勭悊娉ㄩ噴锛?/锛?
   - 澶勭悊绌虹櫧鍜屾崲琛?
   - 杩斿洖Token搴忓垪
   - 涓庣鍙疯〃浜や簰

**Token璇嗗埆娴佺▼锛?*

```cpp
Token Scanner::getNextToken() {
    skipWhitespace();
    
    if (isIdentifierStart(ch))
        return readIdentifierOrKeyword();
    else if (isDigit(ch))
        return readNumber();
    else if (ch == '\'')
        return readCharConstant();
    else if (ch == '"')
        return readStringConstant();
    else
        return readOperatorOrDelimiter();
}
```

**璐＄尞鐐瑰垎鏋愶細**
- 璇嶆硶鍒嗘瀽鏄紪璇戝櫒鍏ュ彛
- 鏄悗缁垎鏋愮殑鍩虹
- 閫昏緫鐩稿娓呮櫚
- 瀛楃鍜屽瓧绗︿覆甯搁噺澶勭悊澧炲姞澶嶆潅搴?
- 璐＄尞搴?5%

---

### 鍥涖€佹潕鐐庡 (璐＄尞搴?15%) - 鏂囨硶璁捐涓庢祴璇?

**璐熻矗妯″潡锛?*
- Grammar.h / Grammar.cpp
- Test.h / Test.cpp

**鏍稿績鑱岃矗锛?*

1. **鏂囨硶瀹氫箟涓庤嚜鍔ㄧ敓鎴愬伐鍏?(Grammar)**
   - 缁欏嚭瀹屾暣鐨勪骇鐢熷紡闆嗗悎锛岃鐩栵細
     - if銆亀hile銆佸鍚堣鍙?
     - 鏁扮粍銆佺粨鏋勪綋銆佸嚱鏁?
   - 瀹炵幇FIRST銆丗OLLOW銆丼ELECT闆嗗悎鐨勮嚜鍔ㄨ绠?
   - 杈撳嚭闆嗗悎缁撴灉渚涜娉曞垎鏋愬櫒浣跨敤
   - 鏂囨硶鍐茬獊妫€娴?
   - LL(1)鎴朙R鍒嗘瀽琛ㄧ殑鑷姩鐢熸垚鍣?
   - 鏂囨硶姝ｇ‘鎬ч獙璇?

**鏂囨硶瀹炵幇锛?*

```cpp
void Grammar::computeFirstSet();    // 璁＄畻FIRST闆?
void Grammar::computeFollowSet();   // 璁＄畻FOLLOW闆?
void Grammar::computeSelectSet();   // 璁＄畻SELECT闆?
bool Grammar::isLL1();              // 妫€鏌L(1)鎬ц川
```

2. **娴嬭瘯鐢ㄤ緥璁捐涓庣郴缁熼獙璇?(Test)**
   - 涓烘瘡涓瑷€鐗规€х紪鍐欐纭殑娴嬭瘯婧愮▼搴?
   - 瑕嗙洊姝ｅ父鎵ц銆佽竟鐣屻€侀敊璇€佸祵濂楀鏉傛儏鍐?
   - 缂栧啓娴嬭瘯椹卞姩绋嬪簭
   - 缂栬瘧鎵€鏈夋祴璇曠敤渚?
   - 鑷姩姣斿鍚勯樁娈佃緭鍑轰笌棰勬湡缁撴灉
   - 闂鍙戠幇鍜屽弽棣?

**娴嬭瘯妗嗘灦锛?*

```cpp
class TestDriver {
    void runAllTests();
    bool runTestCase(const std::string& testName);
};

class TestCases {
    static const char* test_var_decl;
    static const char* test_array_access;
    static const char* test_func_call;
    // ... 鍏朵粬娴嬭瘯鐢ㄤ緥
};
```

**璐＄尞鐐瑰垎鏋愶細**
- 璐熻矗鏂囨硶褰㈠紡鍖栭獙璇?
- 寮€鍙戣嚜鍔ㄥ伐鍏凤紝鎻愬崌鐞嗚娣卞害
- 閫氳繃绯荤粺娴嬭瘯淇濊瘉杞欢璐ㄩ噺
- 璐＄尞搴?5%

---

### 浜斻€佸磾鍏嗘枌 (璐＄尞搴?15%) - 鍏ㄥ眬鏋舵瀯銆佺鍙疯〃銆侀泦鎴?

**璐熻矗妯″潡锛?*
- Global.h
- SymTable.h / SymTable.cpp
- main.cpp
- UI.h / UI.cpp锛堝彲閫夛級

**鏍稿績鑱岃矗锛?*

1. **鍏ㄥ眬鏁版嵁缁撴瀯涓庣紪鐮佸畾涔?(Global.h)**
   - Token缁撴瀯瀹氫箟
   - 鍥涘厓寮忕粨鏋?
   - 鐩爣鎸囦护缁撴瀯
   - 绫诲瀷瀹氫箟
   - 绗﹀彿绉嶇被鏋氫妇
   - 鎿嶄綔鐮佹灇涓?
   - 缁熶竴鎵€鏈夋ā鍧楃殑鏁版嵁缁撴瀯

2. **绗﹀彿琛ㄤ笌娲诲姩璁板綍 (SymTable)**
   - 鏀寔澶嶆潅绫诲瀷鐨勭鍙疯〃缁撴瀯锛?
     - 鍩虹绫诲瀷锛坕nt銆乫loat绛夛級
     - 鏁扮粍銆佺粨鏋勪綋銆佸嚱鏁?
   - 宓屽浣滅敤鍩熸敮鎸?
   - 娲诲姩璁板綍甯冨眬锛?
     - 杩炴帴鏁版嵁鍖?
     - 褰㈠弬鍖?
     - 灞€閮ㄥ彉閲忓尯锛堝寘鎷暟缁?缁撴瀯浣擄級
     - 涓存椂鍙橀噺鍖?
   - 甯告暟琛ㄥ拰瀛楃涓茶〃绠＄悊
   - 涓鸿瘝娉曘€佽涔夈€佷唬鐮佺敓鎴愭彁渚涙帴鍙?

**绗﹀彿琛ㄦ帴鍙ｏ細**

```cpp
class SymbolTable {
    int findSymbol(const std::string& name);
    bool insertSymbol(const std::string& name, SymbolKind kind, const Type& type);
    void enterScope();
    void exitScope();
    int insertConstant(DataType type, const std::string& value);
    std::string generateLabel();
};
```

3. **涓荤▼搴忛泦鎴?(main.cpp)**
   - 鍛戒护琛屽弬鏁拌В鏋?
   - 缂栬瘧娴佺▼涓茶仈锛?
     1. 鍒濆鍖栫鍙疯〃銆佸父鏁拌〃
     2. 璇嶆硶鍒嗘瀽
     3. 璇硶鍒嗘瀽
     4. 涓棿浠ｇ爜鐢熸垚
     5. 浠ｇ爜浼樺寲
     6. 鐩爣浠ｇ爜鐢熸垚
   - 缁撴灉灞曠ず
   - 缁熻淇℃伅杈撳嚭

4. **鍙鍖栦笌璋冭瘯鐣岄潰 (UI - 鍙€夊姞鍒?**
   - 绠€鍗曠殑鏂囨湰鐣岄潰
   - 鍥涘厓寮忋€佺鍙疯〃銆佺洰鏍囦唬鐮佸睍绀?
   - 铏氭嫙鏈轰氦浜掑紡璋冭瘯
   - 鍛戒护琛岃皟璇曟敮鎸?

**缂栬瘧娴佺▼锛?*

```cpp
int compileFile(const std::string& sourceFile, const CompilerOptions& options) {
    // 1. 鍒濆鍖?
    SymbolTable symTable;
    
    // 2. 璇嶆硶鍒嗘瀽
    Scanner scanner(sourceFile, symTable);
    
    // 3. 璇硶鍒嗘瀽
    Parser parser(scanner, symTable, grammar, semantic);
    parser.parseProgram();
    
    // 4. 浼樺寲
    Optimizer optimizer(options.optimizationLevel);
    optimizer.optimize(semantic.getQuads(), optimized);
    
    // 5. 浠ｇ爜鐢熸垚
    CodeGenerator codegen(optimized, symTable);
    codegen.generateCode();
}
```

**璐＄尞鐐瑰垎鏋愶細**
- 瀹氫箟鏁翠釜椤圭洰鐨勫熀纭€缁撴瀯
- 璐熻矗鏍稿績鐨勭鍙疯〃绯荤粺锛堟敮鎸佸鏉傜被鍨嬶級
- 瀹屾垚绯荤粺闆嗘垚锛屼娇鍚勬ā鍧楀崗璋冨伐浣?
- 鍙兘鐨勫彲瑙嗗寲鏄姞鍒嗛」
- 鏄」鐩兘鍚﹂『鍒╄仈璋冪殑鍏抽敭
- 璐＄尞搴?5%

---

## 璐＄尞搴︾粺璁?

| 鎴愬憳 | 妯″潡 | 浠ｇ爜閲?| 绠楁硶澶嶆潅搴?| 璐＄尞搴?|
|------|------|--------|----------|--------|
| 閮戞槉缈?| 璇箟/浼樺寲/浠ｇ爜鐢熸垚 | 2000+ | 鏈€楂?| 30% |
| 閮戝瓙澧?| 璇硶鍒嗘瀽 | 800+ | 楂?| 25% |
| 榛勯洩鍩?| 璇嶆硶鍒嗘瀽 | 500+ | 涓?| 15% |
| 鏉庣値瀹?| 鏂囨硶/娴嬭瘯 | 600+ | 楂?| 15% |
| 宕斿厗鏂?| 鍏ㄥ眬/绗﹀彿琛?闆嗘垚 | 700+ | 楂?| 15% |
| **鍚堣** | **5涓牳蹇冩ā鍧?* | **4600+** | - | **100%** |

---

## 妯″潡渚濊禆鍏崇郴

```
Global.h (鍩虹瀹氫箟)
    鈫?
SymTable 鈫?Scanner 鈫?Parser 鈫?Semantic
                        鈫?        鈫?
                    Grammar  Optimizer
                              鈫?
                          CodeGen
                              鈫?
                          UI (鍙€?
```

---

## 寮€鍙戝缓璁?

1. **閮戞槉缈?* 闇€瑕佹渶鏃╁惎鍔紝鍥犱负鍚庣画妯″潡閮戒緷璧栦簬鍥涘厓寮忓畾涔?
2. **宕斿厗鏂?* 闇€瑕佸敖鏃╁畾涔塆lobal.h鍜孲ymTable锛屼负鍏朵粬妯″潡鎻愪緵鍩虹
3. **榛勯洩鍩?* 鍙互鐙珛寮€鍙戯紝浣嗛渶瑕丟lobal.h涓殑Token瀹氫箟
4. **閮戝瓙澧?* 渚濊禆浜嶴canner鍜孏rammar
5. **鏉庣値瀹?* 鍙互涓庡紑鍙戝苟琛岋紝浣嗘祴璇曢渶瑕佸湪鏁翠綋闆嗘垚鍚庤繘琛?

---

## 娴嬭瘯璐ｄ换

- **榛勯洩鍩?* - 璐熻矗Scanner鐨勫崟鍏冩祴璇?
- **閮戝瓙澧?* - 璐熻矗Parser鐨勫崟鍏冩祴璇? 
- **閮戞槉缈?* - 璐熻矗Semantic銆丱ptimizer銆丆odeGen鐨勫崟鍏冩祴璇?
- **鏉庣値瀹?* - 璐熻矗闆嗘垚娴嬭瘯鍜屾祴璇曠敤渚嬬紪鍐?
- **宕斿厗鏂?* - 璐熻矗绯荤粺闆嗘垚娴嬭瘯

---

## 浠ｇ爜瀹℃煡娓呭崟

鍦ㄦ彁浜や唬鐮佸墠锛岃妫€鏌ワ細

- [ ] 浠ｇ爜绗﹀悎C++17鏍囧噯
- [ ] 浣跨敤浜唒roject鐨勫叏灞€瀹氫箟鍜屾暟鎹粨鏋?
- [ ] 姝ｇ‘璋冪敤浜哠ymbolTable鐨勬帴鍙?
- [ ] 瀹炵幇浜嗗繀瑕佺殑閿欒澶勭悊
- [ ] 娣诲姞浜嗘敞閲婂拰鏂囨。
- [ ] 杩涜浜嗗熀鏈殑鍗曞厓娴嬭瘯
- [ ] 娌℃湁寮曞叆涓嶅繀瑕佺殑渚濊禆

---

**椤圭洰寮€濮嬫椂闂达細** 2024骞?
**鐗堟湰锛?* 1.0

# 椤圭洰鏂囦欢妫€鏌ユ竻鍗?

浣跨敤姝ゆ竻鍗曢獙璇佹墍鏈夌紪璇戝櫒鏂囦欢鏄惁宸叉纭垱寤恒€?

## 鏍稿績婧愭枃浠舵鏌?

### 涓昏绋嬪簭鏂囦欢

- [ ] main.cpp (绾?50琛?
- [ ] Global.h (绾?50琛?

### 绗﹀彿琛ㄦā鍧?

- [ ] SymTable.h (绾?00琛?
- [ ] SymTable.cpp (绾?00琛?

### 璇嶆硶鍒嗘瀽妯″潡

- [ ] Scanner.h (绾?0琛?
- [ ] Scanner.cpp (绾?00琛?

### 璇硶鍒嗘瀽妯″潡

- [ ] Parser.h (绾?0琛?
- [ ] Parser.cpp (绾?00琛?

### 璇箟鍒嗘瀽妯″潡

- [ ] Semantic.h (绾?0琛?
- [ ] Semantic.cpp (绾?00琛?

### 浼樺寲妯″潡

- [ ] Optimizer.h (绾?0琛?
- [ ] Optimizer.cpp (绾?50琛?

### 浠ｇ爜鐢熸垚妯″潡

- [ ] CodeGen.h (绾?0琛?
- [ ] CodeGen.cpp (绾?50琛?

### 鏂囨硶鍒嗘瀽妯″潡

- [ ] Grammar.h (绾?0琛?
- [ ] Grammar.cpp (绾?50琛?

### 娴嬭瘯绯荤粺

- [ ] Test.h (绾?0琛?
- [ ] Test.cpp (绾?00琛?

### 鐢ㄦ埛鐣岄潰妯″潡

- [ ] UI.h (绾?0琛?
- [ ] UI.cpp (绾?50琛?

## 鏋勫缓閰嶇疆鏂囦欢

- [ ] CMakeLists.txt
- [ ] Makefile
- [ ] .gitignore (鍙€?

## 鏂囨。鏂囦欢

### 鏍圭洰褰曟枃妗?

- [ ] README.md (蹇€熷紑濮嬫寚鍗?
- [ ] PROJECT_SUMMARY.md (椤圭洰鎬荤粨)
- [ ] CHECKLIST.md (鏈枃浠?

### 鏂囨。鐩綍

- [ ] docs/DESIGN.md (璇︾粏璁捐鏂囨。)
- [ ] docs/USAGE.md (浣跨敤鎸囧崡)
- [ ] docs/CONTRIBUTION.md (璐＄尞璇存槑)

## 娴嬭瘯鏂囦欢

- [ ] testcases/test_var_decl.txt
- [ ] testcases/test_array_access.txt
- [ ] testcases/test_if_statement.txt
- [ ] testcases/test_while_statement.txt
- [ ] testcases/test_func_call.txt
- [ ] testcases/test_struct_decl.txt
- [ ] testcases/test_expr.txt

## 楠岃瘉姝ラ

### 1. 鐩綍缁撴瀯楠岃瘉

```bash
cd C:\Users\24642\Desktop\Compiler
dir /s
```

搴旇鐪嬪埌浠ヤ笅鐩綍缁撴瀯锛?
```
Compiler/
鈹溾攢鈹€ docs/
鈹溾攢鈹€ testcases/
鈹斺攢鈹€ (鎵€鏈夋簮鏂囦欢鍜岄厤缃枃浠?
```

### 2. 婧愭枃浠惰鏁?

杩愯浠ヤ笅鍛戒护楠岃瘉婧愭枃浠舵暟閲忥細

```bash
# Windows PowerShell
Get-ChildItem *.cpp, *.h | Measure-Object | Select-Object Count

# 搴旇鏄剧ず 22 涓枃浠讹紙11涓?cpp + 11涓?h锛?
```

### 3. 缂栬瘧楠岃瘉

```bash
# 鏂规硶1锛氫娇鐢–Make
mkdir build
cd build
cmake ..
cmake --build .

# 鏂规硶2锛氫娇鐢∕akefile
make

# 鏂规硶3锛氫娇鐢╣++
g++ -std=c++17 -o compiler *.cpp
```

### 4. 杩愯娴嬭瘯

```bash
.\compiler.exe --test
```

## 鏂囦欢澶у皬浼拌

| 鏂囦欢绫诲瀷 | 浼拌琛屾暟 | 浼拌鏁伴噺 |
|---------|--------|--------|
| .cpp鏂囦欢 | 3500-4000琛?| 11涓?|
| .h鏂囦欢 | 700-900琛?| 11涓?|
| 鏂囨。鏂囦欢 | 1500-2000琛?| 4涓?|
| 閰嶇疆鏂囦欢 | 100-200琛?| 2涓?|
| 娴嬭瘯鏂囦欢 | 300-400琛?| 7涓?|
| **鎬昏** | **6100-7500琛?* | **35+涓?* |

## 蹇€熷惎鍔?

瀹屾垚涓婅堪妫€鏌ュ悗锛屽彲浠ヤ娇鐢細

```bash
# 缂栬瘧
mkdir build && cd build && cmake .. && cmake --build .

# 杩愯娴嬭瘯
.\compiler.exe --test

# 缂栬瘧绀轰緥
.\compiler.exe --tokens --quads testcases\test_var_decl.txt
```

## 鏁呴殰鎺掗櫎

### 闂1锛欳Make鏈壘鍒?

**瑙ｅ喅鏂规锛?*
- 瀹夎CMake (https://cmake.org)
- 鎴栦娇鐢?`Makefile`: `make`
- 鎴栫洿鎺ヤ娇鐢╣++: `g++ -std=c++17 -o compiler *.cpp`

### 闂2锛氱紪璇戦敊璇?

**妫€鏌ラ」锛?*
- [ ] C++17缂栬瘧鍣ㄦ敮鎸?
- [ ] 鎵€鏈夊ご鏂囦欢閮藉凡鍒涘缓
- [ ] 鎵€鏈夋簮鏂囦欢閮藉凡鍒涘缓
- [ ] 娌℃湁璇硶閿欒

### 闂3锛氳繍琛屾椂宕╂簝

**妫€鏌ラ」锛?*
- [ ] 鎵€鏈夋ā鍧楅兘琚纭紪璇?
- [ ] 绗﹀彿琛ㄥ凡姝ｇ‘鍒濆鍖?
- [ ] 娴嬭瘯杈撳叆鏂囦欢瀛樺湪

## 鎺ㄨ崘鐨勯獙璇侀『搴?

1. **鏂囦欢瀛樺湪鎬ф鏌?* - 纭繚鎵€鏈夋枃浠堕兘宸插垱寤?
2. **缂栬瘧妫€鏌?* - 纭繚浠ｇ爜鑳芥纭紪璇?
3. **鍗曞厓娴嬭瘯** - 杩愯 `--test` 楠岃瘉鍚勬ā鍧?
4. **闆嗘垚娴嬭瘯** - 浣跨敤绀轰緥浠ｇ爜娴嬭瘯瀹屾暣娴佺▼
5. **鎬ц兘娴嬭瘯** - 娴嬭瘯浼樺寲鍣ㄦ晥鏋?

## 鐗堟湰淇℃伅

| 椤圭洰 | 鐗堟湰 |
|------|------|
| C++鏍囧噯 | C++17 |
| CMake鐗堟湰 | 3.10+ |
| 缂栬瘧鍣?| GCC 7.0+ / Clang 5.0+ / MSVC 2015+ |

## 鑱旂郴涓庢敮鎸?

濡傛湁闂锛岃鍙傝€冿細
- README.md - 蹇€熷紑濮?
- docs/USAGE.md - 璇︾粏浣跨敤璇存槑
- docs/DESIGN.md - 璁捐鏂囨。
- docs/CONTRIBUTION.md - 鍥㈤槦鍒嗗伐璇存槑

---

**鏈€鍚庢洿鏂帮細** 2024骞?鏈?
**鐘舵€侊細** 鉁?鎵€鏈夋枃浠跺凡鍒涘缓

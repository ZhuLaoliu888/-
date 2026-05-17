# 缂栬瘧鍣ㄤ娇鐢ㄦ寚鍗?

## 涓€銆佸揩閫熷紑濮?

### 1.1 缂栬瘧椤圭洰

```bash
cd C:\Users\24642\Desktop\Compiler

# 浣跨敤CMake
mkdir build
cd build
cmake ..
cmake --build .

# 鎴栦娇鐢╣++/clang
g++ -std=c++17 -o compiler *.cpp *.h
```

### 1.2 杩愯缂栬瘧鍣?

```bash
# 缂栬瘧涓€涓簮鏂囦欢
.\compiler.exe example.txt

# 鏄剧ず甯姪
.\compiler.exe --help
```

## 浜屻€佸懡浠よ閫夐」璇﹁В

### 2.1 浼樺寲绾у埆

```bash
# 鏃犱紭鍖?
.\compiler.exe -O0 source.txt

# 鍩虹浼樺寲锛堥粯璁わ級
.\compiler.exe -O1 source.txt

# 婵€杩涗紭鍖?
.\compiler.exe -O2 source.txt
```

### 2.2 璋冭瘯閫夐」

```bash
# 鏄剧ずToken娴?
.\compiler.exe --tokens source.txt

# 鏄剧ず鍥涘厓寮?
.\compiler.exe --quads source.txt

# 鏄剧ず浼樺寲鍚庣殑鍥涘厓寮?
.\compiler.exe --optimized source.txt

# 鏄剧ず鐢熸垚鐨勭洰鏍囦唬鐮?
.\compiler.exe --code source.txt

# 缁勫悎浣跨敤
.\compiler.exe --tokens --quads --code source.txt
```

### 2.3 杈撳嚭閫夐」

```bash
# 鎸囧畾杈撳嚭鏂囦欢
.\compiler.exe -o output.bin source.txt

# 浠呯敓鎴愭眹缂栦唬鐮?
.\compiler.exe -S source.txt
```

### 2.4 娴嬭瘯鍜屾枃娉?

```bash
# 杩愯鍗曞厓娴嬭瘯
.\compiler.exe --test

# 鏄剧ず鏂囨硶淇℃伅
.\compiler.exe --grammar
```

## 涓夈€佹簮浠ｇ爜绀轰緥

### 3.1 鍙橀噺澹版槑鍜岃祴鍊?

```c
int x;
float y;
char c;
string s;

x = 10;
y = 3.14;
c = 'A';
s = "hello";
```

### 3.2 鏁扮粍浣跨敤

```c
int arr[10];
int matrix[5];

arr[0] = 42;
arr[1] = arr[0] + 8;
matrix[0] = arr[1] * 2;
```

### 3.3 缁撴瀯浣撳畾涔?

```c
struct Point {
    int x;
    int y;
};

struct Rectangle {
    int width;
    int height;
    int area;
};
```

### 3.4 鍑芥暟瀹氫箟

```c
int add(int a, int b) {
    return a + b;
}

float divide(float x, float y) {
    if (y == 0) {
        return 0;
    }
    return x / y;
}

void printValue(int val) {
    // 鍙互鏈夊鏉¤鍙?
}
```

### 3.5 鎺у埗娴?

#### If璇彞
```c
int x;
x = 5;

if (x > 0) {
    x = x + 1;
}

if (x > 10) {
    x = 100;
} else {
    x = 50;
}
```

#### While寰幆
```c
int i;
i = 0;

while (i < 10) {
    i = i + 1;
}

int sum;
sum = 0;
int n;
n = 100;

while (n > 0) {
    sum = sum + n;
    n = n - 1;
}
```

### 3.6 琛ㄨ揪寮?

```c
int a, b, c;
a = 10;
b = 20;

// 绠楁湳琛ㄨ揪寮?
c = a + b;
c = a - b;
c = a * b;
c = a / b;
c = a % b;

// 鍏崇郴琛ㄨ揪寮?
if (a < b) { /* ... */ }
if (a <= b) { /* ... */ }
if (a > b) { /* ... */ }
if (a >= b) { /* ... */ }
if (a == b) { /* ... */ }
if (a != b) { /* ... */ }

// 閫昏緫琛ㄨ揪寮?
if (a > 0 && b > 0) { /* ... */ }
if (a > 0 || b > 0) { /* ... */ }
if (!(a > 0)) { /* ... */ }

// 澶嶆潅琛ㄨ揪寮?
c = (a + b) * (a - b);
c = a * b + a / b - a % b;
```

### 3.7 鍑芥暟璋冪敤

```c
int add(int x, int y) {
    return x + y;
}

int multiply(int x, int y) {
    return x * y;
}

int main() {
    int result;
    result = add(3, 5);
    result = multiply(result, 2);
    return 0;
}
```

## 鍥涖€佸畬鏁寸ず渚嬬▼搴?

### 4.1 璁＄畻闃朵箻

```c
int factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main() {
    int result;
    result = factorial(5);
    return 0;
}
```

### 4.2 姹傚拰

```c
int sum(int n) {
    int result;
    result = 0;
    int i;
    i = 1;
    
    while (i <= n) {
        result = result + i;
        i = i + 1;
    }
    
    return result;
}

int main() {
    int total;
    total = sum(100);
    return 0;
}
```

### 4.3 鏁扮粍澶勭悊

```c
int main() {
    int arr[10];
    int i;
    int sum;
    
    i = 0;
    while (i < 10) {
        arr[i] = i * 2;
        i = i + 1;
    }
    
    sum = 0;
    i = 0;
    while (i < 10) {
        sum = sum + arr[i];
        i = i + 1;
    }
    
    return sum;
}
```

## 浜斻€佺紪璇戣緭鍑鸿В閲?

### 5.1 Token娴佺ず渚?

```
Token Stream:
  [0] int
  [1] x
  [2] ;
  [3] x
  [4] =
  [5] 10
  [6] ;
```

### 5.2 鍥涘厓寮忕ず渚?

```
IDX   OP          ARG1   ARG2   RESULT
0:    ASSIGN      C0              x
1:    ASSIGN      C1              y
2:    ADD         x      y        T0
3:    ASSIGN      T0              z
```

### 5.3 鐩爣浠ｇ爜绀轰緥

```
ADDR  OP    OP1   OP2   RESULT
0:    MOV   10    -     R0
1:    MOV   R0    -     x
2:    MOV   20    -     R1
3:    ADD   x     R1    R0
4:    MOV   R0    -     z
```

## 鍏€佽皟璇曟妧宸?

### 6.1 鏌ョ湅缂栬瘧鍚勯樁娈电殑杈撳嚭

```bash
# 鏌ョ湅璇嶆硶鍒嗘瀽缁撴灉
.\compiler.exe --tokens test.txt

# 鏌ョ湅璇硶鍒嗘瀽鍚庣殑鍥涘厓寮?
.\compiler.exe --quads test.txt

# 鏌ョ湅浼樺寲鍓嶅悗鐨勫尯鍒?
.\compiler.exe --quads --optimized test.txt
```

### 6.2 缂栬瘧澶嶆潅绋嬪簭鏃剁殑璋冭瘯

1. 鍏堢敤绠€鍗曠殑琛ㄨ揪寮忔祴璇?
2. 閫愭澧炲姞澶嶆潅鎬?
3. 浣跨敤 `--tokens` 妫€鏌ヨ瘝娉曞垎鏋?
4. 浣跨敤 `--quads` 妫€鏌ヨ涔夊垎鏋?
5. 浣跨敤 `--code` 妫€鏌ヤ唬鐮佺敓鎴?

### 6.3 甯歌閿欒

| 閿欒 | 鍘熷洜 | 瑙ｅ喅鏂规 |
|------|------|--------|
| 鏈瘑鍒殑瀛楃 | 瀛楃涓嶅湪鏀寔闆嗗悎涓?| 浣跨敤鏀寔鐨勫瓧绗﹂泦 |
| 璇硶閿欒 | 涓嶇鍚堟枃娉曡鍒?| 妫€鏌ヨ娉?|
| 绫诲瀷涓嶅尮閰?| 鎿嶄綔鏁扮被鍨嬩笉鍏煎 | 纭繚绫诲瀷涓€鑷?|
| 閲嶅澹版槑 | 閲嶅澹版槑鍚屼竴鏍囪瘑绗?| 浣跨敤涓嶅悓鐨勬爣璇嗙 |
| 鏈畾涔夌殑鏍囪瘑绗?| 浣跨敤鏈０鏄庣殑鍙橀噺 | 鍏堝０鏄庡悗浣跨敤 |

## 涓冦€佽繍琛屾祴璇?

### 7.1 杩愯鎵€鏈夊崟鍏冩祴璇?

```bash
.\compiler.exe --test
```

### 7.2 娴嬭瘯鍗曚釜鍔熻兘

鍦?`Test.cpp` 涓湁鐙珛鐨勬祴璇曞嚱鏁帮紝鍙互鍒嗗埆杩愯锛?
- `testLexicalAnalysis()` - 璇嶆硶鍒嗘瀽娴嬭瘯
- `testSymbolTable()` - 绗﹀彿琛ㄦ祴璇?
- `testGrammar()` - 鏂囨硶娴嬭瘯
- `testSemanticAnalysis()` - 璇箟鍒嗘瀽娴嬭瘯
- `testOptimizer()` - 浼樺寲鍣ㄦ祴璇?
- `testCodeGeneration()` - 浠ｇ爜鐢熸垚娴嬭瘯

## 鍏€佹€ц兘浼樺寲寤鸿

### 8.1 缂栬瘧鍣ㄤ紭鍖栭€夐」

```bash
# 鏈€灏忎唬鐮?
.\compiler.exe -O0 huge_program.txt

# 骞宠　锛堥粯璁わ級
.\compiler.exe -O1 program.txt

# 鏈€澶т紭鍖?
.\compiler.exe -O2 program.txt
```

### 8.2 绋嬪簭浼樺寲寤鸿

1. **閬垮厤閲嶅璁＄畻**
   ```c
   // 涓嶆帹鑽?
   z = (x + y) * (x + y);
   
   // 鎺ㄨ崘
   temp = x + y;
   z = temp * temp;
   ```

2. **寰幆浼樺寲**
   ```c
   // 涓嶆帹鑽?
   i = 0;
   while (i < 10) {
       arr[i] = i * i;  // 閲嶅璁＄畻
       i = i + 1;
   }
   
   // 鎺ㄨ崘
   i = 0;
   while (i < 10) {
       arr[i] = i * i;
       i = i + 1;
   }
   ```

## 涔濄€佸父瑙侀棶棰?

### Q1锛氬浣曡皟璇曡繍琛屾椂閿欒锛?

A锛氫娇鐢?`--code` 閫夐」鏌ョ湅鐢熸垚鐨勭洰鏍囦唬鐮侊紝妫€鏌ユ槸鍚︽纭浆鎹€?

### Q2锛氬浣曞鐞嗗ぇ鍨嬬▼搴忥紵

A锛氫娇鐢?`-O2` 浼樺寲閫夐」锛屽苟鑰冭檻鍒嗘ā鍧楃紪璇戙€?

### Q3锛氭槸鍚︽敮鎸侀€掑綊鍑芥暟锛?

A锛氭槸鐨勶紝鏀寔閫掑綊鍑芥暟璋冪敤銆?

### Q4锛氭暟缁勫ぇ灏忔湁闄愬埗鍚楋紵

A锛氬彈铏氭嫙鏈哄唴瀛樺ぇ灏忛檺鍒讹紙榛樿64KB锛夈€?

### Q5锛氭槸鍚﹀彲浠ユ墿灞曡瑷€鐗规€э紵

A锛氬彲浠ワ紝閫氳繃淇敼鏂囨硶銆佽瘝娉曞垎鏋愬櫒鍜岃涔夊垎鏋愬櫒鏉ユ墿灞曘€?

## 鍗併€侀珮绾х敤娉?

### 10.1 缂栬瘧涓轰笉鍚屾牸寮?

```bash
# 鐢熸垚姹囩紪
.\compiler.exe -S program.txt > program.asm

# 鐢熸垚浜岃繘鍒?
.\compiler.exe -o program.bin program.txt
```

### 10.2 閾炬帴澶氫釜鏂囦欢

褰撳墠鐗堟湰鏀寔鍗曟枃浠剁紪璇戙€傚鏂囦欢缂栬瘧闇€瑕佹墜鍔ㄩ摼鎺ャ€?

### 10.3 鑷畾涔夌紪璇戦€夐」

鍙互淇敼 `CompilerOptions` 缁撴瀯浣撴潵娣诲姞鏂伴€夐」銆?

---

**鏈€鍚庢洿鏂帮細** 2024骞?
**鐗堟湰锛?* 1.0

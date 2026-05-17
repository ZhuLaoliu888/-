import sys
from pathlib import Path

targets = [r"E:\Compiler\desktop_ui\build\Release\compiler_ui.exe",
           r"E:\Compiler\compiler.exe"]
needle = b"core/weight/gui"

def printable(bts):
    return ''.join(chr(b) if 32 <= b <= 126 else '.' for b in bts)

for t in targets:
    p = Path(t)
    if not p.exists():
        print(f"{t}: MISSING")
        continue
    try:
        data = p.read_bytes()
    except Exception as e:
        print(f"{t}: ERROR {e}")
        continue
    idx = data.find(needle)
    if idx == -1:
        print(f"{t}: NO_MATCH")
    else:
        print(f"{t}: FOUND at offset {idx}")
        start = max(0, idx - 64)
        end = min(len(data), idx + len(needle) + 64)
        ctx = data[start:end]
        print(f"  context: {printable(ctx)}")

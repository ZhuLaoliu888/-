import sys
from pathlib import Path

needle = b"core/weight/gui"
root = Path(r"E:\Compiler")

def printable(bts):
    return ''.join(chr(b) if 32 <= b <= 126 else '.' for b in bts)

for p in root.rglob('*'):
    try:
        if not p.is_file():
            continue
        # limit to reasonably sized files to avoid huge reads
        if p.stat().st_size > 50_000_000:
            continue
        data = p.read_bytes()
    except Exception:
        continue
    idx = data.find(needle)
    if idx != -1:
        start = max(0, idx-64)
        end = min(len(data), idx+len(needle)+64)
        ctx = data[start:end]
        print(f"FOUND: {p} at {idx}")
        print(f"  context: {printable(ctx)}")

print('DONE')

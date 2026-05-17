# Compiler UI (Qt Widgets)

This is a simple Qt Widgets desktop front-end to run the existing `compiler.exe` and display its output.

Features
- Choose a source file or paste source into the input box (will be saved to a temporary file).
- Options to request `--tokens`, `--quads`, `--code`.
- Runs `compiler.exe` via `QProcess` and captures stdout/stderr.

Build (MSVC + Qt):

1. Install Qt (Qt 6 or Qt 5) for MSVC and ensure qmake/cmake tools are available.
2. From repo root run (example):
```powershell
cmake -S desktop_ui -B desktop_ui/build -A x64 -DCMAKE_BUILD_TYPE=Release
cmake --build desktop_ui/build --config Release
```

3. Run the app (from the build output folder) and ensure `compiler.exe` is accessible; by default the UI looks for `../build/bin/Release/compiler.exe` relative to the app binary.

Notes
- If `compiler.exe` is placed elsewhere, set the source path field to point to your file and the app will use that path.
- This prototype is minimal; we can extend with syntax highlighting and richer result tabs.

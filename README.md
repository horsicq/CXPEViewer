# CXPEViewer

Viewer for Windows PE files: EXE, DLL, SYS and .NET assemblies. Read-only; the file is never changed.

| Program | Use |
|---|---|
| `cxpeviewer` | console |
| `cxpeviewer-tui` | terminal window |
| `cxpeviewer-gui` | desktop window |

## What it shows

- DOS header, DOS stub, Rich header, NT headers, data directories.
- Sections, with hex and disassembly for code.
- Exports, imports, relocations, exceptions, TLS, load config.
- Debug directory (PDB path), certificates, .NET metadata, manifest, version info, overlay.

Every file also gets the common pages: memory map, imports, exports, resources,
symbols, strings, entropy, hashes, hex, disassembly and structures.
A file of another format opens with the common pages only.

## Console

```
cxpeviewer --info C:\Windows\System32\notepad.exe
cxpeviewer --list C:\Windows\System32\notepad.exe
cxpeviewer --show "NT headers/Optional header" C:\Windows\System32\notepad.exe
cxpeviewer --disasm entry C:\Windows\System32\notepad.exe
cxpeviewer --extract "NT headers/Optional header" -o out.bin C:\Windows\System32\notepad.exe
```

Pages print as Markdown tables: a `### PATH (view; offset; size)` heading, a
header row, a `|---|---:|` row (numbers right-aligned), one row per item
(`|` in a cell is `\|`) and a `Rows: N` line. Structure pages have the
DataStructs Comment column (flags, enum names, sizes, timestamps); text pages
print in a fenced block, hex pages as an Offset/Hex/Text table (first 4 KiB;
the rest with `--hex`), disassembly as an Address/Offset/Bytes/Instruction
table. `--all` prints every page in `--list` order. Tables longer than 2000
rows end with `... N more rows (use --show PATH --all-rows)`; `--all-rows`
prints them in full. `--plain` gives the older space-aligned columns.

Add `--json` for JSON output (unchanged; `--all --json` prints one `--show`
JSON object per line). `--help` lists all options.

Exit codes: 0 ok, 1 not a PE file, 2 wrong options, 3 read or page error.

## Windows

Page tree on the left, selected page on the right. Open a file with Ctrl+O,
by drag and drop, or on the command line.

| Key | Action |
|---|---|
| Ctrl+O / Ctrl+R | open / recent files |
| F5 | reload |
| Ctrl+F, F3 | find |
| Ctrl+H / Ctrl+D | hex / disassembly of the selected row |
| Ctrl+S | save the selected bytes |
| Ctrl+Q | quit |

## Build

For a Git checkout, run `git submodule update --init` before configuring.

Needs CMake 3.21+ and the sibling `_mylibs` folders.

```
cmake --preset windows-msvc-x64
cmake --build --preset windows-msvc-x64
ctest --preset windows-msvc-x64
```

Or use `build.bat test` (MSVC) or `build_mingw.bat test` (MinGW) in
`F:\ownCloud_build\CXPEViewer`.

## Tests

The tests in `private_tests` use real Windows files (`notepad.exe`, both `kernel32.dll` builds, a .NET program). They check the pages against an
independent reader, run every console option, open damaged copies, and walk
every page in the GUI and TUI. `private_tests/tables.py` checks every page of `--all` (table
shape, `Rows: N`, cells) against `--all --json` and `--list --json`.


See [MIT License](LICENSE).

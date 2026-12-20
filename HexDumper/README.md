# HexDump

A small Windows command-line tool written in C that reads a file into memory
and prints a classic hex dump — offset, hex bytes, and ASCII — the same view
you'd see in a hex editor or debugger.

Built as a learning project for pointers, manual memory management, pointer
arithmetic, and the Win32 API.

## Usage

HexDump.exe <File-Path>

## Example output

Initial Size: 39
Padded Size:  48

Address:           Hex:                                         Ascii:
000001C53FE051F0  4D 5A 90 00 03 00 00 00 04 00 00 00 FF FF 00 00  MZ..............
000001C53FE05200  48 65 6C 6C 6F 2C 20 43 21 00 80 81 FE 7F 7E 20  Hello, C!.....~
000001C53FE05210  DE AD BE EF 41 42 43 00 00 00 00 00 00 00 00 00  ....ABC.........

## Overview

The program runs as a simple three-stage pipeline. Each stage is its own
function, and the data flows from one to the next:

file on disk  ──ParseFile──▶  raw bytes  ──PadData──▶  padded buffer  ──PrintHex──▶  output

`main` owns both heap buffers and is responsible for freeing them at the end.
The two functions that allocate memory return it to the caller through a
`PBYTE*` out-parameter.

## Functions

### `ParseFile`
```c
BOOL ParseFile(IN PCHAR pFilePath, OUT PBYTE* pFileBuffer, OUT PSIZE_T szFileSize);
Opens the file with CreateFileA, allocates a heap buffer, and reads the file
into it with ReadFile. Because the exact file size isn't known up front, it
allocates a generous buffer (100 KB), reads into it, then shrinks it to the
real size with HeapReAlloc. The allocated buffer and its size are handed back
to the caller via the out-parameters. The caller owns and must free this
buffer.

PadData

BOOL PadData(IN PBYTE data, IN SIZE_T szData, OUT PBYTE* pPaddedBuf, OUT SIZE_T* szPadded);
Rounds the data up to a whole number of 16-byte rows. It works out how many
padding bytes are needed, allocates a new zeroed buffer of the padded size, and
copies the original data into it. This guarantees the buffer handed to
PrintHex is always an exact multiple of 16, so the printing loop never has to
handle a short final row. The caller owns and must free this buffer.

PrintHex

BOOL PrintHex(IN PBYTE data, IN SIZE_T szData);
Prints the dump, 16 bytes per line. For each line it prints:
- the address of the first byte on that line (data + i * 16),
- the 16 bytes in hex (%02X),
- the same 16 bytes as ASCII, where printable characters (0x20–0x7E)
  print as themselves and everything else prints as ..

This function only reads the buffer it's given — it allocates and frees
nothing.

main

Checks for a file-path argument (argv[1]), then drives the pipeline:
ParseFile → PadData → PrintHex, and frees both heap buffers before exit.

Build

Windows, with either MSVC or MinGW:

cl HexDump.c                   # MSVC (Developer Command Prompt)
gcc HexDump.c -o HexDump.exe   # MinGW

What I learned

- Pointers as addresses, and pointer arithmetic (data[i] vs *(data + i))
- The OUT PBYTE* pattern — how a function allocates memory and returns it via
  a pointer-to-a-pointer, and why the caller passes &ptr
- Manual heap management with HeapAlloc / HeapReAlloc / HeapFree, and
  tracking who owns and frees each buffer
- Win32 file I/O: CreateFileA, ReadFile, INVALID_HANDLE_VALUE
- Reading command-line arguments via argc / argv
- Debugging real crashes: access violations (0xC0000005), the signed-char
  trap in the ASCII column, and ERROR_FILE_NOT_FOUND from relative paths

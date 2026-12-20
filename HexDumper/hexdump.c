#include <windows.h>
#include <stdio.h>

#define OFFSET 16

BOOL PadData(IN PBYTE data, IN SIZE_T szData, OUT PBYTE* pPaddedBuf, OUT SIZE_T* szPadded) {
    
    SIZE_T pad = 0;           // Pad size variable
    SIZE_T newSize = 0;       // size after padding
    PBYTE PaddedBuf = NULL;   // Heap allocation

    // Param check
    if (!data || !szData || !pPaddedBuf || !szPadded) {
        goto _END_OF_FUNC;
    }

    // Determine pad size
    pad = OFFSET - (szData % OFFSET);
    newSize = szData + pad;

    // Allocate enough memory for buffer with padding
    PaddedBuf = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, newSize);
    if (PaddedBuf == NULL){
        printf("[!] Failed allocating memory\n");
        goto _END_OF_FUNC;
    }
    // Copy the data into the buffer
    memcpy(PaddedBuf, data, szData);

    // return the necessary values
    *pPaddedBuf = PaddedBuf;
    *szPadded = newSize;

    return TRUE;
    
    // Function faliure condition
_END_OF_FUNC:
    if (PaddedBuf != NULL) {
        HeapFree(GetProcessHeap(), 0, PaddedBuf);
    }
    return FALSE;
}

BOOL PrintHex(IN PBYTE data, IN SIZE_T szData) {

    SIZE_T chunks = szData / OFFSET;               // Create chunk iterator
    
    // Multiple loops to print the Addr, Hex and Ascii
    printf("Address: \t   Hex: \t\t\t\t\tAscii:\n");
    for (size_t i = 0; i < chunks; i++) {
        printf("%p", (data + (i * OFFSET)));
        for (size_t j = i * OFFSET; j < (i + 1) * OFFSET; j++) {
            printf("%02X ", data[j]);
        }
        for (size_t j = i * OFFSET; j < (i + 1) * OFFSET; j++) {
            if (data[j] < 0x20 || data[j] > 0x7E) {
                printf(".");
            }
            else {
                printf("%c", data[j]);
            }
        }
        printf("\n");
    }
    return TRUE;
}

BOOL ParseFile(IN PCHAR pFilePath, OUT PBYTE* pFileBuffer, OUT PSIZE_T szFileSize) {
    
    BOOL bResult = FALSE;               // Return var
    HANDLE hFile = NULL;                // file handle
    PBYTE pFileBuf = NULL;              // Heap buffer
    SIZE_T szMaxSize = 1024 * 100;      // Max file size 100KB
    DWORD szBytesRead = 0;              // Actual file size

    // Open file handle with GENERIC_READ
    hFile = CreateFileA(pFilePath, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE) {
        printf("[!] Error opening file: %lu\n", GetLastError());
        return bResult;
    }

    // Allocate large Heap space
    pFileBuf = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, szMaxSize);
    if (pFileBuf == NULL) {
        printf("[!] Failed to allocate memory: %lu\n", GetLastError());
        CloseHandle(hFile);
        return bResult;
    }

    // Parse file into allocated heap
    bResult = ReadFile(hFile, pFileBuf, (DWORD)szMaxSize, &szBytesRead, NULL);
    if (bResult == FALSE) {
        printf("[!] Failed reading file: %lu\n", GetLastError());
        HeapFree(GetProcessHeap(), 0, pFileBuf);
        CloseHandle(hFile);
        return bResult;
    }

    // Reallocate Heap to change size 
    PBYTE tmp = HeapReAlloc(GetProcessHeap(), 0, pFileBuf, szBytesRead);
    if (tmp) pFileBuf = tmp;

    // Store heap address in parameters given and close handle
    *pFileBuffer = pFileBuf;
    *szFileSize = szBytesRead;
    CloseHandle(hFile);
    return bResult;
}

int main(int argc, char* argv[]) {
    
    // Param check
    if (argc < 2) {
        printf("[!] Usage: %s <File-Path>", argv[0]);
        return -1;
    }
    
    // Vars for parsed file
    PBYTE fileBuf = NULL;
    SIZE_T fileSize = 0;

    // Vars for padded data
    PBYTE newBuf = NULL;
    SIZE_T newSize = 0;
    
    // Parse file into vars
    if (!ParseFile(argv[1], &fileBuf, &fileSize)) {
        return 0;
    }

    // Padd data to math 16 byte width
    if (!PadData(fileBuf, fileSize, &newBuf, &newSize)) {
        printf("[!] Failed to pad data\n");
        return -1;
    }

    // Print inital size and padded size
    printf("[+] Initial Size: %d\n", (int)fileSize);
    printf("[+] Padded Size:  %d\n", (int)newSize);

    // Print Address, Hex and Ascii
    printf("\n");
    PrintHex(newBuf, newSize);

    // Free the allocated Heaps
    HeapFree(GetProcessHeap(), 0, fileBuf);
    HeapFree(GetProcessHeap(), 0, newBuf);
    return 0;
}

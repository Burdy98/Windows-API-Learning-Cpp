#include <windows.h>
#include <stdio.h>

BYTE data[] = {
0x4D, 0x5A, 0x90, 0x00, 0x03, 0x00, 0x00, 0x00,   
0x04, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00,   
0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20,   
0x61, 0x20, 0x6C, 0x6F, 0x6E, 0x67, 0x65, 0x72, 
0x20, 0x74, 0x65, 0x73, 0x74, 0x20, 0x62, 0x75,  
0x66, 0x66, 0x65, 0x72, 0x2E, 0x0A, 0x00, 0x00,  
0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,   
0x38, 0x39, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 
0x1F, 0x20, 0x7E, 0x7F, 0x80, 0x81, 0xFD, 0xFE, 
0xDE, 0xAD, 0xBE, 0xEF, 0xCA, 0xFE, 0xBA, 0xBE,   
0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,  
0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF,  
0x48, 0x65, 0x78, 0x44, 0x75, 0x6D, 0x70, 0x20,   
0x62, 0x79, 0x20, 0x4D, 0x41, 0x4C, 0x44, 0x45,   
0x56, 0x30, 0x31, 0x21, 0x00, 0x7B, 0x7C, 0x7D,   
0x5B, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x3C, 0x3E,   
0x90, 0x90, 0xCC, 0xC3                            
};

char* IPv4[34] = {
"77.90.144.0","3.0.0.0","4.0.0.0","255.255.0.0","84.104.105.115","32.105.115.32","97.32.108.111","110.103.101.114",
"32.116.101.115","116.32.98.117","102.102.101.114","46.10.0.0","48.49.50.51","52.53.54.55","56.57.65.66","67.68.69.70",
"31.32.126.127","128.129.253.254","222.173.190.239","202.254.186.190","0.17.34.51","68.85.102.119","136.153.170.187",
"204.221.238.255","72.101.120.68","117.109.112.32","98.121.32.77","65.76.68.69","86.48.49.33","0.123.124.125","91.92.93.94",
"95.96.60.62","144.144.204.195","4.4.4.4" };

#define PAD_SIZE 4
#define OFFSET 16

BOOL PadData(IN PBYTE pData, IN SIZE_T szDataSize, OUT PBYTE* pPaddedData, OUT SIZE_T* szPaddedSize)
{
	BOOL bResult = FALSE;
	SIZE_T PaddedLen = 0;
	SIZE_T PaddedSize = 0;
	PBYTE PaddedBuf = NULL;

	PaddedLen = PAD_SIZE - (szDataSize % PAD_SIZE);
	PaddedSize = szDataSize + PaddedLen;

	PaddedBuf = HeapAlloc(GetProcessHeap(), 0, PaddedSize);
	if (PaddedBuf == NULL) {
		printf("[!] Error allocating memory\n");
		return bResult;
	}

	memcpy(PaddedBuf, pData, szDataSize);
	memset(PaddedBuf + szDataSize, (BYTE)PaddedLen, PaddedLen);

	*pPaddedData = PaddedBuf;
	*szPaddedSize = PaddedSize;
	return TRUE;
}

VOID GenerateIPv4(IN PBYTE pBuffer, SIZE_T szBuffer) {
	SIZE_T chunk = 0;

	chunk = szBuffer / PAD_SIZE;
	printf("char* IPv4[%d] = {\n", (int)chunk);
	for (size_t i = 0; i < chunk; i++) {
		SIZE_T base = i * PAD_SIZE;
		printf("\"%d.%d.%d.%d\"%s", pBuffer[base + 0], pBuffer[base + 1], pBuffer[base + 2], pBuffer[base + 3], ((i == chunk - 1) ? "" : ","));
	}
	printf("};\n");
}

BOOL DeobfuscateIPv4(IN CHAR* ipStrings[], IN int count, OUT PBYTE* pByteBuf, OUT SIZE_T* szpByteBuf) {
	SIZE_T size = (count * 4);                 // each IP = 4 bytes (strip the padded extra)
	PBYTE buf = HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, size);
	if (!buf) return FALSE;

	for (SIZE_T i = 0; i < count; i++) {
		int a, b, c, d;
		if (sscanf_s(ipStrings[i], "%d.%d.%d.%d", &a, &b, &c, &d) != 4) {
			HeapFree(GetProcessHeap(), 0, buf);
			return FALSE;                    // malformed string
		}
		buf[i * 4 + 0] = (BYTE)a;
		buf[i * 4 + 1] = (BYTE)b;
		buf[i * 4 + 2] = (BYTE)c;
		buf[i * 4 + 3] = (BYTE)d;
	}

	*pByteBuf = buf;
	*szpByteBuf = size;
	return TRUE;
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

int main()
{
	// Buffer and Size for Obfuscated
	PBYTE pObfuscated = NULL;
	SIZE_T szObfuscated = 0;

	// Buffer and Size for Deobfuscated
	PBYTE pDeobfuscated = NULL;
	SIZE_T szDeobfuscated = 0;

	int count = sizeof(IPv4) / sizeof(IPv4[0]);
	
	// Pad the byte data to muliple of 4
	if (!PadData(data, sizeof(data), &pObfuscated, &szObfuscated)) {
		printf("[!] Failed padding data\n");
		return -1;
	}

	// Generate the IPv4 array
	GenerateIPv4(pObfuscated, szObfuscated);
	HeapFree(GetProcessHeap(), 0, pObfuscated);

	printf("[+] Press Enter to Deobfcuscate...\n");
	getchar();

	// Deobfuscate the IPv4 array and print with Hex printer function.
	DeobfuscateIPv4(IPv4, count, &pDeobfuscated, &szDeobfuscated);
	PrintHex(pDeobfuscated, szDeobfuscated);

	HeapFree(GetProcessHeap(), 0, pDeobfuscated);
}

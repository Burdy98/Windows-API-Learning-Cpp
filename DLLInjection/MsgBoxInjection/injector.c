#include <windows.h>
#include <stdio.h>
#include <TlHelp32.h>

BOOL GetPidByName(IN WCHAR* procName, OUT DWORD* pid) {
	
	HANDLE hSnap = NULL;
	BOOL bResult = FALSE;
	PROCESSENTRY32W pe32;
	pe32.dwSize = sizeof(PROCESSENTRY32W);

	// Create Snapshot of Processes
	hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);
	if (hSnap == INVALID_HANDLE_VALUE) {
		printf("[!] Snapshot Failed with Error: %lu\n", GetLastError());
		goto _END_OF_FUNC;
	}

	// Loop Through Comparing szExeFile to Provided procName
	if (!Process32FirstW(hSnap, &pe32)) {
		printf("[!] Failed Enumerating Processes With Error: %lu\n", GetLastError());
		goto _END_OF_FUNC;
	}

	// If Matches Return PID and TRUE
	do {
		if (wcscmp(procName, pe32.szExeFile) == 0) {
			printf("[+] Process %ls Found with PID: %lu\n", pe32.szExeFile, pe32.th32ProcessID);
			*pid = pe32.th32ProcessID;
			bResult = TRUE;
			goto _END_OF_FUNC;
		}
	} while (Process32NextW(hSnap, &pe32));

_END_OF_FUNC:
	if (hSnap) {
		CloseHandle(hSnap);
	}
	return bResult;
}

BOOL InjectDll(IN DWORD Pid, IN LPWSTR pDllName) {
	
	HANDLE hProc = NULL;
	HANDLE hThread = NULL;
	BOOL bResult = FALSE;
	LPVOID pDllPathBuf = NULL;
	DWORD szDllPath = lstrlenW(pDllName) * sizeof(WCHAR); // * Len of Path by Size Of WCHAR (2)
	SIZE_T bytesWritten = 0;

	// Open Process To PID Fetched Earlier
	hProc = OpenProcess(PROCESS_VM_OPERATION | PROCESS_VM_WRITE, NULL, Pid);
	if (hProc == NULL) {
		printf("[!] Error Opening Process With PID: %lu, Error Code: %lu\n", Pid, GetLastError());
		goto _END_OF_FUNC;
	}

	printf("[+] Obtained Handle To Process PID: %lu\n", Pid);
	printf("[#] Press Enter To Continue...\n");
	getchar();

	// Allocate Memeory the Size of the DLL Path * 2 (Only Needs Page ReadWrite)
	pDllPathBuf = VirtualAllocEx(hProc, 0, szDllPath, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (pDllPathBuf == NULL) {
		printf("[!] VirtualAllocEx Failed With Error: %lu", GetLastError());
		goto _END_OF_FUNC;
	}

	printf("[+] Memory Allocated At 0x%p\n", pDllPathBuf);
	printf("[#] Press Enter To Continue...\n");
	getchar();

	// Copy the DLL Path to the into the memory of the Process
	if (!WriteProcessMemory(hProc, pDllPathBuf, pDllName, szDllPath, &bytesWritten) || bytesWritten != szDllPath) {
		printf("[!] WriteProcessMemory Failed With Error: %lu\n", GetLastError());
		printf("[#] Wrote %lu Bytes Out Of %lu\n", bytesWritten, szDllPath);
		goto _END_OF_FUNC;
	}

	printf("[+] Successfully Wrote %d Bytes\n", (INT)bytesWritten);
	printf("[#] Press Enter To Continue...\n");
	getchar();

	// Execute new thread with LoadLibraryW passing the address of the path as an argument.
	hThread = CreateRemoteThread(hProc, NULL, NULL, LoadLibraryW, pDllPathBuf, NULL, NULL);
	if (hThread == NULL)
	{
		printf("[!] CreateRemoteThread Failed With Error: %ld \n", GetLastError());
		goto _END_OF_FUNC;
	}

	printf("[+] DLL Loaded Into Process: %lu\n", Pid);

	bResult = TRUE;
_END_OF_FUNC:
	if (hProc) {
		CloseHandle(hProc);
	}
	if (hThread) {
		CloseHandle(hThread);
	}
	return bResult;
}

int wmain(int argc, WCHAR* argv[]) {

	DWORD Pid = 0;

	if (argc < 3) {
		printf("[!] Usage %ls <PROCESS> <DLL_PATH>\n", argv[0]);
		return -1;
	};

	if (!GetPidByName(argv[1], &Pid)) {
		printf("[!] Failed To Get Pid\n");
		return -1;
	}

	if (!InjectDll(Pid, argv[2])) {
		printf("[!] DLL Inject Failed\n");
		return -1;
	}
	
	return 0;
}

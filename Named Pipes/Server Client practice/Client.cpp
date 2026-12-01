#include <iostream>
#include <windows.h>

int main() {
	HANDLE hFile = CreateFileW(L"\\\\.\\pipe\\MyPipe", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);

	if (hFile == L"\\\\.\\pipe\\MyPipe") {
		std::cerr << "Unable to obtain Handle to pipe: " << GetLastError();
		return 1;
	}
	char message[] = "Hello From Client";
	DWORD bytesSent;
	BOOL sent = WriteFile(hFile, message, (DWORD)sizeof(message), &bytesSent, NULL);

	if (sent) {
		std::cout << "Message: " << message << " Sent." << "\n";

		char buf[256];
		DWORD bytesRead;
		BOOL rf = ReadFile(hFile, &buf, (DWORD)sizeof(buf), &bytesRead, NULL);
		if (rf) {
			std::cout << "Message from Server " << buf << "\n";
		}
	}
	CloseHandle(hFile);
	return 0;
}

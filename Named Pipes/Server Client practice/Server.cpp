#include <windows.h>
#include <iostream>

int main()
{
	DWORD buf[256];

	HANDLE hPipe = CreateNamedPipe(L"\\\\.\\pipe\\MyPipe",
		PIPE_ACCESS_DUPLEX, PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
		1, 1024, 1024, 0, NULL);

	if (hPipe == INVALID_HANDLE_VALUE) {
		std::cerr << "Error Creating Pipe: " << GetLastError();
		return 1;
	}

	std::cout << "Awaiting Connection... " << std::endl;

	BOOL connected = ConnectNamedPipe(hPipe, NULL);
	if (connected) {
		std::cout << "Client Connected:)" << std::endl;

		char buf[256];
		DWORD bytesRead;
		if (ReadFile(hPipe, &buf, sizeof(buf), &bytesRead, NULL)) {
			std::cout << "Message: " << buf << std::endl;

			DWORD bytesWritten;
			std::string resp = "Hello From Server!";
			WriteFile(hPipe, resp.c_str(), (DWORD)sizeof(resp), &bytesWritten, NULL);
		}

	}
	CloseHandle(hPipe);
	return 0;
}

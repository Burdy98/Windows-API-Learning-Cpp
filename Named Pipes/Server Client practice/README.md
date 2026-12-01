# C++ Windows Named Pipes

A simple demonstration of Windows Named Pipes using C++ and the Win32 API.

This project demonstrates bidirectional inter-process communication (IPC) between a client and server using a named pipe.

## Project Structure

    Named-Pipes/
    ├── Client.cpp
    ├── Server.cpp
    └── README.md

## How It Works

The server creates a named pipe and waits for a client connection.

The client connects to the pipe, sends a message, and waits for a response.

Communication flow:

    Client                  Server
      |                        |
      |---- Connect ---------->|
      |                        |
      |---- Hello From Client ->|
      |                        |
      |<--- Hello From Server --|
      |                        |

## Windows API Functions

| Function | Purpose |
|---|---|
| `CreateNamedPipe()` | Creates the pipe |
| `ConnectNamedPipe()` | Waits for a client |
| `CreateFileW()` | Connects the client |
| `ReadFile()` | Reads pipe data |
| `WriteFile()` | Sends pipe data |
| `CloseHandle()` | Closes the handle |

## Compilation

Compile using the MSVC Developer Command Prompt.

**Server:**

    cl /EHsc Server.cpp /Fe:Server.exe

**Client:**

    cl /EHsc Client.cpp /Fe:Client.exe

## Execution

1. Start `Server.exe`.
2. Start `Client.exe` in another terminal.

## Expected Output

**Server:**

    Awaiting Connection...
    Client Connected:)
    Message: Hello From Client

**Client:**

    Message: Hello From Client Sent.
    Message from Server Hello From Server!

## Key Concepts

- Windows Inter-Process Communication (IPC).
- Bidirectional communication using `PIPE_ACCESS_DUPLEX`.
- Message-based communication using `PIPE_TYPE_MESSAGE`.
- Windows handles and pipe management.

## References

- Microsoft – Named Pipes: https://learn.microsoft.com/en-us/windows/win32/ipc/named-pipes
- Microsoft – CreateNamedPipe: https://learn.microsoft.com/en-us/windows/win32/api/winbase/nf-winbase-createnamedpipea

**Purpose:** Educational project exploring Windows IPC and Named Pipes using C++.

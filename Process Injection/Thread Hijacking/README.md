# Windows Process Injection – Thread Hijacking

## Overview

This project explores Windows process and thread enumeration, handle acquisition, memory allocation, and thread context manipulation using the Windows API.

The program demonstrates a thread hijacking workflow, using an existing process (`firefox.exe`) as the target.

## VirusTotal Scan

<img width="2463" height="846" alt="image" src="https://github.com/user-attachments/assets/470ba482-6cdd-46cc-985b-5ad5e3faacde" />


## 1. Get PID By Name

The `getPIDbyProcName` function retrieves the Process ID (PID) of a process specified by its executable name.

It uses `CreateToolhelp32Snapshot` to take a snapshot of running processes, then iterates through the entries using `Process32FirstW` and `Process32NextW`.

Once a matching process name is found, its PID is returned.

## 2. Find Thread

The `findThread` function takes a PID as a `DWORD` and attempts to obtain a handle to one of the threads belonging to that process.

It takes a snapshot of all system threads using `CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0)`.

Using `Thread32First` and `Thread32Next`, it iterates through the thread entries, checking the `th32OwnerProcessID` member against the supplied PID.

When a matching thread is found, `OpenThread` is used to obtain a thread handle with `THREAD_ALL_ACCESS`.

The function returns the first successfully opened thread handle.

## 3. GetHandleProcessByPID

The `getHandleProcessByPID` function obtains a handle to a process using its PID.

It takes a snapshot of running processes and iterates through the entries using `Process32First` and `Process32Next`.

When a matching PID is found, `OpenProcess` is used to obtain a process handle with `PROCESS_ALL_ACCESS`.

The handle is returned for subsequent process operations.

## 4. GetThreadContext

The `threadContext` function retrieves the CPU register state of an existing thread.

It first sets `ContextFlags` to `CONTEXT_FULL`, specifying that the full thread context should be retrieved.

`SuspendThread` suspends the target thread, allowing its execution context to be inspected using `GetThreadContext`.

The resulting `CONTEXT` structure is returned to the caller.

## 5. Shellcode Decryption

* NOTE - The Shellcode was encrypted using a seperate program which can be found in the root of the repo

The program stores its payload as an encrypted byte array.

Before interacting with the target process, the program:

- Creates a cryptographic provider using `CryptAcquireContext`.
- Creates a SHA-256 hash using `CryptCreateHash`.
- Hashes the supplied key using `CryptHashData`.
- Derives an AES-128 key using `CryptDeriveKey`.
- Sets the initialization vector using `CryptSetKeyParam`.
- Decrypts the payload using `CryptDecrypt`.

The decrypted payload is stored in a `std::vector<BYTE>` buffer.

## 6. Main Execution

The main function coordinates the individual operations.

The general execution sequence is:

1. Decrypt the payload.
2. Retrieve the PID of `firefox.exe`.
3. Obtain a handle to one of the target process's threads.
4. Suspend the selected thread and retrieve its execution context.
5. Obtain a handle to the target process.
6. Allocate memory within the target process.
7. Write the decrypted payload into the allocated memory.
8. Update the thread's instruction pointer (`RIP`) to the allocated memory address.
9. Apply the modified thread context using `SetThreadContext`.
10. Resume the thread using `ResumeThread`.

## Windows API Functions Used

| Function | Purpose |
|---|---|
| `CreateToolhelp32Snapshot` | Enumerates processes and threads |
| `Process32First / Next` | Iterates through processes |
| `Thread32First / Next` | Iterates through threads |
| `OpenProcess` | Obtains a process handle |
| `OpenThread` | Obtains a thread handle |
| `SuspendThread` | Suspends thread execution |
| `GetThreadContext` | Retrieves thread register state |
| `SetThreadContext` | Applies modified thread context |
| `VirtualAllocEx` | Allocates memory in another process |
| `WriteProcessMemory` | Writes data into another process |
| `ResumeThread` | Resumes thread execution |

## Learning Objectives

- Understanding Windows process and thread enumeration.
- Understanding the relationship between PIDs, TIDs and handles.
- Working with the Windows `CONTEXT` structure.
- Understanding thread suspension and resumption.
- Exploring remote process memory management.
- Understanding CPU instruction pointers and thread execution context.
- Working with Windows Cryptography API (CryptoAPI).

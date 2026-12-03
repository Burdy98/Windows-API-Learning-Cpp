# Windows Process Injection – APC Injection

## Overview

This project explores Windows process creation, remote memory allocation, memory writing, and Asynchronous Procedure Calls (APCs) using the Windows API.

The program demonstrates an APC injection workflow by creating a suspended instance of `notepad.exe`, allocating memory within the process, writing a decrypted payload into that memory, and queuing an APC to execute it when the thread enters an alertable state.

## 1. Shellcode Decryption

The program stores its payload as an encrypted byte array.

Before creating the target process, the program:

- Creates a cryptographic provider using `CryptAcquireContext`.
- Creates a SHA-256 hash using `CryptCreateHash`.
- Hashes the supplied key using `CryptHashData`.
- Derives an AES-128 key using `CryptDeriveKey`.
- Sets the initialization vector using `CryptSetKeyParam`.
- Decrypts the payload using `CryptDecrypt`.

The decrypted payload is stored in a `std::vector<BYTE>` buffer.

## 2. Process Creation

The program uses `CreateProcess` to create a new instance of `notepad.exe`.

It uses two structures:

- `STARTUPINFO` – Contains startup configuration for the new process.
- `PROCESS_INFORMATION` – Receives information about the newly created process and its primary thread, including their handles and IDs.

The `CREATE_SUSPENDED` flag is supplied when creating the process. This means the primary thread is created in a suspended state and does not begin normal execution immediately.

This provides an opportunity to prepare the process before its primary thread resumes.

## 3. Memory Allocation

The `VirtualAllocEx` function allocates memory within the newly created process.

It takes the process handle (`pi.hProcess`), the requested allocation size (`dataLen`), and the memory protection settings.

The allocation uses:

- `MEM_COMMIT` – Commits memory pages.
- `PAGE_EXECUTE_READWRITE` – Allows the allocated memory to be read, written and executed.

The returned address points to the allocated memory region inside the target process.

## 4. Writing Process Memory

Once memory has been allocated, `WriteProcessMemory` is used to write the decrypted payload into the allocated region.

It takes the target process handle, the destination memory address, the source buffer and the size of the data being written.

## 5. QueueUserAPC

The `QueueUserAPC` function queues an Asynchronous Procedure Call (APC) to the target thread.

It takes three arguments:

- `PAPCFUNC` – A pointer to the function to be executed.
- `pi.hThread` – The handle to the target thread.
- `NULL` – An optional argument passed to the APC function.

In this implementation, the allocated memory address is cast to a `PAPCFUNC` and supplied as the APC routine.

The APC is queued rather than executed immediately.

## 6. Resume Thread

Finally, `ResumeThread` resumes the primary thread of the newly created process.

The program then closes the process and thread handles using `CloseHandle`.

## Windows API Functions Used

| Function | Purpose |
|---|---|
| `CryptAcquireContext` | Acquires a cryptographic provider |
| `CryptCreateHash` | Creates a cryptographic hash |
| `CryptHashData` | Hashes the supplied key |
| `CryptDeriveKey` | Derives an AES encryption key |
| `CryptSetKeyParam` | Sets the initialization vector |
| `CryptDecrypt` | Decrypts the payload |
| `CreateProcess` | Creates a new process |
| `VirtualAllocEx` | Allocates memory in another process |
| `WriteProcessMemory` | Writes data into another process |
| `QueueUserAPC` | Queues an APC to a thread |
| `ResumeThread` | Resumes suspended thread execution |
| `CloseHandle` | Closes process and thread handles |

## Learning Objectives

- Understanding Windows process creation.
- Working with `STARTUPINFO` and `PROCESS_INFORMATION`.
- Understanding suspended process creation.
- Learning how remote process memory allocation works.
- Understanding `WriteProcessMemory`.
- Understanding Asynchronous Procedure Calls (APCs).
- Working with thread handles and execution states.
- Exploring Windows Cryptography API (CryptoAPI).

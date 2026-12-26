# Remote Process Function Stomping

This page will cover a method of stomping a function called `SetupScanFileQueueA` which is part of the `SetupAPI.dll` library with jump instructions to an address containing a `calc.exe` payload.

# What is Function Stomping

Function stomping is a shellcode execution technique which involves overwriting legitimate APIs memory with arbitrary shellcode, allowing for some evasion by avoiding the need to create new RWX memory.

# Program Breakdown

This program can be broken down into 3 main function:

### GetProcessHandleByModule
This function obtains a handle to a process which currently has the `SetupAPI.dll` loaded into it. This is done with 2 `do-while`. The first loop creates a snapshot of processes with `CreateToolHelp32Snapshot`, then for each process it takes a snapshot of the modules within that process and then used `lstrcmpiW` to detmermine if that process has the target module loaded into it.
### RemoteInjection 
This function is a typical shellcode injector utilizing `VirtualAllocEx`, `WriteProcessMemory`, and `VirtualProtect` to store the shellcode in the remote processes memory but not execute it... Yet.
### WriteTrampoline 
This is the function that starts making things interesting. First it contains a 12 byte shellcode array, 2 bytes for `mov rax` 8 bytes for the address, then a further 2 bytes for the jump call. The address of the shellcode is then patched into the array. After this its back to typical function stomping, Modify the target functions memory protect, write the trampoline code into it, then revert it back to its original protect. The whole idea only writing 12 bytes to the target functions memory space is the fact that you cannot make the target functions address space any larger than it already is. If you over write, it spills into possible the next function within that library.

# Disclaimer

This is an educational program to learn about windows internals and C/C++ programming with windows API. It should not be used on any systems you don't own or have permission to use. I take no responsibility for misuse of this program.



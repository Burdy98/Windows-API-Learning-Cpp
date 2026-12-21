# DLL MsgBox Injection

A minimal, educational demonstration of **remote DLL injection** on Windows using the
classic `LoadLibrary` technique. The injected DLL runs a harmless `MessageBoxA` payload
on load, proving that our code is executing inside the target process.

> **Purpose:** Learning / authorized security research only. The payload does nothing but
> pop a message box. Only run this against processes you own on a machine you control.

---

## How it works

1. The **injector** (`injector.c`) opens a handle to a target process.
2. It allocates memory in the target and writes the **full path** to our DLL there.
3. It creates a remote thread in the target whose start routine is `LoadLibraryW`,
   with our DLL path as the argument.
4. The Windows loader maps the DLL and calls its `DllMain` with `DLL_PROCESS_ATTACH`.
5. `DllMain` spawns a thread running the `MsgBoxPayload` function (kept off the loader
   lock), which displays the message box.

```
injector.exe  ──OpenProcess──►  [ target.exe ]
      │  VirtualAllocEx + WriteProcessMemory (DLL path)
      │  CreateRemoteThread(LoadLibraryW, path)
      ▼
              loader maps payload.dll ──► DllMain(DLL_PROCESS_ATTACH)
                                              └─► CreateThread(MsgBoxPayload)
                                                        └─► MessageBoxA(...)
```

---

## Project structure

```
.
├── README.md
├── injector.c      # Loads/injects the DLL into a target process
└── payload.c       # The DLL: DllMain + MsgBoxPayload (built as payload.dll)
```

---

## Usage

```
injector.exe <Process_Name> <full-path-to-payload.dll>
```

Example:

```
injector.exe notepad.exe C:\path\to\payload.dll
```

A message box titled **MalDev** reading *"Executed MsgBoxPayload Function"*
should appear (owned by the target process).

---

## Notes & gotchas

- **Architecture must match** — you can't inject a 32-bit DLL into a 64-bit process or
  vice versa.
- **Use the absolute path** to the DLL; `LoadLibraryW` resolves relative paths against
  the *target's* working directory, not yours.
- **Privileges** — injecting into another process may require matching integrity level
  or `SeDebugPrivilege`.
- **AV/EDR** — `CreateRemoteThread` + `LoadLibrary` is a heavily-signatured pattern and
  will likely be flagged. That's expected for this learning exercise.

---

## Disclaimer

This code is provided for **educational purposes and authorized testing only**. Do not
use it on systems you do not own or have explicit permission to test.

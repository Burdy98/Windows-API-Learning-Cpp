#include <windows.h>

DWORD WINAPI MsgBoxPayload(IN LPVOID lpParameter)
{
    UNREFERENCED_PARAMETER(lpParameter);

    MessageBoxA(NULL, "Executed MsgBoxPayload Function", "MalDev", MB_OK | MB_ICONINFORMATION);

    return 0x00;
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    UNREFERENCED_PARAMETER(lpReserved);

    HANDLE hThread = NULL;

    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule); 

        if ((hThread = CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)&MsgBoxPayload, NULL, NULL, NULL)) != NULL) {
            CloseHandle(hThread);
        }

        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

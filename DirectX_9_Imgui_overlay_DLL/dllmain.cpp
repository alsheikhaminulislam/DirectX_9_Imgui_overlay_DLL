#include "UI.h"
#include "dllmain.h"
HANDLE dllmain::hCurrentUIThread = nullptr;

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved)
{
    switch (fdwReason)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hinstDLL);
        UI::hCurrentModule = hinstDLL;
        dllmain::hCurrentUIThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)UI::Render, NULL, 0, NULL);
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        //TerminateThread(hCurrentUIThread, 0); 
        break;
    }
    return TRUE;
}
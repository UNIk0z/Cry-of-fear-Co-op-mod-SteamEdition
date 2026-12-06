// A DLL with a steamrelay::Worker, parked from DllMain like the adapter's relay thread (test-relay.cpp loads it,
// starts the thread and unloads it with FreeLibrary, as the engine does when it quits). Built with
// /DNO_PARK it skips the park: the thread then runs in the unloaded DLL and the fixture crashes, which is the bug
// the park prevents.
#include "relay.hpp"

static steamrelay::Worker worker;
static volatile LONG ticks=0;
static void tick(void*){InterlockedIncrement(&ticks);Sleep(1);}
extern "C" __declspec(dllexport) int __cdecl worker_start(){return worker.start(&tick,nullptr)?1:0;}
extern "C" __declspec(dllexport) LONG __cdecl worker_ticks(){return ticks;}
BOOL WINAPI DllMain(HINSTANCE,DWORD reason,LPVOID reserved){
#ifndef NO_PARK
 if(reason==DLL_PROCESS_DETACH&&!reserved)worker.park();
#else
 (void)reason;(void)reserved;
#endif
 return TRUE;
}

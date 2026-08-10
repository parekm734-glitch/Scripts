#include "Tools/safe_ptr.hpp"
#include "overlay/Overlay.hpp"
#include "Entity/EntityLoop.hpp"
#include "Entity/UpdateEntities.hpp"
#include "Misc/Misc.hpp"
#include "AIM/Aim.hpp"
#include "Other/global.h"
#include <tlhelp32.h>
#include <thread>
#include <fstream>
#include <regex>
#include "Tools/json.hpp"


#include <windows.h>
#include <stdio.h>

void AllocateConsole() {
	AllocConsole();
	FILE* fp;
	freopen_s(&fp, "CONOUT$", "w", stdout);
	freopen_s(&fp, "CONOUT$", "w", stderr);
}

void fFreeConsole() {
	FreeConsole();
}


int main(int argc, char* argv[]) {

	

	drv = new driver_manager(GetProcId(L"RustClient.exe"));


	user_login = const_cast<char*>("LGIN");

	std::cout << "drv" << drv << "\n";


	config_path = "C:\\";

	std::cout << "cfg path: " << config_path << "\n";

	user_login = const_cast<char*>("LGIN");


	std::cout << "medal ready\n";
	std::this_thread::sleep_for(std::chrono::milliseconds(1000));

	//fFreeConsole();

	while (!hwnd) {
		hwnd = FindWindowA("Chrome_WidgetWin_1", "Discord Overlay");
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	}

	std::cout << "medal hwnd found\n";


	while (0) {
		if (GetAsyncKeyState(VK_DELETE) & 0x8000) {
			break;
		}
		std::this_thread::sleep_for(std::chrono::milliseconds(10));
	}
	


	std::cout << drv->pid << " get rust\n";

	gBase = GetModuleBaseAddress(drv->pid, "GameAssembly.dll");
	//gBase = drv->get_module_base(L"GameAssembly.dll");
	std::cout << std::hex << "gBjasfje addr:  0x" << gBase << "\n";

	if(1) Beep(300, 200);


	std::thread OverlayThread(OverlayLoop);
	while (!ovrl_inited) { // !ovrl_inited
		std::this_thread::sleep_for(std::chrono::milliseconds(300));
	}



	sHeight = GetSystemMetrics(SM_CYSCREEN);
	sWidth = GetSystemMetrics(SM_CXSCREEN);

	
	if (!gBase) {
		return -1;
	}

	if (1) Beep(300, 200);




	Mutex = std::make_unique<_Mutex>();
	Mutex->PlayerSync = std::make_unique<std::mutex>();
	Mutex->UpdatedPlayerSync = std::make_unique<std::mutex>();
	Mutex->pos_cache = std::make_unique<std::mutex>();
	
	playerList = std::make_unique<std::vector<BasePlayer>>();
	updatedPlayerList = std::make_unique<std::vector<BasePlayer>>();

	world_list = std::make_unique<std::vector<MiscEntity>>();
	farm_list = std::make_unique<std::vector<MiscEntity>>();
	ai_list = std::make_unique<std::vector<MiscEntity>>();

	allPrefabs = std::make_unique<std::vector<MiscEntity>>();

	localPlayer = std::make_unique<BasePlayer>();

	nearestPlayer = std::make_unique<BasePlayer>();
	nearestPlayerVis = std::make_unique<BasePlayer>();
	

	std::thread entityLoopThread(entityLoop);
	
	std::thread UpdateEntitiesThread(UpdateEntities);
	

	std::thread MiscThread(Misc);
	std::thread KeysThread(Keys);
	
	
	std::thread debug_Thread(debug);
	std::thread debug_Thread2(updateViewOffset);
	
	std::thread debug_time_cycleThread2(time_cycle);
	
	std::thread aim_thread(Aim);
	std::thread tod_thread(tod_cycle);
	std::thread move_thread(move);
	std::thread omni_move_thread(omni_move);
	std::thread omni_move_thread2(omni_move2);
	std::thread always_shoot_thread(always_shoot);
	

	//std::thread bullet_thread(cr3);
	std::thread getViewMatrix_thread(getViewMatrix);
	HANDLE hThread = getViewMatrix_thread.native_handle();
	if (!SetThreadPriority(hThread, THREAD_PRIORITY_HIGHEST)) {
		std::cerr << "Failed to set thread priority\n";
	}

	std::thread cachePlayerPosition_thread(cachePlayerPosition);
	
	std::thread fly_test_thread(fly_test);
	std::thread zoom_thread(zoom);
	std::thread zoom2_thread(zoom_setter);
	

	std::thread misc_visual_updater_thread(misc_visual_updater);
	std::thread slow_dd_cycle_thread(slow_dd_cycle);
	std::thread game_activityZ_cycle_thrd(game_activityZ_cycle);
	
	OverlayThread.join();
	//entityLoopThread.join();
	return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
	if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
		CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)main, NULL, 0, NULL);
	}
	return TRUE;
}
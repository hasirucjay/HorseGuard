#include "common.hpp"
#include "core/hooking/Hooking.hpp"
#include "core/memory/ModuleMgr.hpp"
#include "game/backend/AntiAfk.hpp"
#include "game/backend/EntityRemoval.hpp"
#include "game/backend/Self.hpp"
#include "game/pointers/Pointers.hpp"

namespace YimMenu
{
    std::atomic<bool> g_Running{true};
    HINSTANCE g_DllInstance{};
    HANDLE g_MainThread{};
    DWORD g_MainThreadId{};

    static DWORD Main(void*)
    {
        const auto logDir = std::filesystem::path(std::getenv("appdata")) / "HorseGuard";
        std::filesystem::create_directories(logDir);

        LogHelper::Init("HorseGuard", logDir / "horseguard.log");

        //LOG(INFO) << "HorseGuard - Standalone Crash Protection";
        LOG(INFO) << "Initializing...";

        if (!ModuleMgr.LoadModules())
        {
            LOG(FATAL) << "Failed to load modules";
            goto unload;
        }

        if (!Pointers.Init())
        {
            LOG(FATAL) << "Failed to find pointers";
            goto unload;
        }

        if (!Hooking::Init())
        {
            LOG(FATAL) << "Failed to initialize hooks";
            goto unload;
        }

        //LOG(INFO) << "All protections active. Press END to unload.";

        while (g_Running)
        {
            if (GetAsyncKeyState(VK_END) & 0x1)
                g_Running = false;

            Self::Update();
            AntiAfk::Tick();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        LOG(INFO) << "Unloading HorseGuard...";

    unload:
        Hooking::Destroy();
        LOG(INFO) << "Goodbye!";
        LogHelper::Destroy();

        FreeLibraryAndExitThread(g_DllInstance, EXIT_SUCCESS);
        return EXIT_SUCCESS;
    }
}

BOOL WINAPI DllMain(HINSTANCE dllInstance, DWORD reason, void*)
{
    using namespace YimMenu;
    DisableThreadLibraryCalls(dllInstance);
    if (reason == DLL_PROCESS_ATTACH)
    {
        g_DllInstance = dllInstance;
        g_MainThread = CreateThread(nullptr, 0, Main, nullptr, 0, &g_MainThreadId);
    }
    return true;
}

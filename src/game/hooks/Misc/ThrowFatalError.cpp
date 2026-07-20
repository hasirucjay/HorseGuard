#include "core/hooking/DetourHook.hpp"
#include "core/logger/StackTrace.hpp"
#include "game/backend/Protections.hpp"
#include "game/hooks/Hooks.hpp"

#include <mutex>
#include <unordered_set>
#include <windows.h>

namespace YimMenu::Hooks
{
	void Misc::ThrowFatalError(int code, int fileHash, int fileLine)
	{
		const auto fatalId = (static_cast<std::uint64_t>(static_cast<std::uint32_t>(code)) << 32)
		                   ^ static_cast<std::uint32_t>(fileHash)
		                   ^ static_cast<std::uint32_t>(fileLine);
		static std::mutex fatalMutex;
		static std::unordered_set<std::uint64_t> loggedFatals;
		{
			std::lock_guard lock(fatalMutex);
			if (!loggedFatals.insert(fatalId).second)
				return;
		}

		// This is a game fatal callback, not a CPU access violation. Capture its
		// call stack without manufacturing an exception or misleading null-read.
		CONTEXT ctx{};
		ctx.ContextFlags = CONTEXT_FULL;
		RtlCaptureContext(&ctx);

		EXCEPTION_RECORD rec{};
		rec.ExceptionAddress = reinterpret_cast<PVOID>(ctx.Rip);
		EXCEPTION_POINTERS ep{&rec, &ctx};

		static thread_local StackTrace trace;
		trace.NewStackTrace(&ep, "GAME_FATAL_ERROR", false);

		LOG(FATAL) << "Game fatal error - Code: " << HEX(static_cast<std::uint32_t>(code))
		             << " | FileHash: " << HEX(static_cast<std::uint32_t>(fileHash))
		             << " | FileLine: " << static_cast<std::uint32_t>(fileLine) << "\n"
		             << trace;
		Logger::FlushQueue();
	}
}

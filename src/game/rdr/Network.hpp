#pragma once
#include "Player.hpp"
#include "core/logger/ExceptionHandler.hpp"
#include "game/pointers/Pointers.hpp"
#include <atomic>
#include <cstdint>
#include <network/CNetObjectMgr.hpp>

namespace YimMenu::Network
{
	inline bool IsReadable(const void* ptr, size_t size)
	{
		return ptr && !IsBadReadPtr(ptr, size);
	}

	inline bool IsExecutableAddress(const void* ptr)
	{
		MEMORY_BASIC_INFORMATION mbi{};
		if (!ptr || !VirtualQuery(ptr, &mbi, sizeof(mbi)))
			return false;

		if (mbi.State != MEM_COMMIT || (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)))
			return false;

		const auto executable =
		    PAGE_EXECUTE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
		return (mbi.Protect & executable) != 0;
	}

	// CNetworkObjectMgr is a game singleton whose vtable is fixed for the lifetime of the
	// process. Validate and cache the vtable pointer on first use so subsequent calls pay
	// no VirtualQuery cost. s_MgrVtable == nullptr means "not yet cached".
	inline bool CanUnregisterNetworkObject(CNetworkObjectMgr* mgr, rage::netObject* object)
	{
		if (!IsReadable(object, sizeof(rage::netObject)))
			return false;

		static std::atomic<void**> s_MgrVtable{nullptr};
		auto vtable = s_MgrVtable.load(std::memory_order_relaxed);
		if (!vtable)
		{
			if (!IsReadable(mgr, sizeof(void*)))
				return false;
			vtable = *reinterpret_cast<void***>(mgr);
			// CNetworkObjectMgr::UnregisterNetworkObject is the eighth declared vtable entry.
			if (!IsReadable(vtable, sizeof(void*) * 8) || !IsExecutableAddress(vtable[7]))
				return false;
			s_MgrVtable.store(vtable, std::memory_order_relaxed);
		}

		// Guard against a dangling netObject: verify its vtable pointer is readable.
		return IsReadable(*reinterpret_cast<void***>(object), sizeof(void*));
	}

	inline void ForceRemoveNetworkEntity(uint16_t objectId, int ownershipToken = -1, bool deleteLocally = true, Player target = Player(nullptr))
	{
		(void)ownershipToken;
		(void)deleteLocally;
		(void)target;

		// UnregisterNetworkObject is not safe from HorseGuard's background pool scan.
		// It can jump through transient game state while RDR2 is mutating net objects.
		if (g_InPoolScan)
			return;

		// Pointers.GetNetObjectById is resolved once during Pointers::Init() and never
		// changes — validate it on first call and cache the result to avoid a VirtualQuery
		// syscall on every subsequent entity removal.
		static const bool s_GetNetObjectByIdValid =
		    IsExecutableAddress(reinterpret_cast<void*>(Pointers.GetNetObjectById));
		if (!s_GetNetObjectByIdValid)
			return;

		auto object = Pointers.GetNetObjectById(objectId);
		if (!object || !Pointers.NetworkObjectMgr || !IsReadable(Pointers.NetworkObjectMgr, sizeof(CNetworkObjectMgr*)))
			return;

		auto mgr = *Pointers.NetworkObjectMgr;
		if (CanUnregisterNetworkObject(mgr, object))
			mgr->UnregisterNetworkObject(object, 8, true, true);
	}
}

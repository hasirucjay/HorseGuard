#include "EntityRemoval.hpp"
#include "Self.hpp"
#include "core/logger/ExceptionHandler.hpp"
#include "game/pointers/Pointers.hpp"
#include "game/rdr/Entity.hpp"
#include "game/rdr/Network.hpp"
#include "game/rdr/Pools.hpp"

#include <entity/CDynamicEntity.hpp>
#include <entity/fwEntity.hpp>
#include <network/netObject.hpp>

namespace YimMenu
{
	static float DistanceSq(const rage::vector3& a, const rage::vector3& b)
	{
		float dx = a.x - b.x;
		float dy = a.y - b.y;
		float dz = a.z - b.z;
		return dx * dx + dy * dy + dz * dz;
	}

	static constexpr uint32_t MAX_REASONABLE_POOL_SIZE = 200000;

	class PoolScanGuard
	{
	public:
		PoolScanGuard()
		{
			g_InPoolScan = true;
		}

		~PoolScanGuard()
		{
			g_InPoolScan = false;
		}
	};

	static bool IsReadable(const void* ptr, size_t size)
	{
		return ptr && !IsBadReadPtr(ptr, size);
	}

	static bool IsPoolUsable(rage::fwBasePool* pool)
	{
		if (!IsReadable(pool, sizeof(rage::fwBasePool)))
			return false;

		if (!pool->m_Entries || !pool->m_Flags || pool->m_Size == 0 || pool->m_Size > MAX_REASONABLE_POOL_SIZE || pool->m_ItemSize == 0)
			return false;

		if (!IsReadable(pool->m_Flags, pool->m_Size))
			return false;

		return IsReadable(reinterpret_cast<void*>(pool->m_Entries), pool->m_ItemSize);
	}

	static constexpr float REMOVAL_RADIUS = 5.f; // meters — used by both modder removal and spawn forcefield

	// Single-pass scan: removes entities from other players within REMOVAL_RADIUS.
	// Covers both the spawn forcefield (all other players) and modder entity removal.
	// Only iterates each pool once per tick to avoid pool state races.
	static void ScanAndRemove(rage::fwBasePool* pool, const rage::vector3& localPos, uint8_t localOwnerId)
	{
		if (!IsPoolUsable(pool))
			return;

		PoolScanGuard scanGuard;
		for (auto entity : PoolUtils<Entity>(pool))
		{
			auto* rawPtr = reinterpret_cast<rage::fwEntity*>(entity.GetRawPointer());
			if (!IsReadable(rawPtr, sizeof(CDynamicEntity)))
				continue;

			auto netObj = entity.GetNetworkObject();
			if (!IsReadable(netObj, sizeof(rage::netObject)))
				continue;

			uint8_t ownerId = netObj->m_OwnerId;
			if (ownerId == localOwnerId || ownerId == 0xFF)
				continue;

			if (DistanceSq(rawPtr->m_Position, localPos) < REMOVAL_RADIUS * REMOVAL_RADIUS)
			{
				Network::ForceRemoveNetworkEntity(netObj->m_ObjectId, netObj->m_OwnershipToken);
			}
		}
	}

	void EntityRemoval::Tick()
	{
		if (!Pointers.IsSessionStarted || !*Pointers.IsSessionStarted)
			return;

		if (!Pointers.NetworkObjectMgr || !*Pointers.NetworkObjectMgr)
			return;

		auto localPed = Pointers.GetLocalPed ? Pointers.GetLocalPed() : nullptr;
		if (!localPed)
			return;

		auto localPos    = reinterpret_cast<rage::fwEntity*>(localPed)->m_Position;
		uint8_t localIdx = static_cast<uint8_t>(Self::GetPlayer().GetId());

		ScanAndRemove(GetPedPool(), localPos, localIdx);
		ScanAndRemove(GetVehiclePool(), localPos, localIdx);
		ScanAndRemove(GetObjectPool(), localPos, localIdx);
	}
}

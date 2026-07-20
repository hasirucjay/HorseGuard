#include "Pools.hpp"
#include "game/pointers/Pointers.hpp"

#include <rage/pools.hpp>

namespace YimMenu
{
	rage::fwBasePool* GetPedPool()
	{
		if (!Pointers.PedPool || !Pointers.PedPool->m_IsSet)
			return nullptr;
		uint64_t x = _rotl64(Pointers.PedPool->m_Second, 30);
		return reinterpret_cast<rage::fwBasePool*>(~_rotl64(_rotl64(x ^ Pointers.PedPool->m_First, ((x & 0xFF) & 31) + 3), 32));
	}

	rage::fwBasePool* GetObjectPool()
	{
		if (!Pointers.ObjectPool || !Pointers.ObjectPool->m_IsSet)
			return nullptr;
		uint64_t x = _rotl64(Pointers.ObjectPool->m_Second, 30);
		return reinterpret_cast<rage::fwBasePool*>(~_rotl64(_rotl64(x ^ Pointers.ObjectPool->m_First, 32), ((x & 0xFF) & 31) + 2));
	}

	rage::fwBasePool* GetVehiclePool()
	{
		if (!Pointers.VehiclePool || !Pointers.VehiclePool->m_IsSet)
			return nullptr;
		uint64_t x = _rotl64(Pointers.VehiclePool->m_Second, 31);
		return reinterpret_cast<rage::fwBasePool*>(~_rotl64(_rotl64(x ^ Pointers.VehiclePool->m_First, 32), ((x & 0xFF) & 31) + 4));
	}
}

#pragma once
#include "game/pointers/Pointers.hpp"

namespace STREAMING
{
	inline bool IS_MODEL_A_PED(uint32_t hash)
	{
		if (!hash) return false;
		uint32_t type = 0;
		auto info = YimMenu::Pointers.GetModelInfo ? YimMenu::Pointers.GetModelInfo(hash, &type) : nullptr;
		return info != nullptr && type == 5;
	}

	inline bool IS_MODEL_A_VEHICLE(uint32_t hash)
	{
		if (!hash) return false;
		uint32_t type = 0;
		auto info = YimMenu::Pointers.GetModelInfo ? YimMenu::Pointers.GetModelInfo(hash, &type) : nullptr;
		return info != nullptr && type == 3;
	}

	inline bool _IS_MODEL_AN_OBJECT(uint32_t hash)
	{
		if (!hash) return false;
		uint32_t type = 0;
		auto info = YimMenu::Pointers.GetModelInfo ? YimMenu::Pointers.GetModelInfo(hash, &type) : nullptr;
		return info != nullptr && (type == 1 || type == 2 || type == 4);
	}
}

namespace WEAPON
{
	inline bool IS_WEAPON_VALID(uint32_t hash)
	{
		return hash != 0 && hash != 0xFFFFFFFF;
	}

	inline bool _IS_AMMO_VALID(uint32_t hash)
	{
		return hash != 0 && hash != 0xFFFFFFFF;
	}
}

namespace OBJECT
{
	inline bool _IS_PICKUP_TYPE_VALID(uint32_t hash)
	{
		return hash != 0 && hash != 0xFFFFFFFF;
	}
}

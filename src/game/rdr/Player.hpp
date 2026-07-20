#pragma once
#include "game/backend/Detections.hpp"
#include "Entity.hpp"
#include <cstdint>

class CNetGamePlayer;
union netAddress;

namespace rage
{
	class rlGamerInfo;
	class rlGamerInfoBase;
	class netPeerAddress;
}

namespace YimMenu
{
	class PlayerData;

	class Player
	{
		CNetGamePlayer* m_Handle;

	public:
		Player() :
		    m_Handle(nullptr)
		{
		}

		Player(uint8_t id);

		constexpr Player(CNetGamePlayer* netGamePlayer) :
		    m_Handle(netGamePlayer)
		{
		}

		bool IsValid() const;
		int GetId();
		const char* GetName();
		CNetGamePlayer* GetHandle();
		rage::rlGamerInfo* GetGamerInfo();
		uint32_t GetMessageId();
		uint64_t GetRID();
		bool IsFriend();

		PlayerData& GetData();
		void AddDetection(Detection det);
		Entity GetPed();

		bool operator==(Player other);

		inline operator bool()
		{
			return IsValid();
		}

		inline operator int() = delete;
	};
	static_assert(sizeof(Player) == 8, "don't add anything else to Player");
}

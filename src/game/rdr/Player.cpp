#include "Player.hpp"
#include "game/backend/Players.hpp"
#include "game/pointers/Pointers.hpp"

#include <network/CNetGamePlayer.hpp>
#include <network/rlGamerInfo.hpp>
#include <player/CPlayerInfo.hpp>

namespace YimMenu
{
	Player::Player(uint8_t id)
	{
		m_Handle = Pointers.GetNetPlayerFromPid ? Pointers.GetNetPlayerFromPid(id) : nullptr;
	}

	bool Player::IsValid() const
	{
		return m_Handle != nullptr;
	}

	int Player::GetId()
	{
		if (!IsValid()) return -1;
		return m_Handle->m_PlayerIndex;
	}

	const char* Player::GetName()
	{
		if (!IsValid()) return "Unknown";
		return m_Handle->GetName();
	}

	CNetGamePlayer* Player::GetHandle()
	{
		return m_Handle;
	}

	rage::rlGamerInfo* Player::GetGamerInfo()
	{
		if (!IsValid()) return nullptr;
		return m_Handle->GetGamerInfo();
	}

	uint32_t Player::GetMessageId()
	{
		if (!IsValid()) return -1;
		return m_Handle->m_MessageId;
	}

	uint64_t Player::GetRID()
	{
		auto info = GetGamerInfo();
		if (!info) return 0;
		return info->m_GamerHandle2.m_RockstarId;
	}

	bool Player::IsFriend()
	{
		return false;
	}

	PlayerData& Player::GetData()
	{
		return Players::GetPlayerData((uint8_t)GetId());
	}

	void Player::AddDetection(Detection det)
	{
		if (!IsValid()) return;
		GetData().m_Detections.insert(det);
		if (auto it = g_DetectionDescs.find(det); it != g_DetectionDescs.end())
		{
			LOG(WARNING) << "Detection: " << GetName() << " - " << it->second;
		}

		if (det == Detection::TRIED_CRASH_PLAYER || det == Detection::TRIED_KICK_PLAYER)
		{
			auto& data = GetData();
			if (!data.m_BlockIncomingSync)
			{
				data.m_BlockIncomingSync = true;
				data.m_BlockNetEvents    = true;
				LOG(WARNING) << "Auto-blocked " << GetName() << " (crash/kick attempt)";
			}
		}
	}

	Entity Player::GetPed()
	{
		if (!IsValid()) return Entity(nullptr);
		return Entity(m_Handle->m_PlayerInfo ? m_Handle->m_PlayerInfo->m_Ped : nullptr);
	}

	bool Player::operator==(Player other)
	{
		return m_Handle == other.m_Handle;
	}
}

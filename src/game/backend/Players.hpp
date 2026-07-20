#pragma once
#include "game/rdr/Player.hpp"
#include "PlayerData.hpp"

namespace YimMenu
{
	class Players
	{
		std::unordered_map<uint8_t, Player> m_Players{};
		std::unordered_map<uint8_t, PlayerData> m_PlayerDatas{};
		Player m_SelectedPlayer = Player((uint8_t)0);

	public:
		static void OnPlayerJoin(CNetGamePlayer* player)
		{
			GetInstance().OnPlayerJoinImpl(player);
		}

		static void OnPlayerLeave(CNetGamePlayer* player)
		{
			GetInstance().OnPlayerLeaveImpl(player);
		}

		static std::unordered_map<uint8_t, Player>& GetPlayers()
		{
			return GetInstance().m_Players;
		}

		static Player GetByRID(uint64_t rid)
		{
			return GetInstance().GetByRIDImpl(rid);
		}

		static Player GetByMessageId(int id)
		{
			return GetInstance().GetByMessageIdImpl(id);
		}

		static PlayerData& GetPlayerData(uint8_t idx)
		{
			return GetInstance().m_PlayerDatas[idx];
		}

	private:
		Players();

		static Players& GetInstance()
		{
			static Players Instance;
			return Instance;
		}

		void OnPlayerJoinImpl(CNetGamePlayer* player);
		void OnPlayerLeaveImpl(CNetGamePlayer* player);
		Player GetByRIDImpl(uint64_t rid);
		Player GetByMessageIdImpl(int id);
	};
}

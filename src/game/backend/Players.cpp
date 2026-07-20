#include "Players.hpp"
#include "game/pointers/Pointers.hpp"

#include <network/CNetGamePlayer.hpp>
#include <network/CNetworkPlayerMgr.hpp>
#include <network/rlGamerInfo.hpp>

namespace YimMenu
{
	Players::Players()
	{
		const auto& playerMgr = Pointers.NetworkPlayerMgr;
		if (!playerMgr)
			return;

		for (uint8_t idx = 0; idx < 32u; idx++)
		{
			if (const auto& netPlayer = playerMgr->m_PlayerList[idx];
			    netPlayer && Pointers.GetNetPlayerFromPid && (Pointers.GetNetPlayerFromPid(idx) == netPlayer) && netPlayer->IsValid())
			{
				OnPlayerJoin(netPlayer);
			}
		}
	}

	void Players::OnPlayerJoinImpl(CNetGamePlayer* player)
	{
		if (!player)
			return;
		auto id = player->m_PlayerIndex;
		m_Players[id] = Player(player);
		LOG(INFO) << "Player joined: " << player->GetName() << " (Slot " << (int)id << ")";
	}

	void Players::OnPlayerLeaveImpl(CNetGamePlayer* player)
	{
		if (!player)
			return;
		auto id = player->m_PlayerIndex;
		m_Players.erase(id);
		m_PlayerDatas.erase(id);
		LOG(INFO) << "Player left: " << player->GetName() << " (Slot " << (int)id << ")";
	}

	Player Players::GetByRIDImpl(uint64_t rid)
	{
		for (auto& [id, player] : m_Players)
		{
			if (player.IsValid() && player.GetRID() == rid)
				return player;
		}
		return Player(nullptr);
	}

	Player Players::GetByMessageIdImpl(int id)
	{
		for (auto& [idx, player] : m_Players)
		{
			if (player.IsValid() && player.GetMessageId() == id)
				return player;
		}
		return Player(nullptr);
	}
}

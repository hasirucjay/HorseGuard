#pragma once
#include "Detections.hpp"
#include "core/misc/RateLimiter.hpp"
#include "game/rdr/Player.hpp"
#include <unordered_set>
#include <chrono>

namespace YimMenu
{
	class PlayerData
	{
	public:
		std::unordered_set<Detection> m_Detections{};
		Player m_SpectatingPlayer{nullptr};
		bool m_UseSessionSplitKick{};
		bool m_BlockExplosions{};
		bool m_BlockParticles{};
		bool m_BlockIncomingSync{};
		bool m_BlockOutgoingSync{};
		bool m_BlockNetEvents{};
		bool m_GhostMode{};

		RateLimiter m_VehicleFloodLimit{10s, 20};
		RateLimiter m_LargeVehicleFloodLimit{15s, 5};
		RateLimiter m_PedFloodLimit{10s, 30};
		RateLimiter m_AnimalFloodLimit{10s, 50};
		RateLimiter m_ObjectFloodLimit{10s, 50};
		RateLimiter m_TickerMessageRateLimit{5s, 3};
		RateLimiter m_EventSpamLimit{5s, 15};

		std::optional<std::uint64_t> m_PeerIdToSpoofTo{};
	};
}

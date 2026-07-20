#include "core/hooking/DetourHook.hpp"
#include "core/frontend/Notifications.hpp"
#include "game/backend/Protections.hpp"
#include "game/backend/Self.hpp"
#include "game/hooks/Hooks.hpp"
#include "game/rdr/Enums.hpp"
#include "game/pointers/Pointers.hpp"
#include "game/backend/PlayerData.hpp"

#include <network/CNetGamePlayer.hpp>
#include <network/netObject.hpp>

namespace
{
	using namespace YimMenu;

	std::chrono::steady_clock::time_point g_LastPedSyncNotify{};
	std::chrono::steady_clock::time_point g_LastMountNotify{};
	constexpr auto NOTIFY_COOLDOWN = std::chrono::seconds(5);
}

namespace YimMenu::Hooks
{
	int Protections::HandleCloneSync(void* mgr, CNetGamePlayer* src, CNetGamePlayer* dst, uint16_t objectType, uint16_t objectId, rage::datBitBuffer* buffer, int a7, int a8, void* a9)
	{
		if (!src)
			goto call_original;

		if (Player(src).IsValid() && Player(src).GetData().m_BlockIncomingSync)
			return 0;

		if (Self::GetPed())
		{
			auto localPedObjId = Self::GetPed().GetNetworkObjectId();

			if (objectId == localPedObjId && objectType == (uint16_t)NetObjType::Player)
			{
				auto now = std::chrono::steady_clock::now();
				if (now - g_LastPedSyncNotify > NOTIFY_COOLDOWN)
				{
					Notifications::Show("Protections", std::format("Blocked player sync crash from {}", src->GetName()), NotificationType::Warning);
					g_LastPedSyncNotify = now;
				}
				Player(src).AddDetection(Detection::TRIED_CRASH_PLAYER);
				return 0;
			}

			if (Self::GetMount() && Self::GetMount().GetNetworkObjectId() == objectId && Self::GetMount().HasControl())
			{
				auto netObj = Pointers.GetNetObjectById(objectId);
				if (netObj && netObj->m_OwnerId == Self::GetPlayer().GetId())
				{
					auto now = std::chrono::steady_clock::now();
					if (now - g_LastMountNotify > NOTIFY_COOLDOWN)
					{
						Notifications::Show("Protections", std::format("Blocked kick from mount from {}", src->GetName()), NotificationType::Warning);
						g_LastMountNotify = now;
					}
					return 0;
				}
			}
		}

	call_original:
		YimMenu::Protections::SetSyncingPlayer(src);
		auto result = BaseHook::Get<Protections::HandleCloneSync, DetourHook<decltype(&Protections::HandleCloneSync)>>()->Original()(mgr, src, dst, objectType, objectId, buffer, a7, a8, a9);
		YimMenu::Protections::SetSyncingPlayer(nullptr);
		return result;
	}
}

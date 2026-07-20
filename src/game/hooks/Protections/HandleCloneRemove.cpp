#include "core/hooking/DetourHook.hpp"
#include "game/hooks/Hooks.hpp"
#include "game/backend/Self.hpp"
#include "core/frontend/Notifications.hpp"
#include "game/backend/FiberPool.hpp"
#include "game/backend/Detections.hpp"
#include "game/backend/PlayerData.hpp"
#include "game/rdr/Player.hpp"

#include <network/CNetGamePlayer.hpp>
#include <player/CPlayerInfo.hpp>

namespace YimMenu::Hooks
{
	int Protections::HandleCloneRemove(void* mgr, CNetGamePlayer* sender, CNetGamePlayer* target, uint16_t objectId, int ownershipToken, bool unk)
	{
		if (sender && Player(sender).IsValid() && Player(sender).GetData().m_BlockIncomingSync)
			return 0;

		if (Self::GetPed() && Self::GetPed().GetNetworkObjectId() == objectId)
		{
			Player(sender).AddDetection(Detection::TRIED_CRASH_PLAYER);
			Notifications::Show("Protections", std::format("Blocked player ped removal crash from {}", sender->GetName()), NotificationType::Warning);
			return 0;
		}

		if (Self::GetMount() && Self::GetMount().GetNetworkObjectId() == objectId)
		{
			Player(sender).AddDetection(Detection::TRIED_CRASH_PLAYER);
			FiberPool::Push([] {
				if (Self::GetMount())
					Self::GetMount().ForceSync();
			});

			Notifications::Show("Protections", std::format("Blocked delete mount from {}", sender->GetName()), NotificationType::Warning);
			return 0;
		}

		if (Self::GetVehicle() && Self::GetVehicle().GetNetworkObjectId() == objectId)
		{
			Player(sender).AddDetection(Detection::TRIED_CRASH_PLAYER);
			FiberPool::Push([] {
				if (Self::GetVehicle())
					Self::GetVehicle().ForceSync();
			});

			Notifications::Show("Protections", std::format("Blocked delete vehicle from {}", sender->GetName()), NotificationType::Warning);
			return 0;
		}

		return BaseHook::Get<Protections::HandleCloneRemove, DetourHook<decltype(&Protections::HandleCloneRemove)>>()->Original()(mgr, sender, target, objectId, ownershipToken, unk);
	}
}
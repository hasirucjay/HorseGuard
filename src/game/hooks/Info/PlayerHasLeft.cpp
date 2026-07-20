#include "core/hooking/BaseHook.hpp"
#include "core/hooking/DetourHook.hpp"
#include "game/backend/Players.hpp"
#include "game/hooks/Hooks.hpp"

#include <network/CNetGamePlayer.hpp>

namespace YimMenu::Hooks
{
	void Info::PlayerHasLeft(CNetGamePlayer* player)
	{
		BaseHook::Get<Info::PlayerHasLeft, DetourHook<decltype(&Info::PlayerHasLeft)>>()->Original()(player);
		Players::OnPlayerLeave(player);
	}
}

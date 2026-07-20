#include "core/hooking/DetourHook.hpp"
#include "game/backend/PlayerData.hpp"
#include "game/hooks/Hooks.hpp"
#include "game/pointers/Pointers.hpp"
#include "game/rdr/Nodes.hpp"
#include "game/backend/Protections.hpp"
#include "util/Joaat.hpp"

#include <network/netObject.hpp>

namespace YimMenu::Hooks
{
	bool Protections::CanApplyData(rage::netSyncTree* tree, rage::netObject* object)
	{
		if (!BaseHook::Get<Protections::CanApplyData, DetourHook<decltype(&Protections::CanApplyData)>>()->Original()(tree, object))
			return false;

		// Drop all data application from a sync-blocked player. This is the apply
		// path for updates to existing objects (e.g. player appearance) — without
		// this guard, a blocked player's repeated crash attempts still get parsed.
		if (auto syncer = YimMenu::Protections::GetSyncingPlayer();
		    syncer && syncer.IsValid() && syncer.GetData().m_BlockIncomingSync)
			return false;

		if (ShouldBlockSync(tree, (NetObjType)object->m_ObjectType, object))
			return false;

		return true;
	}
}
#include "core/commands/BoolCommand.hpp"
#include "core/hooking/DetourHook.hpp"
#include "game/hooks/Hooks.hpp"

namespace YimMenu::Features
{
	BoolCommand _LogPresenceEvents{"logpresenceevents", "Log Presence Events", "Logs Presence Events"};
}

namespace YimMenu::Hooks
{
	void Protections::HandlePresenceEvent(int localGamerIndex, __int64 data, __int64 source)
	{
		if (Features::_LogPresenceEvents.GetState())
		{
			const auto payload = *(char**)(data + 8);
			LOG(VERBOSE) << "HandlePresenceEvent :: " << payload;
		}

		BaseHook::Get<Protections::HandlePresenceEvent, DetourHook<decltype(&Protections::HandlePresenceEvent)>>()->Original()(localGamerIndex, data, source);
	}
}

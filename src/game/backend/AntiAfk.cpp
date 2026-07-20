#include "AntiAfk.hpp"
#include "game/pointers/Pointers.hpp"
#include "game/rdr/ScriptGlobal.hpp"

#include <climits>

namespace YimMenu
{
	void AntiAfk::Tick()
	{
		if (!Pointers.IsSessionStarted || !*Pointers.IsSessionStarted)
			return;

		static constexpr auto afkSwitch = ScriptGlobal(1102813).At(3918);
		static constexpr auto timer     = ScriptGlobal(1102813).At(3919);

		if (!afkSwitch.CanAccess(true) || !timer.CanAccess(true))
			return;

		*timer.As<int*>()     = INT_MAX;
		*afkSwitch.As<bool*>() = false;
	}
}

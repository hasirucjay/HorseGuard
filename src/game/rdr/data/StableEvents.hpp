#pragma once
#include <unordered_map>
#include <string>

namespace YimMenu::Data
{
	inline const std::unordered_map<int, std::pair<int, std::string>> g_StableMountEvent = {
	    {0, {0, "Unknown"}},
	    {1, {1, "Spawn"}},
	    {2, {2, "Dismiss"}},
	    {3, {3, "Kill"}},
	    {4, {4, "Revive"}},
	    {5, {5, "Flee"}},
	};
}

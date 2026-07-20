#pragma once
#include "BoolCommand.hpp"

namespace YimMenu
{
	class Commands
	{
	public:
		static void AddCommand(void*) {}
		static void AddBoolCommand(BoolCommand*) {}
		static void RemoveCommand(void*) {}
	};
}

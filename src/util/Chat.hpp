#pragma once
#include <string>

namespace YimMenu
{
	inline void RenderChatMessage(const char* message, const char* sender, auto)
	{
		LOG(INFO) << "[CHAT] " << sender << ": " << message;
	}
}

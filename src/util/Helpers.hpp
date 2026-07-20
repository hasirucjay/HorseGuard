#pragma once
#include <rage/datBitBuffer.hpp>

namespace YimMenu::Helpers
{
	inline void ReadString(char* output, int maxBits, rage::datBitBuffer* buffer)
	{
		int len = maxBits / 8;
		for (int i = 0; i < len; i++)
		{
			output[i] = buffer->Read<char>(8);
			if (output[i] == '\0')
				break;
		}
	}
}

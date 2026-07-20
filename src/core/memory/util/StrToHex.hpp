#pragma once
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>

namespace YimMenu
{
	constexpr std::uint8_t StrToHex(char c)
	{
		if (c >= '0' && c <= '9')
			return c - '0';
		if (c >= 'A' && c <= 'F')
			return c - 'A' + 10;
		if (c >= 'a' && c <= 'f')
			return c - 'a' + 10;
		return 0;
	}

	inline std::string BytesToHexStr(unsigned char* data, int len)
	{
		std::ostringstream ss;
		ss << std::hex << std::uppercase;
		for (int i = 0; i < len; ++i)
			ss << std::setw(2) << std::setfill('0') << (int)data[i];
		return ss.str();
	}
}

#pragma once
#include "game/pointers/Pointers.hpp"

namespace YimMenu
{
	class ScriptGlobal
	{
		std::int64_t m_Index;

	public:
		constexpr ScriptGlobal(std::int64_t index) : m_Index(index) {}

		constexpr ScriptGlobal At(std::ptrdiff_t offset) const
		{
			return ScriptGlobal(m_Index + offset);
		}

		constexpr ScriptGlobal At(std::ptrdiff_t offset, std::size_t size) const
		{
			return ScriptGlobal(m_Index + 1 + offset * static_cast<std::ptrdiff_t>(size));
		}

		bool CanAccess(bool is_mp = true) const
		{
			(void)is_mp;
			const auto block = (m_Index >> 18) & 0x3F;
			return Pointers.ScriptGlobals && block < 0x40 && Pointers.ScriptGlobals[block];
		}

		template<typename T>
		T As() const
		{
			if (CanAccess())
				return reinterpret_cast<T>(&Pointers.ScriptGlobals[(m_Index >> 18) & 0x3F][m_Index & 0x3FFFF]);
			return T{};
		}
	};
}

#pragma once
#include <filesystem>

namespace YimMenu
{
	class File
	{
		std::filesystem::path m_Path;

	public:
		File(const std::filesystem::path& path) : m_Path(path) {}

		const std::filesystem::path& Path() const { return m_Path; }
	};
}

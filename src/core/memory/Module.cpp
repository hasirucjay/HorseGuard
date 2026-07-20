#include "Module.hpp"

namespace YimMenu
{
	Module::Module(LDR_DATA_TABLE_ENTRY* dllEntry) :
	    m_Path(dllEntry->FullDllName.Buffer),
	    m_Name(m_Path.filename().string()),
	    m_Base(dllEntry->DllBase),
	    m_Size(0)
	{
		const auto ntHeader = GetNtHeader();
		if (ntHeader)
		{
			m_Size = ntHeader->OptionalHeader.SizeOfCode;
		}
	}

	const std::string_view Module::Name() const
	{
		return m_Name;
	}

	bool Module::Valid() const
	{
		return m_Size;
	}

	IMAGE_NT_HEADERS* Module::GetNtHeader() const
	{
		if (!m_Base)
			return nullptr;

		const auto offset = m_Base.As<IMAGE_DOS_HEADER*>()->e_lfanew;
		return m_Base.Add(offset).As<IMAGE_NT_HEADERS*>();
	}
}

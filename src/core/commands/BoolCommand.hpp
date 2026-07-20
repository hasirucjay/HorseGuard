#pragma once
#include <string>

namespace YimMenu
{
	class BoolCommand
	{
	protected:
		bool m_State;
		std::string m_Name;
		std::string m_Label;
		std::string m_Description;

	public:
		BoolCommand(std::string name, std::string label, std::string description, bool def_value = false)
		    : m_Name(std::move(name)), m_Label(std::move(label)), m_Description(std::move(description)), m_State(def_value)
		{
		}

		bool GetState() const { return m_State; }
		void SetState(bool state) { m_State = state; }
	};
}

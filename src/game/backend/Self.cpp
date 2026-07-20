#include "Self.hpp"
#include "game/pointers/Pointers.hpp"

#include <ped/CPed.hpp>
#include <network/netObject.hpp>
#include <network/CNetGamePlayer.hpp>

namespace YimMenu
{
	Self::Self() :
	    m_SelfPed(nullptr),
	    m_SelfPlayer(nullptr),
	    m_Mount(nullptr),
	    m_Vehicle(nullptr)
	{
	}

	void Self::UpdateImpl()
	{
		if (Pointers.GetLocalPed)
		{
			auto ped = Pointers.GetLocalPed();
			if (ped)
			{
				m_SelfPed = Ped(ped);
				if (ped->m_NetObject)
				{
					m_SelfPlayer = Player(ped->m_NetObject->m_OwnerId);
				}
			}
			else
			{
				m_SelfPed = Ped(nullptr);
				m_SelfPlayer = Player(nullptr);
			}
		}
		m_Mount = Ped(nullptr);
		m_Vehicle = Vehicle(nullptr);
	}
}

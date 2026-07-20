#include "Entity.hpp"
#include "game/pointers/Pointers.hpp"

#include <entity/CDynamicEntity.hpp>
#include <entity/fwEntity.hpp>
#include <network/netObject.hpp>

namespace YimMenu
{
	bool Entity::IsValid()
	{
		if (!m_Pointer && m_Handle)
		{
			m_Pointer = Pointers.HandleToPtr ? Pointers.HandleToPtr(m_Handle) : nullptr;
		}
		return m_Pointer != nullptr;
	}

	bool Entity::IsNetworked()
	{
		if (!IsValid()) return false;
		return GetNetworkObject() != nullptr;
	}

	rage::netObject* Entity::GetNetworkObject()
	{
		if (!m_Pointer)
			return nullptr;
		return reinterpret_cast<CDynamicEntity*>(m_Pointer)->m_NetObject;
	}

	bool Entity::HasControl()
	{
		auto netObj = GetNetworkObject();
		return netObj && !netObj->m_IsRemotelyControlled;
	}

	std::uint16_t Entity::GetNetworkObjectId()
	{
		auto netObj = GetNetworkObject();
		return netObj ? netObj->m_ObjectId : (uint16_t)-1;
	}

	bool Entity::IsPlayer()
	{
		return false;
	}

	bool Entity::IsMissionEntity()
	{
		return false;
	}

	int Entity::GetOwner()
	{
		auto netObj = GetNetworkObject();
		return netObj ? netObj->m_OwnerId : -1;
	}

	void Entity::ForceSync(Player*)
	{
		// No script context in protection-only DLL
	}

	void Entity::Delete()
	{
		// No script context in protection-only DLL
	}

	int Entity::GetModel()
	{
		return 0;
	}

	bool Entity::operator==(const Entity& other)
	{
		return m_Pointer == other.m_Pointer && m_Handle == other.m_Handle;
	}
}

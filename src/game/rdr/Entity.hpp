#pragma once
#include <cstdint>

namespace rage
{
	class netObject;
}

namespace YimMenu
{
	class Player;
	class Entity
	{
		void* m_Pointer;
		int m_Handle;

	public:
		constexpr Entity(void* pointer) :
		    m_Pointer(pointer),
		    m_Handle(0)
		{
		}

		constexpr Entity(int handle) :
		    m_Pointer(nullptr),
		    m_Handle(handle)
		{
		}

		constexpr Entity(void* pointer, int handle) :
		    m_Pointer(pointer),
		    m_Handle(handle)
		{
		}

		bool IsValid();
		bool IsNetworked();
		rage::netObject* GetNetworkObject();
		bool HasControl();
		std::uint16_t GetNetworkObjectId();
		bool IsPlayer();
		bool IsMissionEntity();
		int GetOwner();
		void ForceSync(Player* for_player = nullptr);
		void Delete();
		int GetModel();

		inline void* GetRawPointer() const { return m_Pointer; }

		inline operator bool()
		{
			return IsValid();
		}

		inline operator int() = delete;

		bool operator==(const Entity& other);
		bool operator!=(const Entity& other)
		{
			return !this->operator==(other);
		}
	};
}

#include "core/hooking/DetourHook.hpp"
#include "game/hooks/Hooks.hpp"

template<typename T>
bool isValidPtr(T ptr)
{
	if ((uint64_t)ptr == 0)
		return false;
	if ((uint64_t)ptr <= 0xFFFFFFFF)
		return false;
	if (((uint64_t)ptr & 0xFFFFFFFF) < 0x100)
		return false;
	if (((uint64_t)ptr & 0xFFFFFFFF) == 0xFFFFFFFF)
		return false;
	return true;
}

namespace YimMenu::Hooks
{
	bool Protections::DetachCrashPatch(uint64_t trailer, uint16_t flag, uint64_t r8)
	{
		if (!isValidPtr(trailer))
			return false;

		uint64_t entity = *(uint64_t*)(trailer + 0xA8);
		if (isValidPtr(entity)) {
			uint64_t entityDrawHandler = *(uint64_t*)(entity + 0x50);
			if (isValidPtr(entityDrawHandler)) {
				if ((*(uint32_t*)(entityDrawHandler + 0x5C) & 0xF) >= 2) {
					uint64_t info = *(uint64_t*)entityDrawHandler;
					if (isValidPtr(info)) {
						if (*(uint16_t*)(info + 0xC18) > 0) {
							if (!isValidPtr(*(uint64_t*)(info + 0xC10))) {
								*(uint16_t*)(info + 0xC18) = 0;
								return false;
							}
						}
					}
				}
			}
		}
		return BaseHook::Get<Protections::DetachCrashPatch, DetourHook<decltype(&Protections::DetachCrashPatch)>>()->Original()(trailer, flag, r8);
	}
}

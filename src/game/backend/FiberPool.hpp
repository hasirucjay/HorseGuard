#pragma once
#include <functional>

namespace YimMenu
{
	class FiberPool
	{
	public:
		static void Init(int) {}
		static void Destroy() {}

		static void Push(std::function<void()>)
		{
			// No fiber pool in protection-only DLL.
			// Deferred operations (ForceSync etc.) are skipped.
		}
	};
}

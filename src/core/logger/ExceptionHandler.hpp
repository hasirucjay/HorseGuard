#pragma once

namespace YimMenu
{
	// Set to true while iterating game pools from a background thread.
	// The VEH uses this flag to force-return from crashing pool accessors
	// instead of skipping a single instruction, which causes cascading AVs.
	extern thread_local bool g_InPoolScan;

	class ExceptionHandler final
	{
	public:
		ExceptionHandler();
		virtual ~ExceptionHandler();

	private:
		void* m_Handler;
		uint32_t m_OldErrorMode;
	};

	extern LONG VectoredExceptionHandler(EXCEPTION_POINTERS* exception_info);
}

#pragma once
#include <AsyncLogger/Logger.hpp>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>

#define ADD_COLOR_TO_STREAM(color) "\x1b[" << int(color) << "m"
#define RESET_STREAM_COLOR "\x1b[0m"
#define HEX(value) "0x" << std::hex << std::uppercase << DWORD64(value) << std::dec << std::nouppercase

namespace YimMenu
{
	class LogHelper final
	{
	public:
		~LogHelper()                           = default;
		LogHelper(const LogHelper&)            = delete;
		LogHelper(LogHelper&&)                 = delete;
		LogHelper& operator=(const LogHelper&) = delete;
		LogHelper& operator=(LogHelper&&)      = delete;

		static void Destroy()
		{
			GetInstance().DestroyImpl();
		}

		static bool Init(const std::string_view consoleName, const std::filesystem::path& logFile)
		{
			return GetInstance().InitImpl(consoleName, logFile);
		}

	private:
		LogHelper() {}

		static LogHelper& GetInstance()
		{
			static LogHelper i{};
			return i;
		}

		static const char* LevelStr(al::eLogLevel level)
		{
			switch (level)
			{
			case al::VERBOSE: return "VERBOSE";
			case al::INFO:    return "INFO";
			case al::WARNING: return "WARNING";
			case al::FATAL:   return "FATAL";
			}
			return "UNKNOWN";
		}

		// ANSI color per level: VERBOSE=dark gray, INFO=cyan, WARNING=yellow, FATAL=bright red
		static const char* LevelColor(al::eLogLevel level)
		{
			switch (level)
			{
			case al::VERBOSE: return "\x1b[90m";
			case al::INFO:    return "\x1b[96m";
			case al::WARNING: return "\x1b[93m";
			case al::FATAL:   return "\x1b[91m";
			}
			return "\x1b[0m";
		}

		static std::string FormatMessage(const al::LogMessagePtr& msg)
		{
			auto now  = std::chrono::system_clock::to_time_t(msg->Timestamp());
			auto* tm  = std::localtime(&now);
			char buf[32];
			std::strftime(buf, sizeof(buf), "%H:%M:%S", tm);
			auto text = msg->Message();
			if (!text.empty() && text.back() == '\n')
				text.pop_back();
			return std::string(buf) + " [" + LevelStr(msg->Level()) + "] " + text + "\n";
		}

		static std::string FormatMessageColored(const al::LogMessagePtr& msg)
		{
			auto now  = std::chrono::system_clock::to_time_t(msg->Timestamp());
			auto* tm  = std::localtime(&now);
			char buf[32];
			std::strftime(buf, sizeof(buf), "%H:%M:%S", tm);
			auto text = msg->Message();
			if (!text.empty() && text.back() == '\n')
				text.pop_back();
			return LevelColor(msg->Level()) + std::string(buf) + " [" + LevelStr(msg->Level()) + "] " + text + "\x1b[0m\n";
		}

		void DestroyImpl()
		{
			al::Logger::Destroy();
			if (m_FileOut.is_open())
				m_FileOut.close();
		}

		bool InitImpl(const std::string_view consoleName, const std::filesystem::path& logFile)
		{
			AllocConsole();
			SetConsoleTitleA(consoleName.data());

			// Enable ANSI escape code processing
			HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
			DWORD dwMode = 0;
			GetConsoleMode(hOut, &dwMode);
			SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

			// Redirect stdout/stderr to the new console window
			FILE* dummy{};
			freopen_s(&dummy, "CONOUT$", "w", stdout);
			freopen_s(&dummy, "CONOUT$", "w", stderr);
			std::cout.clear();
			std::cerr.clear();

			m_FileOut.open(logFile, std::ios::out | std::ios::trunc);

			al::Logger::Init();

			if (m_FileOut.is_open())
			{
				al::Logger::AddSink([this](al::LogMessagePtr msg) {
					m_FileOut << FormatMessage(msg) << std::flush;
				});
			}

			al::Logger::AddSink([](al::LogMessagePtr msg) {
				std::cout << FormatMessageColored(msg) << std::flush;
			});

			return true;
		}

		std::ofstream m_FileOut;
	};
}

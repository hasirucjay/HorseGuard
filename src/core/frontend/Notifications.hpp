#pragma once
#include <string>

namespace YimMenu
{
	enum class NotificationType
	{
		Info,
		Success,
		Warning,
		Error
	};

	class Notifications
	{
	public:
		static void Show(const std::string& title, const std::string& message, NotificationType type = NotificationType::Info)
		{
			switch (type)
			{
			case NotificationType::Warning:
				LOG(WARNING) << "[" << title << "] " << message;
				break;
			case NotificationType::Error:
				LOG(FATAL) << "[" << title << "] " << message;
				break;
			default:
				LOG(INFO) << "[" << title << "] " << message;
				break;
			}
		}
	};
}

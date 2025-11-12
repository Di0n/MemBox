#pragma once
#include <string>
namespace MemBox
{
	using ulong = unsigned long;
	using uint = unsigned int;

#ifdef _WIN32
	using PlatformString = std::wstring;
#else
	using PlatformString = std::string;
#endif
}
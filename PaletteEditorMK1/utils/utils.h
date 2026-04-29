#pragma once
#include <stddef.h>

#define VALIDATE_SIZE(struc, size) static_assert(sizeof(struc) == size, "Invalid structure size of " #struc)
#define VALIDATE_OFFSET(struc, member, offset) \
	static_assert(offsetof(struc, member) == offset, "The offset of " #member " in " #struc " is not " #offset "...")

#define LOG_INFO(msg, ...) eLog::Message(ELogLevel::Info, msg __VA_OPT__(,) __VA_ARGS__)
#define LOG_WARNING(msg, ...) eLog::Message(ELogLevel::Warning, msg __VA_OPT__(,) __VA_ARGS__)
#define LOG_ERROR(msg, ...) eLog::Message(ELogLevel::Error, msg __VA_OPT__(,) __VA_ARGS__)


#ifdef _DEBUG
	#define DEBUG_LOG(msg, ...) LOG_INFO(msg, ...)
#else
	#define DEBUG_LOG(func, msg, ...) ((void)0)
#endif
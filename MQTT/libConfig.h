#pragma once

#ifdef _WIN32
#define _WIN32_WINNT 0x0601
#endif // _WIN32

#ifdef _WIN32
#define LIB_UTILS_LOG
#define LIB_UTILS_LOG_COLOR
//#define LIB_UTILS_LINUX_CMDLINEWINTEST
#define LIB_SHARE_LOG_COUT
#endif // _WIN32

#define LIB_UTILS_LOG_FILE

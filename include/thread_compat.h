#ifndef THREAD_COMPAT_H
#define THREAD_COMPAT_H

#if defined(__MINGW32__)
#ifdef _WIN32_WINNT
#undef _WIN32_WINNT
#endif
#define _WIN32_WINNT 0x0501 // Windows XP
#ifdef WINVER
#undef WINVER
#endif
#define WINVER 0x0501
#endif

#if defined(__MINGW32__) && !defined(_GLIBCXX_HAS_GTHREADS)
// MinGW without native POSIX threads: use mingw-std-threads wrapper library
#include "mingw-std-threads/mingw.mutex.h"
#include "mingw-std-threads/mingw.thread.h"
#include "mingw-std-threads/mingw.condition_variable.h"
#include "mingw-std-threads/mingw.shared_mutex.h"
#else
// Standard environments (macOS, Linux, MSVC, or MinGW with posix threads)
#include <mutex>
#include <thread>
#include <condition_variable>
#include <shared_mutex>
#endif

#endif // THREAD_COMPAT_H

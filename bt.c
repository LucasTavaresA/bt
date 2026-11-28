#ifndef BT_FREESTANDING
#	include <errno.h>
#	include <stdio.h>
#	include <stdlib.h>
#	include <string.h>
#	include <sys/stat.h>
#	include <time.h>
#	if defined(_MSC_VER)
#		include <process.h>
#	else
#		include <unistd.h>
#	endif
#	ifndef _WIN32
#		include <sys/wait.h>
#	endif
#endif

// already freestanding
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>

#ifndef BT_DEF
#	define BT_DEF static inline
#endif

#ifndef BT_PRINTF_FMT
#	if defined(__MINGW_PRINTF_FORMAT)
#		define BT_PRINTF_FMT(fmt_index, args_index) \
			__attribute__((format(__MINGW_PRINTF_FORMAT, fmt_index, args_index)))
#	elif defined(__GNUC__) || defined(__clang__)
#		define BT_PRINTF_FMT(fmt_index, args_index) \
			__attribute__((format(printf, fmt_index, args_index)))
#	else
#		define BT_PRINTF_FMT(fmt_index, args_index)
#	endif
#endif

/// just a immutable string
typedef const char* const bt_string;

/// given an output and the inputs, checks if output needs to recompile.
/// halts if the stat() of any files fails, https://pubs.opengroup.org/onlinepubs/009696799/functions/stat.html.
/// bt_needs_recompile(output, inputs_count, inputs)
#define bt_needs_recompile(...) \
	bt__needs_recompile(__FILE__, __LINE__, __func__, __VA_ARGS__)

/// prints then runs a command with system().
/// returns system() status.
BT_DEF int bt_system(bt_string cmd);

/// creates a stack buffer, formats using vsnprintf() then runs with bt_system().
/// halts if BT_BUFSIZE is too small.
/// returns system() status.
/// bt_systemf(fmt, ...)
#define bt_systemf(...) bt__systemf(__FILE__, __LINE__, __func__, __VA_ARGS__)

/// prints then runs a command with system().
/// halts if system() fails or on non-zero exit status.
#define bt_xsystem(cmd) bt__xsystem(__FILE__, __LINE__, __func__, cmd)

/// creates a stack buffer, formats using vsnprintf() then runs with bt_xsystem().
/// halts if BT_BUFSIZE is too small.
/// halts if system() fails or on non-zero exit status.
/// bt_xsystemf(fmt, ...)
#define bt_xsystemf(...) bt__xsystemf(__FILE__, __LINE__, __func__, __VA_ARGS__)

#define BT_FIRST(...) BT__FIRST(__VA_ARGS__, 0)
#define BT__FIRST(x, ...) x
#define BT_REST(...) BT__REST(__VA_ARGS__, 0)
#define BT__REST(x, ...) __VA_ARGS__

/// rebuilds the file calling it, bt.c and all the changed inputs.
/// bt_rebuild_urself(argv, ...)
#define bt_rebuild_urself(...)                                            \
	bt__rebuild_urself(__FILE__, __LINE__, __func__, BT_FIRST(__VA_ARGS__), \
										 (const char* const[]){BT_REST(__VA_ARGS__)})

/// use bt_needs_recompile() instead.
BT_DEF bool bt__needs_recompile(bt_string file,
																const int line,
																bt_string func,
																bt_string output,
																const size_t inputs_count,
																const char* const inputs[]);

/// use bt_systemf() instead.
BT_DEF BT_PRINTF_FMT(4, 5) int bt__systemf(bt_string file,
																					 const int line,
																					 bt_string func,
																					 bt_string fmt,
																					 ...);

/// use bt_xsystem() instead.
BT_DEF void bt__xsystem(bt_string file,
												const int line,
												bt_string func,
												bt_string cmd);

/// use bt_xsystemf() instead.
BT_DEF BT_PRINTF_FMT(4, 5) void bt__xsystemf(bt_string file,
																						 const int line,
																						 bt_string func,
																						 bt_string fmt,
																						 ...);

/// use bt_rebuild_urself() instead.
BT_DEF void bt__rebuild_urself(bt_string file,
															 const int line,
															 bt_string func,
															 char** argv,
															 const char* const inputs[]);

#ifdef BT_IMPLEMENTATION

#	ifndef BT_BUFSIZE
#		define BT_BUFSIZE ((size_t)1024)
#	endif

#	ifndef BT_CC
#		if defined(_WIN32)
#			if defined(__clang__)
#				define BT_CC "clang"
#			elif defined(_MSC_VER)
#				define BT_CC "cl.exe"
#			else
#				define BT_CC "cc"
#			endif
#		else
#			define BT_CC "cc"
#		endif
#	endif

#	ifndef BT_CFLAGS
#		if defined(_MSC_VER) && !defined(__clang__)
#			define BT_CFLAGS "/std:c11"
#		else
#			define BT_CFLAGS "-std=c11"
#		endif
#	endif

#	ifndef BT_CWARNINGS
#		if defined(_MSC_VER) && !defined(__clang__)
#			define BT_CWARNINGS "/W4 /nologo /D_CRT_SECURE_NO_WARNINGS"
#		else
#			define BT_CWARNINGS "-Wall -Wextra -pedantic"
#		endif
#	endif

#	ifndef BT_CDEBUG
#		if defined(_MSC_VER) && !defined(__clang__)
#			define BT_CDEBUG "/Zi"
#		else
#			define BT_CDEBUG "-ggdb"
#		endif
#	endif

#	if defined(_MSC_VER) && !defined(__clang__)
#		define BT__COUTPUT "/Fe"
#	else
#		define BT__COUTPUT "-o "
#	endif

#	ifndef BT_STDOUT
#		define BT_STDOUT stdout
#	endif

#	ifndef BT_STDERR
#		define BT_STDERR stderr
#	endif

#	ifndef BT_STAT
#		if defined(_MSC_VER)
#			define BT_STAT _stat
#		else
#			define BT_STAT stat
#		endif
#	endif

#	ifndef BT_ERRNO
#		define BT_ERRNO errno
#	endif

#	ifndef BT_ENOENT
#		define BT_ENOENT ENOENT
#	endif

#	ifndef BT_STRERROR
#		define BT_STRERROR strerror
#	endif

#	ifndef BT_ST_MTIME
#		define BT_ST_MTIME st_mtime
#	endif

#	ifndef BT_TIME_T
#		define BT_TIME_T time_t
#	endif

#	ifndef BT_SYSTEM
#		define BT_SYSTEM system
#	endif

#	ifndef BT_EXECV
#		if defined(_MSC_VER)
#			define BT_EXECV(path, argv) _execv(path, (const char* const*)(argv))
#		else
#			define BT_EXECV execv
#		endif
#	endif

#	ifndef BT_SYSTEM_EXIT_CODE
#		if defined(_WIN32)
#			define BT_SYSTEM_EXIT_CODE(status) (status)
#		else
#			define BT_SYSTEM_EXIT_CODE(status) \
				(WIFEXITED(status) ? WEXITSTATUS(status) : BT_EXIT_OSERR)
#		endif
#	endif

// clang-format off
#define BT_EXIT_OK           0
#define BT_EXIT_USAGE        64   /* command line usage error */
#define BT_EXIT_NOINPUT      66   /* cannot open input */
#define BT_EXIT_SOFTWARE     70   /* internal software error */
#define BT_EXIT_OSERR        71   /* system error (e.g., can't fork) */
#define BT_EXIT_IOERR        74   /* input/output error */
#define BT_EXIT_CONFIG       78   /* configuration error */
// clang-format on

#	ifndef BT_FPRINTF
#		define BT_FPRINTF fprintf
#	endif

#	ifndef BT_VSNPRINTF
#		define BT_VSNPRINTF vsnprintf
#	endif

#	ifndef BT_FFLUSH
#		define BT_FFLUSH fflush
#	endif

#	ifndef BT_EXIT
#		define BT_EXIT exit
#	endif

/// BT_HALT(status, format, ...)
#	define BT_HALT(status, ...)            \
		do                                    \
		{                                     \
			BT_FPRINTF(BT_STDERR, __VA_ARGS__); \
			BT_FPRINTF(BT_STDERR, "\n");        \
			BT_EXIT(status);                    \
		} while (0)

/// BT_ASSERT(status, cond, format, ...)
#	define BT_ASSERT(status, cond, ...) \
		do                                 \
		{                                  \
			if (!(cond))                     \
			{                                \
				BT_HALT(status, __VA_ARGS__);  \
			}                                \
		} while (0)

#	define BT_COUNTOF(x) (sizeof(x) / sizeof(*(x)))

/// BT_PARAM_STR_ARRAY(input, ...)
#	define BT_PARAM_STR_ARRAY(...)                     \
		BT_COUNTOF(((const char* const[]){__VA_ARGS__})), \
				((const char* const[]){__VA_ARGS__})

BT_DEF bool bt__needs_recompile(bt_string file,
																const int line,
																bt_string func,
																bt_string output,
																const size_t inputs_count,
																const char* const inputs[])
{
	struct BT_STAT st = {0};

	if (BT_STAT(output, &st) < 0)
	{
		if (BT_ERRNO == BT_ENOENT)
		{
			// theres no output
			return true;
		}

		BT_HALT(BT_EXIT_IOERR, "%s:%d: %s: could not stat(%s): %s!", file, line,
						func, output, BT_STRERROR(BT_ERRNO));
	}

	BT_TIME_T output_time = st.BT_ST_MTIME;

	for (size_t i = 0; i < inputs_count; ++i)
	{
		if (BT_STAT(inputs[i], &st) < 0)
		{
			BT_HALT(BT_EXIT_NOINPUT, "%s:%d: %s: could not stat(%s): %s!", file, line,
							func, inputs[i], BT_STRERROR(BT_ERRNO));
		}

		BT_TIME_T input_time = st.BT_ST_MTIME;

		if (input_time > output_time)
		{
			// a input is newer than the output
			return true;
		}
	}

	return false;
}

BT_DEF int bt_system(bt_string cmd)
{
	BT_FPRINTF(BT_STDOUT, " %s\n", cmd);
	BT_FFLUSH(BT_STDOUT);
	return BT_SYSTEM(cmd);
}

/// halts if vsnprintf() fails or BT_BUFSIZE is too small.
BT_DEF void bt__xvsnprintf(char* cmd,
													 bt_string file,
													 const int line,
													 bt_string func,
													 bt_string fmt,
													 va_list args)
{
	int needed = BT_VSNPRINTF(cmd, BT_BUFSIZE, fmt, args);

	if (needed < 0)
	{
		BT_HALT(BT_EXIT_SOFTWARE, "%s:%d: %s: could not format '%s'!", file, line,
						func, fmt);
	}
	else if ((size_t)needed >= BT_BUFSIZE)
	{
		BT_HALT(
				BT_EXIT_CONFIG,
				"%s:%d: %s: '%s...' needs %lu bytes but BT_BUFSIZE is %lu, increase BT_BUFSIZE!",
				file, line, func, cmd, (unsigned long)needed + 1,
				(unsigned long)BT_BUFSIZE);
	}
}

BT_DEF int bt__systemf(bt_string file,
											 const int line,
											 bt_string func,
											 bt_string fmt,
											 ...)
{
	char cmd[BT_BUFSIZE];
	va_list args;
	va_start(args, fmt);
	bt__xvsnprintf(cmd, file, line, func, fmt, args);
	va_end(args);
	return bt_system(cmd);
}

BT_DEF void bt__xsystem(bt_string file,
												const int line,
												bt_string func,
												bt_string cmd)
{
	int status = bt_system(cmd);

	// https://pubs.opengroup.org/onlinepubs/9799919799/
	if (status == -1)
	{
		BT_HALT(BT_EXIT_OSERR, "%s:%d: %s: failed to run command '%s': %s", file,
						line, func, cmd, BT_STRERROR(BT_ERRNO));
	}
	else if (status != 0)
	{
		BT_HALT(BT_SYSTEM_EXIT_CODE(status), "%s:%d: %s: command '%s' failed", file,
						line, func, cmd);
	}
}

BT_DEF void bt__xsystemf(bt_string file,
												 const int line,
												 bt_string func,
												 bt_string fmt,
												 ...)
{
	char cmd[BT_BUFSIZE];
	va_list args;
	va_start(args, fmt);
	bt__xvsnprintf(cmd, file, line, func, fmt, args);
	va_end(args);
	bt__xsystem(file, line, func, cmd);
}

/// inputs must be terminated by a null pointer.
BT_DEF void bt__rebuild_urself(bt_string file,
															 const int line,
															 bt_string func,
															 char** argv,
															 const char* const inputs[])
{
	size_t inputs_count = 0;

	while (inputs[inputs_count])
	{
		++inputs_count;
	}

	if (!bt__needs_recompile(file, line, func, argv[0], 2,
													 (const char* const[]){__FILE__, file}) &&
			!bt__needs_recompile(file, line, func, argv[0], inputs_count, inputs))
	{
		return;
	}

	bt__xsystemf(file, line, func,
							 BT_CC " " BT_CFLAGS " " BT_CWARNINGS " " BT_CDEBUG
										 " " BT__COUTPUT "%s %s",
							 argv[0], file);
	BT_EXECV(argv[0], argv);
	BT_HALT(BT_EXIT_OSERR, "%s:%d: %s: failed to run the rebuilt executable: %s",
					file, line, func, BT_STRERROR(BT_ERRNO));
}
#endif	// BT_IMPLEMENTATION
// Licensed under the LGPL3 or later versions of the LGPL license.
// See the LICENSE file in the project root for more information.

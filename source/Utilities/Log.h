#ifndef UTILITIES_LOG_H
#define UTILITIES_LOG_H

#include <Includes/Types.h>

#include <cstdio>

namespace hsl {

typedef void (*LogCallback)(int level, const char* text);
typedef void (*LogSimpleCallback)(const char* text);

class Log {
private:
	static FILE* File;
	static bool Initialized;
	static char* Buffer;
	static size_t BufferSize;

	static LogCallback Callback;
	static LogSimpleCallback SimpleCallback;

	static bool ResizeBuffer(int written_chars);

	static void HandleCallback(int sev, const char* text);

public:
	enum LogLevels {
		LOG_VERBOSE = -1,
		LOG_INFO = 0,
		LOG_WARN = 1,
		LOG_ERROR = 2,
		LOG_IMPORTANT = 3,
		LOG_FATAL = 4,
		LOG_API = 5,
	};
	static int LogLevel;
	static bool WriteToFile;

	static void Init();
	static void OpenFile(const char* filename);
	static void Close();
	static bool IsLoggingToFile();
	static void SetLogLevel(int sev);
	static void SetCallback(LogCallback callback);
	static void SetSimpleCallback(LogSimpleCallback callback); // If set, used by PrintSimple instead of the log callback
	static void Print(int sev, const char* format, ...);
	static void PrintSimple(const char* format, ...);
	static void Write(const char* format, ...);
};

}

#endif /* UTILITIES_LOG_H */

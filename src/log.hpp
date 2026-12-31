#pragma once

#define  _LOG_CLR_RESET         "\033[0m"
#define  _LOG_CLR_BLACK         "\033[30m"
#define  _LOG_CLR_RED           "\033[31m"
#define  _LOG_CLR_GREEN         "\033[32m"
#define  _LOG_CLR_YELLOW        "\033[33m"
#define  _LOG_CLR_BLUE          "\033[34m"
#define  _LOG_CLR_MAGENTA       "\033[35m"
#define  _LOG_CLR_CYAN          "\033[36m"
#define  _LOG_CLR_LIGHT_GRAY    "\033[37m"
#define  _LOG_CLR_DEFAULT       "\033[39m"
#define  _LOG_CLR_DARK_GRAY     "\033[90m"
#define  _LOG_CLR_LIGHT_RED     "\033[91m"
#define  _LOG_CLR_LIGHT_GREEN   "\033[92m"
#define  _LOG_CLR_LIGHT_YELLOW  "\033[93m"
#define  _LOG_CLR_LIGHT_BLUE    "\033[94m"
#define  _LOG_CLR_LIGHT_MAGENTA "\033[95m"
#define  _LOG_CLR_LIGHT_CYAN    "\033[96m"
#define  _LOG_CLR_WHITE         "\033[97m"

#define LOG_ERROR(msg)                                                         \
  do {                                                                         \
    fprintf(                                                              \
      stderr,                                                                  \
      _LOG_CLR_LIGHT_RED "[LOG_ERROR]" _LOG_CLR_RESET                          \
                         " Error in [%s:%d (%s)]: \n\nMessage: %s\n",          \
      __FILE__,                                                                \
      __LINE__,                                                                \
      __func__,                                                                \
      msg);                                                                    \
    exit(EXIT_FAILURE);                                                        \
  } while (0)

#define LOG_ERRORf(fmt, ...)                                                   \
  do {                                                                         \
    fprintf(                                                                   \
      stderr,                                                                  \
      _LOG_CLR_LIGHT_RED "[LOG_ERROR]" _LOG_CLR_RESET                          \
                         " Error in [%s:%d (%s)]: \n\nMessage: " fmt "\n",     \
      __FILE__,                                                                \
      __LINE__,                                                                \
      __func__,                                                                \
      __VA_ARGS__);                                                            \
    exit(EXIT_FAILURE);                                                        \
  } while (0)

#define _LOG_PRINT(clr, tag, msg) \
  fprintf(stderr, clr "[%s]" _LOG_CLR_RESET " %s\n", tag, msg);

#define _LOG_PRINTf(clr, tag, fmt, ...) \
  fprintf(stderr, clr "[%s]" _LOG_CLR_RESET " " fmt "\n", tag, __VA_ARGS__);

#define _LOG_CLR_PRINT_ALL(tag, msg)                 \
  do {                                               \
    _LOG_PRINT(_LOG_CLR_RESET,         tag, msg)     \
    _LOG_PRINT(_LOG_CLR_BLACK,         tag, msg)     \
    _LOG_PRINT(_LOG_CLR_RED,           tag, msg)     \
    _LOG_PRINT(_LOG_CLR_GREEN,         tag, msg)     \
    _LOG_PRINT(_LOG_CLR_YELLOW,        tag, msg)     \
    _LOG_PRINT(_LOG_CLR_BLUE,          tag, msg)     \
    _LOG_PRINT(_LOG_CLR_MAGENTA,       tag, msg)     \
    _LOG_PRINT(_LOG_CLR_CYAN,          tag, msg)     \
    _LOG_PRINT(_LOG_CLR_LIGHT_GRAY,    tag, msg)     \
    _LOG_PRINT(_LOG_CLR_DEFAULT,       tag, msg)     \
    _LOG_PRINT(_LOG_CLR_DARK_GRAY,     tag, msg)     \
    _LOG_PRINT(_LOG_CLR_LIGHT_RED,     tag, msg)     \
    _LOG_PRINT(_LOG_CLR_LIGHT_GREEN,   tag, msg)     \
    _LOG_PRINT(_LOG_CLR_LIGHT_YELLOW,  tag, msg)     \
    _LOG_PRINT(_LOG_CLR_LIGHT_BLUE,    tag, msg)     \
    _LOG_PRINT(_LOG_CLR_LIGHT_MAGENTA, tag, msg)     \
    _LOG_PRINT(_LOG_CLR_LIGHT_CYAN,    tag, msg)     \
    _LOG_PRINT(_LOG_CLR_WHITE,         tag, msg)     \
  } while (0)

#define LOG_INFO(msg) _LOG_PRINT(_LOG_CLR_WHITE, "INFO", msg)
#define LOG_INFOf(fmt, ...) _LOG_PRINTf(_LOG_CLR_WHITE, "INFO", fmt, __VA_ARGS__)

#define LOG_WARNING(msg) _LOG_PRINT(_LOG_CLR_LIGHT_YELLOW, "WARNING", msg)
#define LOG_WARNINGf(fmt, ...) _LOG_PRINTf(_LOG_CLR_LIGHT_YELLOW, "WARNING", fmt, __VA_ARGS__)

#define _LOG_FLUSH(msg) do { if (0) { puts(msg); } } while (0)
#define _LOG_FLUSHf(fmt, ...) do { if (0) { printf(fmt, __VA_ARGS__);} } while (0)

#ifdef NDEBUG

#define LOG_DEBUG(msg) _LOG_FLUSH(msg)
#define LOG_DEBUGf(fmt, ...) _LOG_FLUSHf(fmt, __VA_ARGS__)

#define LOG_DEBUG_VERBOSE(msg) _LOG_FLUSH(msg)
#define LOG_DEBUGf_VERBOSE(fmt, ...) _LOG_FLUSHf(fmt, __VA_ARGS__)

#else

#define LOG_DEBUG(msg) _LOG_PRINT(_LOG_CLR_LIGHT_CYAN, "DEGUG", msg)
#define LOG_DEBUGf(fmt, ...) _LOG_PRINTf(_LOG_CLR_LIGHT_CYAN, "DEBUG", fmt, __VA_ARGS__)

#endif

#if !defined (NDEBUG) && defined(LOG_ENABLE_DEBUG_VERBOSE)

#define LOG_DEBUG_VERBOSE(msg) _LOG_PRINT(_LOG_CLR_GRAY, "DEGUG VERBOSE", msg)
#define LOG_DEBUGf_VERBOSE(fmt, ...) _LOG_PRINTf(_LOG_CLR_GRAY, "DEBUG VERBOSE", fmt, __VA_ARGS__)

#else

#define LOG_DEBUG_VERBOSE(msg) _LOG_FLUSH(msg)
#define LOG_DEBUGf_VERBOSE(fmt, ...) _LOG_FLUSHf(fmt, __VA_ARGS__)

#endif


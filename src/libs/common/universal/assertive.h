#ifndef ASSERTIVE_H
#define ASSERTIVE_H

#ifdef __cplusplus
extern "C" {
#endif
void MyAssertHandler(const char *filename, int line, int type, const char *fmt, ...);
extern int alwaysfails;
#ifdef __cplusplus
}
#endif

#undef assert
#ifdef NDEBUG
#define assert(expr) ((void)0)
#define vassert(expr, fmt, ...) ((void)0)
#define assertFail(msg) ((void)0)
#else
#define assert(expr) if (expr) {} else MyAssertHandler(__FILE__, __LINE__, 0, "%s", #expr)
#define vassert(expr, fmt, ...) if (expr) {} else MyAssertHandler(__FILE__, __LINE__, 0, "%s\n\t" fmt, #expr, __VA_ARGS__)
#define assertFail(msg) if (alwaysfails) {} else MyAssertHandler(__FILE__, __LINE__, 0, msg)
#endif

#endif

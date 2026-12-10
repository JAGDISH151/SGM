/* Hides terminal prompts (text ending in ": ") so the web page shows only results. */
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
static int web_printf(const char *f, ...) {
    size_t n = strlen(f);
    if (n > 1 && !strcmp(f + n - 2, ": ")) return 0;
    va_list a; va_start(a, f); int r = vprintf(f, a); va_end(a); return r;
}
#define printf web_printf

/**
 * Minimal CS50 Library - M2 Compatible
 * Based on CS50 original, optimized for MacBook Air M2
 */

#define _GNU_SOURCE
#include <ctype.h>
#include <errno.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cs50_simple.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wformat-security"

// Simple string storage for memory management
static size_t allocations = 0;
static string *strings = NULL;

string get_string_internal(va_list *args, const char *format, ...)
{
    if (allocations >= SIZE_MAX / sizeof(string))
        return NULL;

    string buffer = NULL;
    size_t capacity = 0;
    size_t size = 0;
    int c;

    // Prompt user
    if (format != NULL) {
        va_list ap;
        if (args == NULL) {
            va_start(ap, format);
        } else {
            va_copy(ap, *args);
        }
        vprintf(format, ap);
        va_end(ap);
    }

    // Read input
    while ((c = fgetc(stdin)) != '\r' && c != '\n' && c != EOF) {
        if (size + 1 > capacity) {
            if (capacity < SIZE_MAX) {
                capacity = capacity == 0 ? 16 : capacity * 2;
            } else {
                free(buffer);
                return NULL;
            }
            
            string temp = realloc(buffer, capacity);
            if (temp == NULL) {
                free(buffer);
                return NULL;
            }
            buffer = temp;
        }
        buffer[size++] = c;
    }

    if (size == 0 && c == EOF)
        return NULL;

    if (size == SIZE_MAX) {
        free(buffer);
        return NULL;
    }

    if (c == '\r' && (c = fgetc(stdin)) != '\n') {
        if (c != EOF && ungetc(c, stdin) == EOF) {
            free(buffer);
            return NULL;
        }
    }

    string s = realloc(buffer, size + 1);
    if (s == NULL) {
        free(buffer);
        return NULL;
    }
    s[size] = '\0';

    string *tmp = realloc(strings, sizeof(string) * (allocations + 1));
    if (tmp == NULL) {
        free(s);
        return NULL;
    }
    strings = tmp;
    strings[allocations] = s;
    allocations++;

    return s;
}

char get_char(const char *format, ...)
{
    va_list ap;
    va_start(ap, format);
    
    while (true) {
        string line = get_string_internal(&ap, format);
        if (line == NULL) {
            va_end(ap);
            return CHAR_MAX;
        }
        
        char c, d;
        if (sscanf(line, "%c%c", &c, &d) == 1) {
            va_end(ap);
            return c;
        }
    }
}

double get_double(const char *format, ...)
{
    va_list ap;
    va_start(ap, format);

    while (true) {
        string line = get_string_internal(&ap, format);
        if (line == NULL) {
            va_end(ap);
            return DBL_MAX;
        }
        
        if (strlen(line) > 0 && !isspace((unsigned char)line[0])) {
            char *tail;
            errno = 0;
            double d = strtod(line, &tail);
            if (errno == 0 && *tail == '\0' && isfinite(d) != 0 && d < DBL_MAX) {
                if (strcspn(line, "XxEePp") == strlen(line)) {
                    va_end(ap);
                    return d;
                }
            }
        }
    }
}

float get_float(const char *format, ...)
{
    va_list ap;
    va_start(ap, format);

    while (true) {
        string line = get_string_internal(&ap, format);
        if (line == NULL) {
            va_end(ap);
            return FLT_MAX;
        }
        
        if (strlen(line) > 0 && !isspace((unsigned char)line[0])) {
            char *tail;
            errno = 0;
            float f = strtof(line, &tail);
            if (errno == 0 && *tail == '\0' && isfinite(f) != 0 && f < FLT_MAX) {
                if (strcspn(line, "XxEePp") == strlen(line)) {
                    va_end(ap);
                    return f;
                }
            }
        }
    }
}

int get_int(const char *format, ...)
{
    va_list ap;
    va_start(ap, format);

    while (true) {
        string line = get_string_internal(&ap, format);
        if (line == NULL) {
            va_end(ap);
            return INT_MAX;
        }
        
        if (strlen(line) > 0 && !isspace((unsigned char)line[0])) {
            char *tail;
            errno = 0;
            long n = strtol(line, &tail, 10);
            if (errno == 0 && *tail == '\0' && n >= INT_MIN && n < INT_MAX) {
                va_end(ap);
                return (int)n;
            }
        }
    }
}

long get_long(const char *format, ...)
{
    va_list ap;
    va_start(ap, format);

    while (true) {
        string line = get_string_internal(&ap, format);
        if (line == NULL) {
            va_end(ap);
            return LONG_MAX;
        }
        
        if (strlen(line) > 0 && !isspace((unsigned char)line[0])) {
            char *tail;
            errno = 0;
            long n = strtol(line, &tail, 10);
            if (errno == 0 && *tail == '\0' && n < LONG_MAX) {
                va_end(ap);
                return n;
            }
        }
    }
}

long long get_long_long(const char *format, ...)
{
    va_list ap;
    va_start(ap, format);

    while (true) {
        string line = get_string_internal(&ap, format);
        if (line == NULL) {
            va_end(ap);
            return LLONG_MAX;
        }
        
        if (strlen(line) > 0 && !isspace((unsigned char)line[0])) {
            char *tail;
            errno = 0;
            long long n = strtoll(line, &tail, 10);
            if (errno == 0 && *tail == '\0' && n < LLONG_MAX) {
                va_end(ap);
                return n;
            }
        }
    }
}

static void teardown(void)
{
    if (strings != NULL) {
        for (size_t i = 0; i < allocations; i++) {
            free(strings[i]);
        }
        free(strings);
    }
}

#define INITIALIZER(FUNC) \
    static void FUNC(void) __attribute__((constructor)); \
    static void FUNC(void)

INITIALIZER(setup)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    atexit(teardown);
}

#pragma GCC diagnostic pop

// Public API wrapper
string get_string(const char *format, ...)
{
    va_list ap;
    va_start(ap, format);
    string result = get_string_internal(&ap, format);
    va_end(ap);
    return result;
}

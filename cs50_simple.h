/**
 * Simple CS50 Header - M2 Compatible
 * Minimal version with just what you need
 */

#ifndef CS50_H
#define CS50_H

#include <stddef.h>

typedef char *string;

// Simple function declarations - will be implemented in cs50.c
string get_string(const char *format, ...);
char get_char(const char *format, ...);
int get_int(const char *format, ...);
double get_double(const char *format, ...);
float get_float(const char *format, ...);
long get_long(const char *format, ...);

#endif


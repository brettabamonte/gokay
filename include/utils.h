#ifndef _UTILS_H
#define _UTILS_H 1

#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#if defined (_WIN32) || defined(_WIN64)
    #include <Windows.h>
    #include <winbase.h>
    #define WIN 1
#else
    #include <unistd.h>
    #define POSIX 1
#endif


int utils_build_path_relative(char *dst, char *src, size_t src_size);

#endif

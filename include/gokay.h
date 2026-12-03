#ifndef _GOKAY_H
#define _GOKAY_H

#include "types.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32) || defined(_WIN64)
    #include <io.h>
#else
    #include <unistd.h>
#endif

#if defined(_WIN32) || defined(_WIN64)
    #define COMPILER_INTRINSIC __declspec(noreturn)
#else
    #define COMPILER_INTRINSIC __attribute__((noreturn))
#endif

#define VERSION_STRING "0.0.1"

#endif

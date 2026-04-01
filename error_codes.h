#ifndef __ERROR_CODES_H__
#define __ERROR_CODES_H__

#include <stdint.h>

typedef int8_t ret_t;

enum {
    RET_OK = 0,
    RET_INVALID,
    RET_TIMEDOUT
};

#ifdef DEBUG
#define CHECK_RET(x) do { \
    ret_t r = (x); \
    if (r != RET_OK) { \
        __BKPT(0); \
        return r; \
    } \
} while(0);
#else
#define CHECK_RET(x) do { \
    ret_t r = (x); \
    if (r != RET_OK) return r; \
} while(0);
#endif // DEBUG

#endif //__ERROR_CODES_H__

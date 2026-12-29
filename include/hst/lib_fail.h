/* How the library's containers stop the program: a message on the error stream, then abort. C++ only.
   The sources of hstp_trans_main.prx define HST_SHARING_MAIN: abort has another address there. */
#ifndef HST_LIB_FAIL_H
#define HST_LIB_FAIL_H

#include "hst/vec_reserve.h"

#ifdef HST_SHARING_MAIN
#define LibAbort FUN_0000d530
#else
#define LibAbort FUN_0000d518
#endif

extern "C" {
int FUN_0000f3e8(void *stream, const char *format, ...); /* fprintf */
void LibAbort(void);
void FUN_00000a00(void *p);                              /* operator delete */
}

static inline void LibFail(const char *message)
{
    FUN_0000f3e8(FUN_0000fe3c()->err, message);
    LibAbort();
}

#endif

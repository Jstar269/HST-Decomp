/* HSTMATCH module=EBOOT.BIN start=0x0001cad0 end=0x0001cb88 symbol=FUN_0001cad0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p2, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/loader_obj.h"

typedef char *va_list;
#define msl_va_start(ap, parm) \
    do { \
        int __n = __builtin_args_info(2); \
        (ap) = (char *)__builtin_next_arg(parm) - (__n >= 8 ? 0 : (8 - __n) * 4); \
    } while (0)

extern int DAT_003417a4;
extern char DAT_002cfc84[];
extern "C" int FUN_0001aca4(char *, const char *, va_list);
extern "C" int FUN_000143b0(char *, const char *, int);
extern "C" char *FUN_00014788(char *, const char *);
extern "C" unsigned char FUN_0001c858(LoaderObj *, char *);

extern "C" unsigned char FUN_0001cad0(LoaderObj *self, int flag, const char *fmt, ...)
{
    char buf[128];
    va_list ap;
    msl_va_start(ap, fmt);
    FUN_0001aca4(buf, fmt, ap);
    if (flag != 0) {
        char tmp[16];
        FUN_000143b0(tmp, DAT_002cfc84, DAT_003417a4);
        FUN_00014788(buf, tmp);
        self->unk100c = 1;
    }
    return FUN_0001c858(self, buf);
}

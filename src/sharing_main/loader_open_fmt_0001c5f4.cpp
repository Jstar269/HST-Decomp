/* HSTMATCH module=hstp_trans_main.prx start=0x0001c5f4 end=0x0001c66c symbol=FUN_0001c5f4 lang=c++ */
/* Clone of src/eboot/loader_open_fmt_0001ca58.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p2, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/loader_obj.h"

typedef char *va_list;
#define msl_va_start(ap, parm) \
    do { \
        int __n = __builtin_args_info(2); \
        (ap) = (char *)__builtin_next_arg(parm) - (__n >= 8 ? 0 : (8 - __n) * 4); \
    } while (0)

extern "C" int FUN_0001aca4(char *, const char *, va_list);
extern "C" unsigned char FUN_0001c388(LoaderObj *, char *);

extern "C" unsigned char FUN_0001c5f4(LoaderObj *self, const char *fmt, ...)
{
    char buf[128];
    va_list ap;
    msl_va_start(ap, fmt);
    FUN_0001aca4(buf, fmt, ap);
    self->unk100c = 0;
    return FUN_0001c388(self, buf);
}

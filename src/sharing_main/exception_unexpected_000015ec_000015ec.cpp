/* HSTMATCH module=hstp_trans_main.prx start=0x000015ec end=0x000017b0 symbol=FUN_000015ec lang=c++ data=0x003741a0 */
/* Reconstruction by an AI agent (tool not recorded): port of exception_unexpected_000015ec.cpp from the other module, addresses taken from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the readers of a type list are in the shared header; exact match verified; names and types await human review. Part of CodeWarrior's C++ runtime (0x6e8 to 0x3000 of both game modules). MATCH-PENDING matching idiom: the double negation of IsOtherType (the plain test gives other code). */

/* Exception runtime: a function let an exception out that its specification does not allow. Runs the installed handler;
   what the handler throws goes on when the specification allows it, std::bad_exception goes out in its place when the
   specification allows that one, and else the program ends. */
#include "hst/eh_runtime.h"

extern "C" {
unsigned char *FUN_000010dc(unsigned char *p, unsigned *out);   /* unsigned number of 1 to 4 bytes */
unsigned char *FUN_00001040(unsigned char *p, unsigned *out);   /* the other kind of number, the same length */
void FUN_00000e9c();                                            /* the installed handler */
void FUN_00000ec0();                                            /* terminate */
}

namespace std {
class exception {
public:
    exception() {}
    virtual ~exception();
    virtual const char *what() const;
};
class bad_exception : public exception {
public:
    bad_exception() {}
    virtual ~bad_exception();
    virtual const char *what() const;
};
}

extern "C" void FUN_000015ec(UnexpectedRecord *record)
{
#pragma exception_magic     /* declares __exception_magic, the record of the exception being handled */
    Specification spec;
    unsigned char *action = record->action;
    try {
        FUN_00000e9c();
    } catch (...) {
        unsigned char *p = FUN_00001040(action + 1, &spec.count);
        p = FUN_00001040(p, &spec.offset);
        spec.types = FUN_000010dc(p, &spec.target);
        if (IsAllowed(&spec, ((CatchRecord *)&__exception_magic)->type))
            throw;
        if (IsAllowed(&spec, "!std::bad_exception!!"))
            throw std::bad_exception();
    }
    FUN_00000ec0();
}

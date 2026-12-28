/* HSTMATCH module=hstp_trans_main.prx start=0x00001314 end=0x000015ec symbol=FUN_00001314 lang=c++ rodata=0x002c8e8c */
/* Reconstruction by an AI agent: port of exception_find_handler_00001314.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. Part of CodeWarrior's C++ runtime (0x6e8 to 0x3000 of both game modules). */
/* Exception runtime: steps a copy of the unwind state from action to action until a catch block takes the thrown type,
   and returns that action. An exception specification that does not allow the type is entered at once. */
#include "hst/eh_runtime.h"

enum { ACTION_CATCH_BLOCK = 12, ACTION_SPECIFICATION = 15 };
#define ACTION_KIND 0x1f

extern "C" {
unsigned char *FUN_000010dc(unsigned char *p, unsigned *out);   /* unsigned number of 1 to 4 bytes */
unsigned char *FUN_00001040(unsigned char *p, unsigned *out);   /* the other kind of number, the same length */
int FUN_00000c7c(const char *thrown, const char *caught, int *offset);  /* may the type be caught as the other */
void FUN_00000ec0();                                            /* terminate */
void FUN_00001960(ThrowContext *context, ActionInfo *info, unsigned char *stop);    /* run the actions up to stop */
unsigned char FUN_00002110(ActionIterator *it);                 /* next action */
void FUN_000025a8(ThrowContext *context, ActionInfo *info, unsigned address);   /* go on at an address */
}

struct CatchBlock {
    char *type;
    unsigned offset;
    unsigned target;
};

/* An address that is stored without alignment. */
static inline unsigned ReadAddress(const unsigned char *p)
{
    return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
}

static inline bool IsOtherType(const char *type, const char *const *caught, int *offset)
{
    return !(FUN_00000c7c(type, *caught, offset) != 0);
}

static inline bool IsAllowed(const Specification *spec, const char *type)
{
    unsigned char *p = spec->types;
    for (unsigned i = 0; i < spec->count; i++) {
        const char *allowed = (const char *)ReadAddress(p);
        int offset;
        if (!IsOtherType(type, &allowed, &offset))
            return true;
        p += 4;
    }
    return false;
}

extern "C" unsigned char *FUN_00001314(ThrowContext *context, ActionInfo *info, int *offset)
{
    ActionIterator it;

    it.info = *info;
    it.context = *context;

    unsigned char kind = it.info.action != 0 ? *it.info.action & ACTION_KIND : 0;
    for (;;) {
        switch (kind) {
        case ACTION_CATCH_BLOCK: {
            CatchBlock block;
            unsigned address = ReadAddress(it.info.action + 1);
            unsigned char *p = it.info.action + 5;
            block.type = (char *)address;
            block.type = address != 0 ? (char *)address : 0;
            p = FUN_00001040(p, &block.offset);
            FUN_000010dc(p, &block.target);
            if (!FUN_00000c7c(context->type, block.type, offset))
                break;
            goto found;
        }
        case ACTION_SPECIFICATION: {
            Specification spec;
            unsigned char *p = FUN_00001040(it.info.action + 1, &spec.count);
            p = FUN_00001040(p, &spec.offset);
            spec.types = FUN_000010dc(p, &spec.target);
            if (!IsAllowed(&spec, context->type)) {
                unsigned char *action = it.info.action;
                FUN_00001960(context, info, action);
                UnexpectedRecord *record = (UnexpectedRecord *)(context->fp + spec.target);
                record->caught.object = context->object;
                record->caught.type = context->type;
                record->caught.dtor = context->dtor;
                record->action = action;
                FUN_000025a8(context, info, info->start + spec.offset);
            }
            break;
        }
        default:
            FUN_00000ec0();
            goto found;
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
            break;
        }

        kind = FUN_00002110(&it);
    }
found:
    return it.info.action;
}

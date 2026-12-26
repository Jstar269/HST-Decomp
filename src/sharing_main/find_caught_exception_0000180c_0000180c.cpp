/* HSTMATCH module=hstp_trans_main.prx start=0x0000180c end=0x00001960 symbol=FUN_0000180c lang=c++ rodata=0x002c8ecc */
/* Clone of src/eboot/find_caught_exception_0000180c.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/eh_runtime.h"

/* For a rethrow: steps a copy of the unwind state to the enclosing active catch (action 13) and takes the thrown
   object and its type from that catch's record. */
extern "C" void FUN_00000ec0();
extern "C" unsigned char FUN_00002110(ActionIterator *it);
extern "C" unsigned char *FUN_000010dc(unsigned char *p, int *out);

extern "C" CatchRecord *FUN_0000180c(ThrowContext *context, ActionInfo *info)
{
    ActionIterator it;
    int offset;
    unsigned char kind;
    CatchRecord *record;

    it.info = *info;
    it.context = *context;

    kind = it.info.action != 0 ? *it.info.action & 0x1f : 0;
    for (;;) {
        switch (kind) {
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
        case 12:
        case 15:
            kind = FUN_00002110(&it);
            break;
        case 13:
            goto found;
        }
    }

found:
    FUN_000010dc(it.info.action + 1, &offset);
    record = (CatchRecord *)(it.context.fp + offset);
    context->type = record->type;
    context->object = record->object;
    context->dtor = 0;
    context->caught = record;
    return record;
}

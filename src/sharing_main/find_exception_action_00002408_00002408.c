/* HSTMATCH module=hstp_trans_main.prx start=0x00002408 end=0x0000259c symbol=FUN_00002408 lang=c99 */
/* Clone of src/eboot/find_exception_action_00002408.c (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/eh_runtime.h"

extern int FUN_000026d8(ActionInfo *info, unsigned int address);
extern char *FUN_00002688(char *frame);
extern char *FUN_00001040(char *p, int *out);

/* Finds the entry whose code range holds the address. */
static inline ExceptionEntry *FindEntry(ActionInfo *info, unsigned int address)
{
    int lo = 0;
    int hi = (int)(info->table_end - info->table_begin) / 12 - 1;

    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        ExceptionEntry *entry = (ExceptionEntry *)(info->table_begin + mid * 12);

        if (address < entry->start) {
            hi = mid - 1;
        } else if (address > entry->start + (entry->size & ~1u)) {
            lo = mid + 1;
        } else {
            return entry;
        }
    }
    return 0;
}

/* Looks up the frame record of the function that holds the address, and the action of the code range in it. */
void FUN_00002408(unsigned int address, ActionInfo *info)
{
    ExceptionEntry *entry;
    unsigned int code;
    unsigned int start;
    unsigned int offset;
    unsigned int range_end;
    int skip;
    int length;
    int action;
    char *p;

    info->frame = 0;
    info->action = 0;
    if (FUN_000026d8(info, address) == 0)
        return;
    code = address & ~1u;
    entry = FindEntry(info, code);
    if (entry != 0) {
        if (entry->size & 1)
            info->frame = (char *)&entry->frame;
        else
            info->frame = (char *)entry->frame;
        info->start = entry->start;
        start = entry->start;
        offset = code - start;
        p = FUN_00002688(info->frame);
        range_end = 0;
        do {
            p = FUN_00001040(p, &skip);
            if (skip == 0)
                return;
            p = FUN_00001040(p, &length);
            p = FUN_00001040(p, &action);
            range_end += skip;
            if (offset < range_end)
                return;
            range_end += length;
        } while (offset > range_end);
        info->action = (unsigned char *)(info->frame + action);
    }
}

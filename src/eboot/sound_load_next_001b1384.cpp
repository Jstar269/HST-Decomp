/* HSTMATCH module=EBOOT.BIN start=0x001b1384 end=0x001b150c symbol=FUN_001b1384 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */
#include "hst/slot_table.h"

#define LOAD_ENTRY_COUNT 113

/* One file of the sound load list. */
struct LoadEntry {
    int slot;           /* 0x00 */
    unsigned char court;  /* 0x04 the name holds the court number */
    unsigned char modes;  /* 0x05 mask of the modes that load it */
    signed char bank;     /* 0x06 bank object, negative for a slot object */
    char pad07;
    const char *name;   /* 0x08 */
};

struct LoadCursor {
    int index;
};

extern "C" {
extern LoadEntry DAT_002e8f3c[LOAD_ENTRY_COUNT];
void FUN_000143b0(char *, const char *, ...);
int FUN_00062b64(int, const char *, int);
}

/* Object of a slot; two slots have one of their own. */
static inline int SlotObject(SlotTable *self, int slot)
{
    int object;
    if (slot != 362) {
        if (slot != 347) {
            object = (int)self->slot[slot];
        } else {
            object = self->unk778[0];
        }
    } else {
        object = self->unk788;
    }
    return object;
}

/* Starts loading the next file of the list; returns its handle, or -1 when nothing is left. */
extern "C" int FUN_001b1384(SlotTable *self, LoadCursor *cursor)
{
    int handle = -1;
    if (cursor->index < 0 || (unsigned)cursor->index >= LOAD_ENTRY_COUNT) {
        return -1;
    }
    int mode = self->unk7dc ? 2 : 1;
    while (handle < 0 && (unsigned)cursor->index < LOAD_ENTRY_COUNT) {
        LoadEntry *entry = &DAT_002e8f3c[cursor->index];
        if (entry->modes & mode) {
            if (entry->court) {
                char name[32];
                FUN_000143b0(name, entry->name, self->unk7d8);
                handle = FUN_00062b64((int)self->slot[entry->slot], name, 0);
            } else if (entry->bank < 0) {
                int slot = entry->slot;
                int object = SlotObject(self, slot);
                if ((unsigned)(slot - 174) < 2 && self->unk7d8 != 11) {
                    cursor->index++;
                    continue;
                }
                if (object != 0) {
                    handle = FUN_00062b64(object, entry->name, 0);
                }
            } else {
                handle = FUN_00062b64(self->unk768[entry->bank], entry->name, 0);
            }
        }
        cursor->index++;
    }
    return handle;
}

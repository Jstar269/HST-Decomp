/* HSTMATCH module=hstp_trans_main.prx start=0x001bee24 end=0x001befdc symbol=FUN_001bee24 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
#include "hst/slot_table.h"

#define LOAD_ENTRY_COUNT 113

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
extern const char DAT_00390e3c[];
extern const char DAT_00391300[];
extern const char DAT_00390e78[];
void FUN_001bd5cc(const char *, ...);
extern LoadEntry DAT_0039086c[LOAD_ENTRY_COUNT];
void FUN_000143b0(char *, const char *, ...);
int FUN_00063a28(int, const char *, int);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_001bd5cc(DAT_00390e3c, txt, DAT_00390e78, line); for (;;) {} } } while (0)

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

extern "C" int FUN_001bee24(SlotTable *self, LoadCursor *cursor)
{
    HST_ASSERT(self->unk7d8 >= 0, DAT_00391300, 3272);
    int handle = -1;
    if (cursor->index < 0 || (unsigned)cursor->index >= LOAD_ENTRY_COUNT) {
        return -1;
    }
    int mode = self->unk7dc ? 2 : 1;
    while (handle < 0 && (unsigned)cursor->index < LOAD_ENTRY_COUNT) {
        LoadEntry *entry = &DAT_0039086c[cursor->index];
        if (entry->modes & mode) {
            if (entry->court) {
                char name[32];
                FUN_000143b0(name, entry->name, self->unk7d8);
                handle = FUN_00063a28((int)self->slot[entry->slot], name, 0);
            } else if (entry->bank < 0) {
                int slot = entry->slot;
                int object = SlotObject(self, slot);
                if ((unsigned)(slot - 174) < 2 && self->unk7d8 != 11) {
                    cursor->index++;
                    continue;
                }
                if (object != 0) {
                    handle = FUN_00063a28(object, entry->name, 0);
                }
            } else {
                handle = FUN_00063a28(self->unk768[entry->bank], entry->name, 0);
            }
        }
        cursor->index++;
    }
    return handle;
}

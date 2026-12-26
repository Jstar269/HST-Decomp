/* HSTMATCH module=EBOOT.BIN start=0x00102958 end=0x00102a88 symbol=FUN_00102958 lang=c++ */
/* Reconstruction by an AI agent: port of array_slot_add_00102824.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224s4, Claude Sonnet 5.6); exact match verified; names and types await human review. */
#include "hst/types.h"

enum { SLOT_COUNT = 50, NAME_SIZE = 65 };

struct SlotEntry {
    char pad00[0x59];
    char name[NAME_SIZE];
};

struct EntryList {
    int unk0;
    int *items;
    int count;
};

extern "C" int DAT_0033b394[SLOT_COUNT];
extern "C" u8 DAT_0033a6e0[SLOT_COUNT][NAME_SIZE];
extern "C" int DAT_0033b45c;
extern "C" u8 DAT_002d8a28;
extern "C" int FUN_00014a40(const char *);
extern "C" void FUN_000149a8(char *, const char *);
extern "C" void FUN_00014788(char *, const u8 *);
extern "C" int FUN_00014934(const char *, const u8 *);

extern "C" void FUN_00102958(EntryList *list)
{
    unsigned int i;
    char buf[NAME_SIZE * 4];
    SlotEntry **p;
    int more;

    p = (SlotEntry **)list->items;
    more = (p == (SlotEntry **)list->items + list->count) ^ 1;
    while (more) {
        const char *name = (*p)->name;
        if (DAT_0033b45c != 0) {
            if (FUN_00014a40(name) != 0) {
                FUN_000149a8(buf, name);
                FUN_00014788(buf, &DAT_002d8a28);
                for (i = 0; i < SLOT_COUNT; i++) {
                    if (FUN_00014934(buf, DAT_0033a6e0[i]) == 0) {
                        DAT_0033a6e0[i][0] = 0;
                        DAT_0033b394[i] = 0;
                        DAT_0033b45c = DAT_0033b45c - 1;
                        break;
                    }
                }
            }
        }
        p = p + 1;
        more = (p == (SlotEntry **)list->items + list->count) ^ 1;
    }
}

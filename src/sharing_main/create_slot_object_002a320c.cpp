/* HSTMATCH module=hstp_trans_main.prx start=0x002a320c end=0x002a32e8 symbol=FUN_002a320c lang=c++ */
/* Clone of src/eboot/create_slot_object_00291c00.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/material_set.h"

/* The table of names the function copies. */
struct NameTable {
    void *name[7];
};
extern const NameTable DAT_003a89c8;

extern "C" void *FUN_00000bcc(int);
extern "C" void *FUN_000518d4(void *);
extern "C" void FUN_00051ad8(void *, void *, int);
extern "C" void FUN_00051d38(float, void *);

/* Creates slot i of the set on first use; the new object gets the i-th entry of a 7-entry table. */
extern "C" void FUN_002a320c(MaterialSet *set, int i) {
    if (set->slot[i] != 0) return;
    NameTable names = DAT_003a89c8;
    void *p;
    p = FUN_00000bcc(0x48);
    if (p != 0) p = FUN_000518d4(p);
    set->slot[i] = p;
    FUN_00051ad8(p, names.name[i], 0);
    FUN_00051d38(203010.0f, set->slot[i]);
}

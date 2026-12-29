/* HSTMATCH module=EBOOT.BIN start=0x00291c00 end=0x00291cdc symbol=FUN_00291c00 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/material_set.h"

/* The table of names the function copies. */
struct NameTable {
    void *name[7];
};
extern const NameTable DAT_002ffabc;

extern "C" void *FUN_00000bcc(int);
extern "C" void *FUN_00050fc0(void *);
extern "C" void FUN_000511c4(void *, void *, int);
extern "C" void FUN_00051398(float, void *);

/* Creates slot i of the set on first use; the new object gets the i-th entry of a 7-entry table. */
extern "C" void FUN_00291c00(MaterialSet *set, int i) {
    if (set->slot[i] != 0) return;
    NameTable names = DAT_002ffabc;
    void *p;
    p = FUN_00000bcc(0x48);
    if (p != 0) p = FUN_00050fc0(p);
    set->slot[i] = p;
    FUN_000511c4(p, names.name[i], 0);
    FUN_00051398(203010.0f, set->slot[i]);
}

/* HSTMATCH module=EBOOT.BIN start=0x000c07b8 end=0x000c092c symbol=FUN_000c07b8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the shared DataPack header, SAFE_DELETE_ARRAY of hst/safe_delete.h for the blocks, the arrays destroyed through their classes; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the null tests of owned, data, table72c and table76c are written twice, before SAFE_DELETE_ARRAY and in it (retail has them; 4 words short with one test for each table). */
#pragma inline_depth(8)
#include "hst/types.h"
#include "hst/data_pack.h"
#include "hst/safe_delete.h"

extern "C" {
extern char DAT_00307408;
extern unsigned char DAT_00338acc;
void FUN_00000a00(void *);
void FUN_0001f0f0(void *, int);
void FUN_000c1aa0(void *, int);
}

inline DataEntryStore::~DataEntryStore() { FUN_000c1aa0(this, 0); }
inline PackItemStore::~PackItemStore() { FUN_000c1aa0(this, 0); }

/* Deleting destructor: free the payload of each entry (owned or data), the two work tables and both arrays. */
extern "C" DataPack *FUN_000c07b8(DataPack *self, short flags)
{
    if (self != 0) {
        self->vtable = &DAT_00307408;
        DAT_00338acc = 0;
        for (int i = 0; i < self->entries.size; i++) {
            if (self->entries[i].owned != 0) {
                SAFE_DELETE_ARRAY(self->entries[i].owned);
            } else if (self->entries[i].data != 0) {
                SAFE_DELETE_ARRAY(self->entries[i].data);
            }
        }
        if (self->table72c != 0) {
            SAFE_DELETE_ARRAY(self->table72c);
        }
        if (self->table76c != 0) {
            SAFE_DELETE_ARRAY(self->table76c);
        }
        self->items.~PackItemVec();
        self->entries.~DataEntryVec();
        FUN_0001f0f0(self, 0);
        if (flags > 0)
            FUN_00000a00(self);
    }
    return self;
}

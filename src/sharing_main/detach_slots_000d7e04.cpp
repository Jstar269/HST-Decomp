/* HSTMATCH module=hstp_trans_main.prx start=0x000d7e04 end=0x000d7f4c symbol=FUN_000d7e04 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/detach_slots_000d4140.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the locus of a player is released by an inline helper through a getter with an unsigned index, and deleted with the shared SafeDelete(), which has its own test; the strength reduction pragma is gone; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the null test of the locus is written twice, in Release() and in SafeDelete() (retail has both; 4 words short with one). */
#include "hst/safe_delete.h"

struct Locus {
    virtual ~Locus();
};

/* What one player has here; the locus is owned. */
struct Entry {
    int unk00[3];
    Locus *locus;           /* 0x0c */
};

struct Effect {
    char pad00[0x48];
    Entry *entries;         /* 0x48 one for each player */
    Entry *GetEntry(unsigned player) const { return &entries[player]; }
};

/* Releases the locus of one player. */
static inline void Release(Entry *entry)
{
    if (entry->locus != 0)
        SafeDelete(entry->locus);
}

/* Handles the message `mode`: the loci are released on 12, 14 and 22. */
extern "C" int FUN_000d7e04(Effect *self, int mode)
{
    switch (mode) {
    case 0:
        break;
    case 1:
        break;
    case 22:
    case 14:
        for (int i = 0; i < 4; i++)
            Release(self->GetEntry(i));
        break;
    case 8:
        break;
    case 9:
        break;
    case 10:
        break;
    case 11:
        break;
    case 12:
        for (int i = 0; i < 4; i++)
            Release(self->GetEntry(i));
        break;
    }
    return 0;
}

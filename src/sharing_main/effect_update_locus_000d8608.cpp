/* HSTMATCH module=hstp_trans_main.prx start=0x000d8608 end=0x000d887c symbol=FUN_000d8608 lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/effect_update_locus_000d4918.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): early continues, the entry through a getter with an unsigned index, the locus deleted with the shared SafeDelete(), which has its own test; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the last null test of the locus is written twice, before SafeDelete() and in it (retail has both; 2 words short with one). */
#include "hst/safe_delete.h"

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

struct Model;

struct Rec {
    char pad0[0x58];
    Model *model;
};

struct Player {
    char pad0[0x3c];
    int state;
    char pad40[0x5bc - 0x40];
    Rec *rec;
};

struct Game {
    char pad0[0x70];
    Player *players[4];
};

struct Locus {
    virtual ~Locus();
};

struct Ent {
    int bone[7];
    Locus *locus;
};

struct Effect {
    char pad0[0x48];
    Ent *ents;              /* one for each player */
    Ent *GetEnt(unsigned player) const { return &ents[player]; }
};

extern Game *DAT_003e19f0;

extern "C" {
void FUN_00055d60(Mat4 *out, Model *m, int bone);
void FUN_000ef83c(Locus *t, Vec4 *a, Vec4 *b, Vec4 *c, Vec4 *d, Vec4 *e, Vec4 *f, Vec4 *g);
int FUN_000b6770(Player *p);
void FUN_000d841c(Effect *self, int i);
}

static inline void Record(Ent *e, Model *m)
{
    Mat4 m0, m1, m2, m3, m4, m5, m6;
    FUN_00055d60(&m0, m, e->bone[0]);
    FUN_00055d60(&m1, m, e->bone[1]);
    FUN_00055d60(&m2, m, e->bone[2]);
    FUN_00055d60(&m3, m, e->bone[3]);
    FUN_00055d60(&m4, m, e->bone[4]);
    FUN_00055d60(&m5, m, e->bone[5]);
    FUN_00055d60(&m6, m, e->bone[6]);
    FUN_000ef83c(e->locus, &m0.r3, &m1.r3, &m2.r3, &m3.r3, &m4.r3, &m5.r3, &m6.r3);
}

/* One step: each player with a record gets a locus while FUN_000b6770 says so; state 6 ends it. */
extern "C" void FUN_000d8608(Effect *self)
{
    for (int i = 0; i < 4; i++) {
        Player *pl = DAT_003e19f0->players[i];
        if (pl == 0)
            continue;
        Rec *rec = pl->rec;
        if (rec == 0)
            continue;
        Ent *e = self->GetEnt(i);
        if (e->locus != 0) {
            Record(e, rec->model);
            if (FUN_000b6770(pl) == 0)
                SafeDelete(e->locus);
        } else if (FUN_000b6770(pl) != 0) {
            FUN_000d841c(self, i);
            if (e->locus != 0)
                Record(e, rec->model);
        }
        if (pl->state == 6 && e->locus != 0)
            SafeDelete(e->locus);
    }
}

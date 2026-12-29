/* HSTMATCH module=hstp_trans_main.prx start=0x0020a2e8 end=0x0020a440 symbol=__ct__10C_0020a2e8Fv lang=c++ */
/* Clone of src/eboot/usage_pane_ctor_001fbbd0.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor, whose `this` keeps the indexing; exact match verified; names and types await human review. */
#include "hst/layout_pane.h"

struct C_0020a2e8 : B_00102e38 {
    C_0020a2e8();
    virtual ~C_0020a2e8();

    Pane *layer[1];       /* 0x54 */
    Element *element[8];  /* 0x58 */
    Movie *movie;         /* 0x78 */
    bool visible;         /* 0x7c */
    bool closing;         /* 0x7d */
};

extern "C" {
extern char DAT_00396f04[]; /* "data/menu/tutorial/usage.lay" */
extern char DAT_00396f24[]; /* "data/menu/trial/trial_tutorial/usage" */
extern float DAT_00396df4;
extern const char *DAT_00396e44[1];
extern ElementDef DAT_00396ea4[8];
void FUN_00109a44(C_0020a2e8 *, const char *, int);
void FUN_00108e6c(float, C_0020a2e8 *);
Pane *FUN_00109304(C_0020a2e8 *, const char *, int);
Element *FUN_00108124(Pane *, const char *);
void FUN_0020a4d0(C_0020a2e8 *, int);
void *FUN_00000bcc(int);
Movie *FUN_000518d4(void *);
void FUN_00051ad8(Movie *, const char *, int);
void FUN_00051d38(float, Movie *);
}

static inline Movie *NewMovie()
{
    void *mem = FUN_00000bcc(72);
    Movie *movie = (Movie *)mem;
    if (mem != 0) {
        movie = FUN_000518d4(mem);
    }
    return movie;
}

/* Builds the tutorial usage pane and its picture. */
C_0020a2e8::C_0020a2e8()
{
    int i;
    movie = 0;
    FUN_00109a44(this, DAT_00396f04, 0);
    FUN_00108e6c(DAT_00396df4, this);
    for (i = 0; i < 1; i++) {
        (layer[i] = FUN_00109304(this, DAT_00396e44[i], 0))->SetPriority(-2);
    }
    for (i = 0; i < 8; i++) {
        Element *e = FUN_00108124(layer[DAT_00396ea4[i].layer], DAT_00396ea4[i].name);
        element[i] = e;
        if (e != 0) {
            DAT_00396ea4[i].frame = e->frame;
        }
    }
    FUN_0020a4d0(this, 0);
    movie = NewMovie();
    FUN_00051ad8(movie, DAT_00396f24, 0);
    FUN_00051d38(100.0f + DAT_00396df4, movie);
    visible = true;
    closing = false;
}

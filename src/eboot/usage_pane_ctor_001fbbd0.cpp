/* HSTMATCH module=EBOOT.BIN start=0x001fbbd0 end=0x001fbd28 symbol=__ct__10C_001fbbd0Fv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor, whose `this` keeps the indexing; exact match verified; names and types await human review. */
#include "hst/layout_pane.h"

struct C_001fbbd0 : B_00102e38 {
    C_001fbbd0();
    virtual ~C_001fbbd0();

    Pane *layer[1];       /* 0x54 */
    Element *element[8];  /* 0x58 */
    Movie *movie;         /* 0x78 */
    bool visible;         /* 0x7c */
    bool closing;         /* 0x7d */
};

extern "C" {
extern char DAT_002eeec8[]; /* "data/menu/tutorial/usage.lay" */
extern char DAT_002eeee8[]; /* "data/menu/trial/trial_tutorial/usage" */
extern float DAT_002eedb8;
extern const char *DAT_002eee08[1];
extern ElementDef DAT_002eee68[8];
void FUN_00104118(C_001fbbd0 *, const char *, int);
void FUN_00103540(float, C_001fbbd0 *);
Pane *FUN_001039d8(C_001fbbd0 *, const char *, int);
Element *FUN_001026b8(Pane *, const char *);
void FUN_001fbdb8(C_001fbbd0 *, int);
void *FUN_00000bcc(int);
Movie *FUN_00050fc0(void *);
void FUN_000511c4(Movie *, const char *, int);
void FUN_00051398(float, Movie *);
}

static inline Movie *NewMovie()
{
    void *mem = FUN_00000bcc(72);
    Movie *movie = (Movie *)mem;
    if (mem != 0) {
        movie = FUN_00050fc0(mem);
    }
    return movie;
}

/* Builds the tutorial usage pane and its picture. */
C_001fbbd0::C_001fbbd0()
{
    int i;
    movie = 0;
    FUN_00104118(this, DAT_002eeec8, 0);
    FUN_00103540(DAT_002eedb8, this);
    for (i = 0; i < 1; i++) {
        (layer[i] = FUN_001039d8(this, DAT_002eee08[i], 0))->SetPriority(-2);
    }
    for (i = 0; i < 8; i++) {
        Element *e = FUN_001026b8(layer[DAT_002eee68[i].layer], DAT_002eee68[i].name);
        element[i] = e;
        if (e != 0) {
            DAT_002eee68[i].frame = e->frame;
        }
    }
    FUN_001fbdb8(this, 0);
    movie = NewMovie();
    FUN_000511c4(movie, DAT_002eeee8, 0);
    FUN_00051398(100.0f + DAT_002eedb8, movie);
    visible = true;
    closing = false;
}

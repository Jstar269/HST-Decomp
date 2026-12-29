/* HSTMATCH module=EBOOT.BIN start=0x002a5a04 end=0x002a5c18 symbol=__ct__10C_002a5a04Fv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor, whose `this` keeps the indexing; exact match verified; names and types await human review. */
#include "hst/layout_pane.h"

struct HistoryRow {
    int unk00[4];
    int unk10[4];
    HistoryRow()
    {
        for (int i = 0; i < 4; i++) {
            unk00[i] = 0;
            unk10[i] = 0;
        }
    }
};

struct C_002a5a04 : B_00102e38 {
    C_002a5a04();
    virtual ~C_002a5a04();

    Pane *layer[4];        /* 0x54 */
    Element *element[55];  /* 0x64 */
    Pane *button[14];      /* 0x140 */
    Pane *cursor;          /* 0x178 */
    bool unk17c;
    char pad17d[0x880 - 0x17d];
    int unk880;
    int unk884;
    int unk888;
    int unk88c;
    int unk890;
    int unk894;
    HistoryRow row[102];   /* 0x898 */
    bool unk1558;
    char pad1559[0x1700 - 0x1559];
    Movie *movie;          /* 0x1700 */
};

extern "C" {
extern char DAT_00301010[]; /* "data/menu/ad_history/ad_history_01.lay" */
extern const char *DAT_00300b54[4];
extern ElementDef DAT_00300d44[55];
extern int DAT_00300fd8[14];
void FUN_00104118(C_002a5a04 *, const char *, int);
void FUN_00103540(float, C_002a5a04 *);
Pane *FUN_001039d8(C_002a5a04 *, const char *, int);
Element *FUN_001026b8(Pane *, const char *);
void *FUN_00000bcc(int);
Movie *FUN_00050fc0(void *);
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

static inline void Restart(Pane *pane)
{
    pane->unkd8 = 0;
    pane->unk114 = true;
}

/* Builds the first ad-hoc history page: layers, named elements, buttons and cursor. */
C_002a5a04::C_002a5a04()
{
    FUN_00104118(this, DAT_00301010, 0);
    FUN_00103540(1000.0f, this);
    movie = NewMovie();
    for (int i = 0; i < 4; i++) {
        (layer[i] = FUN_001039d8(this, DAT_00300b54[i], 0))->SetPriority(-2048);
    }
    for (int i = 0; i < 55; i++) {
        Element *found = FUN_001026b8(layer[DAT_00300d44[i].layer], DAT_00300d44[i].name);
        element[i] = found;
        DAT_00300d44[i].frame = found->frame;
    }
    for (int i = 0; i < 14; i++) {
        button[i] = element[DAT_00300fd8[i]]->pane;
        button[i]->SetPriority(-1808);
    }
    unk17c = false;
    cursor = element[0]->pane;
    cursor->SetPriority(-16);
    Restart(cursor);
    cursor->Show(1);
    unk880 = 0;
    unk1558 = false;
    unk884 = 9;
    unk888 = 0;
    unk88c = 0;
    unk890 = 0;
    unk894 = 0;
}

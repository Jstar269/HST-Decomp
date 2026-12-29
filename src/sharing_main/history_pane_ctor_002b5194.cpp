/* HSTMATCH module=hstp_trans_main.prx start=0x002b5194 end=0x002b53a8 symbol=__ct__10C_002b5194Fv lang=c++ */
/* Clone of src/eboot/history_pane_ctor_002a5a04.cpp (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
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

struct C_002b5194 : B_00102e38 {
    C_002b5194();
    virtual ~C_002b5194();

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
extern char DAT_003aa0ac[]; /* "data/menu/ad_history/ad_history_01.lay" */
extern const char *DAT_003a9bf0[4];
extern ElementDef DAT_003a9de0[55];
extern int DAT_003aa074[14];
void FUN_00109a44(C_002b5194 *, const char *, int);
void FUN_00108e6c(float, C_002b5194 *);
Pane *FUN_00109304(C_002b5194 *, const char *, int);
Element *FUN_00108124(Pane *, const char *);
void *FUN_00000bcc(int);
Movie *FUN_000518d4(void *);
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

static inline void Restart(Pane *pane)
{
    pane->unkd8 = 0;
    pane->unk114 = true;
}

/* Builds the first ad-hoc history page: layers, named elements, buttons and cursor. */
C_002b5194::C_002b5194()
{
    FUN_00109a44(this, DAT_003aa0ac, 0);
    FUN_00108e6c(1000.0f, this);
    movie = NewMovie();
    for (int i = 0; i < 4; i++) {
        (layer[i] = FUN_00109304(this, DAT_003a9bf0[i], 0))->SetPriority(-2048);
    }
    for (int i = 0; i < 55; i++) {
        Element *found = FUN_00108124(layer[DAT_003a9de0[i].layer], DAT_003a9de0[i].name);
        element[i] = found;
        DAT_003a9de0[i].frame = found->frame;
    }
    for (int i = 0; i < 14; i++) {
        button[i] = element[DAT_003aa074[i]]->pane;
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

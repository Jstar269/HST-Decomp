/* HSTMATCH module=EBOOT.BIN start=0x000cede4 end=0x000cf474 symbol=__ct__10C_000cede4Fi lang=c++ data=0x002d6384 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Constructor (a real C++ one) of the bounce mark: loads the effects of every stage and those of the current one, the
   mole of the country stage, and the colour of the mark from ballmark.csv. */
#pragma exceptions off
#pragma inline_depth(8)
#include "hst/bounce_mark.h"

#define EFFECT_COMMON 5         /* effects every stage has */
#define EFFECT_SERVE 13
#define EFFECT_HIT 14
#define STAGE_COUNTRY 3

struct TextTable { char bytes[16]; };

extern "C" {
extern const MarkVec4 DAT_002bc440;     /* zero */
extern const char DAT_002d5c48[];       /* "," */
extern const char DAT_002d6374[];       /* "%s.i3r" */
extern const char DAT_002d637c[];       /* "%s.i3m" */
extern MarkStage *DAT_003402a0;
int FUN_000143b0(char *, const char *, ...);
int FUN_00014934(const char *, const char *);
void FUN_000573a0(B_00056b98 *, int, const char *, int, int);
void FUN_00057b58(float, B_00056b98 *, int, int);
void FUN_00058ddc(B_00056b98 *, int, int);
void FUN_000649c0(TextTable *);
void FUN_00064a08(TextTable *, short);
int FUN_00064bf4(TextTable *, const char *, int, const char *);
float FUN_00065140(TextTable *, int, int);
const char *FUN_0006517c(TextTable *, int, int);
}

inline MarkEffect::MARK_EFFECT_CLASS(const char *name)
{
    char path[256];
    delay = 0;
    FUN_000143b0(path, DAT_002d6374, name);
    Load(path, 0, 0, 0, 0, 0);
    FUN_000143b0(path, DAT_002d637c, name);
    FUN_000573a0(this, 0, path, 0, 0);
    FUN_00057b58(0.0f, this, 0, 0);
    FUN_00058ddc(this, 0, -1);
    unkc0 = 0;
}

BOUNCE_MARK_CLASS::BOUNCE_MARK_CLASS(int id)
{
    unk98 = id;
    extra = 0;
    extraOn = 0;
    served = 0;
    current = 0;
    pos = DAT_002bc440;
    for (int i = 0; i < MARK_EFFECT_COUNT; i++)
        effect[i] = 0;
    for (int i = 0; i < EFFECT_COMMON; i++) {
        char name[1024];
        FUN_000143b0(name, "data/menu/game_eff/chakudan/chakudan%02d", i + 1);
        effect[i] = new MarkEffect(name);
    }
    char name[1024];
    int stage = DAT_003402a0->id;
    int slot;
    if (stage == 1)
        slot = 5;
    else if (stage == 2)
        slot = 6;
    else if (stage == 4)
        slot = 7;
    else if (stage == 5)
        slot = 15;
    else if (stage == 6)
        slot = 18;
    else if (stage == 7)
        slot = 8;
    else if (stage == 8)
        slot = 19;
    else if (stage == 9)
        slot = 12;
    else if (stage == 13)
        slot = 16;
    else if (stage == 14)
        slot = 20;
    else if (stage == 15)
        slot = 17;
    else if (stage == 16)
        slot = 9;
    else if (stage == 17)
        slot = 10;
    else if (stage == 18)
        slot = 21;
    else if (stage == 20)
        slot = 11;
    if (stage != STAGE_COUNTRY) {
        FUN_000143b0(name, "data/menu/game_eff/chakudan/chakudan%02d", slot + 1);
        effect[slot] = new MarkEffect(name);
    }
    FUN_000143b0(name, "data/menu/game_eff/chakudan/chakudan%02d", EFFECT_SERVE + 1);
    effect[EFFECT_SERVE] = new MarkEffect(name);
    FUN_000143b0(name, "data/menu/game_eff/chakudan/chakudan%02d", EFFECT_HIT + 1);
    effect[EFFECT_HIT] = new MarkEffect(name);
    if (DAT_003402a0->id == STAGE_COUNTRY) {
        extra = new B_00056b98;
        extra->Load("data/court/c03_denen/gimmick/gi14_mogura/c03_gi14_mogura.i3r",
                    "data/court/c03_denen/gimmick/sourceimages/", 0, 0, 0, 0);
        FUN_000573a0(extra, 0, "data/court/c03_denen/gimmick/gi14_mogura/c03_gi14_mogura_Motion.i3m", 0, 0);
        FUN_00057b58(0.0f, extra, 0, 0);
        B_00056b98 *mole = extra;
        FUN_00058ddc(mole, 0, -1);
        mole->unkc0 = 0;
    }
    TextTable table;
    FUN_000649c0(&table);
    if ((unsigned char)FUN_00064bf4(&table, "data/menu/game_eff/chakudan/ballmark.csv", 1, DAT_002d5c48)) {
        int row = DAT_003402a0->id;
        if (FUN_00014934("SUB", FUN_0006517c(&table, row, 1)) == 0)
            color = 2;
        else
            color = 0;
        alpha = FUN_00065140(&table, row, 2);
    } else {
        color = 0;
        alpha = 64.0f;
    }
    FUN_00064a08(&table, -1);
}

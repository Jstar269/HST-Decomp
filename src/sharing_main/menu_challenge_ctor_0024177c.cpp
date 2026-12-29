/* HSTMATCH module=hstp_trans_main.prx start=0x0024177c end=0x00241b18 symbol=__ct__13ChallengeMenuFv lang=c++ data=0x0039c694 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor with plain arrays and loops; exact match verified; names and types await human review. Data: its string literals (2 strings, 0x0039c694-0x0039c6e6) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#include "hst/challenge_menu.h"

#define LAYOUT_FRONT_ORDER 1100.0f /* draw order value of the layout and the character widgets */
#define VIDEO_ORDER 2300.0f
#define MOVIE_SIZE 0x48
#define PART_STATE_A 17 /* state ids passed to FUN_00105570 */
#define PART_STATE_B 16

extern "C" {
extern const char *DAT_0039bf7c[CHALLENGE_PANES];  /* names of the layout panes */
extern ElementDef DAT_0039c2b4[CHALLENGE_PARTS];
extern int DAT_003e1a08;
void FUN_00109a44(ChallengeMenu *, const char *, int);
void FUN_00108e6c(float, void *);
void FUN_001090f4(ChallengeMenu *, int);
int FUN_000143b0(char *, const char *, ...);
void *FUN_00000bcc(int);
Movie *FUN_000518d4(void *);
void FUN_00051ad8(Movie *, const char *, int);
void FUN_00051d38(Movie *, float);
Pane *FUN_00109304(ChallengeMenu *, const char *, int);
Element *FUN_00108124(Pane *, const char *);
void FUN_00105570(Element *, int);
void *FUN_0008f170(int);
}

/* Loads the layout, builds the character widgets, fetches the panes and parts, clears the point tables and takes the
   position of every point from its part. */
ChallengeMenu::ChallengeMenu()
{
    char name[256];

    unk1d4 = 0;
    FUN_00109a44(this, "data/menu/challengedisp/challenge.lay", 0);
    FUN_00108e6c(LAYOUT_FRONT_ORDER, this);
    FUN_001090f4(this, PART_STATE_A);
    for (int i = 0; i < CHALLENGE_CHARS; i++) {
        FUN_000143b0(name, "data/menu/challengedisp/challenge_cha%02d", i);
        void *mem = FUN_00000bcc(MOVIE_SIZE);
        Movie *movie = (Movie *)mem;
        if (mem != 0)
            movie = FUN_000518d4(mem);
        chars[i] = movie;
        FUN_00051ad8(movie, name, 0);
        FUN_00051d38(chars[i], LAYOUT_FRONT_ORDER);
    }
    unk1d8 = 1;
    unk1d9 = 1;
    unk1da = 0;
    for (int i = 0; i < CHALLENGE_PANES; i++) {
        (panes[i] = FUN_00109304(this, DAT_0039bf7c[i], 0))->SetPriority(-2);
    }
    for (int i = 0; i < CHALLENGE_PARTS; i++) {
        ElementDef *def = &DAT_0039c2b4[i];
        Element *part = FUN_00108124(panes[def->layer], def->name);
        parts[i] = part;
        if (part != 0) {
            FUN_00105570(part, PART_STATE_A);
            def->frame = parts[i]->frame;
        }
    }
    FUN_00105570(parts[CHALLENGE_PARTS - 1], PART_STATE_B);
    FUN_00105570(parts[23], PART_STATE_B);
    video = 0;
    if (DAT_003e1a08 != 0) {
        video = FUN_0008f170(DAT_003e1a08);
        FUN_00108e6c(VIDEO_ORDER, video);
    }
    mode = 0;
    selected = 0;
    unk1e4 = 0;
    pending = 0;
    pos_x = 0;
    pos_y = 0;
    unk1f4 = 0;
    unk1f8 = 0;
    unk1fc = 0;
    for (int i = 0; i < POINT_COUNT; i++) {
        count[i] = 0;
        unk228[i] = 0;
        unk250[i] = 0;
        unk278[i] = 0;
        x[i] = 0;
        y[i] = 0;
    }
    for (int i = 0; i < POINT_COUNT; i++) {
        x[i] = parts[CHALLENGE_FIRST_POINT_PART + i]->x;
        y[i] = parts[CHALLENGE_FIRST_POINT_PART + i]->unk06;
    }
}

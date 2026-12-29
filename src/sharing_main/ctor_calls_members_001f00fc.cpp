/* HSTMATCH module=hstp_trans_main.prx start=0x001f00fc end=0x001f01d4 symbol=FUN_001f00fc lang=c++ */
/* Clone of src/eboot/ctor_calls_members_001e1ed8.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/result_layout.h"

enum { MEMBER_PANES = 5, MEMBER_ITEMS = 8, MEMBER_REFS = 22, MEMBER_PANE_ANIMS = 4 };

struct ResultMembers {
    char pad[0x1d68];
    void *layout;                          /* 0x1d68 */
    ModeNode *panes[MEMBER_PANES];         /* 0x1d6c */
    LayoutItem items[MEMBER_ITEMS];        /* 0x1d80 */
    LayoutRef refs[MEMBER_REFS];           /* 0x1e20 */
    Animator layout_anim;                  /* 0x1f28 */
    Animator pane_anim[MEMBER_PANE_ANIMS]; /* 0x1fb4 */
};

extern "C" char DAT_00393d54[];
extern "C" char *DAT_00393b28[];
extern "C" LayoutEnt DAT_002d81f8[];
extern "C" LayoutEnt DAT_002d8300[];

extern "C" void FUN_00109a44(void *, void *, int);
extern "C" void FUN_00108e6c(void *, float);
extern "C" void FUN_001090f4(void *, int);
extern "C" void FUN_00225e94(ModeNode **, void *, char **, int);
extern "C" void FUN_00225f18(LayoutItem *, ModeNode **, LayoutEnt *, int);
extern "C" void FUN_002260f0(LayoutRef *, ModeNode **, LayoutEnt *, int);
extern "C" void FUN_00226820(Animator *, void *);
extern "C" void FUN_002267ac(Animator *, ModeNode *);

/* Set up the member layout: load it, look up panes, items and refs, then start the layout and per-pane animators. */
extern "C" void FUN_001f00fc(ResultMembers *o) {
    FUN_00109a44(o->layout, DAT_00393d54, 0);
    FUN_00108e6c(o->layout, 2900.0f);
    FUN_001090f4(o->layout, -256);
    FUN_00225e94(o->panes, o->layout, DAT_00393b28, MEMBER_PANES);
    FUN_00225f18(o->items, o->panes, DAT_002d81f8, MEMBER_ITEMS);
    FUN_002260f0(o->refs, o->panes, DAT_002d8300, MEMBER_REFS);
    FUN_00226820(&o->layout_anim, o->layout);
    FUN_002267ac(&o->pane_anim[0], o->panes[0]);
    FUN_002267ac(&o->pane_anim[1], o->panes[1]);
    FUN_002267ac(&o->pane_anim[2], o->panes[2]);
    FUN_002267ac(&o->pane_anim[3], o->panes[3]);
}

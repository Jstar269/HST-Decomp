/* HSTMATCH module=EBOOT.BIN start=0x000f79b8 end=0x000f7e30 symbol=FUN_000f79b8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, starting from an earlier Ghidra-shaped near-miss draft (lane fm11), retyped; exact match verified; names and types await human review. MATCH-PENDING matching idiom: `(HudMainPane *)operator new(sizeof(HudMainPane))` then `if (main) main = ctor(main, 0)`: the pane class is polymorphic with an out-of-line constructor, and `new HudMainPane(0)` gives a saved-register form instead. */
#include "hst/hud_manager.h"

#pragma opt_unroll_loops off

extern "C" {
extern const HudPoint DAT_002c0c74[];
extern float DAT_002d6c9c;
extern char DAT_002d79e0[];
extern char DAT_002d7a14[];
extern char DAT_002d8234[];
void FUN_00000020(const char *);
void FUN_00000028();
HudSprite *FUN_00050fc0(HudSprite *);
void FUN_000511c4(HudSprite *, const char *, int);
void FUN_00051398(HudSprite *, float);
HudPane58 *FUN_000ee6d4(HudPane58 *);
HudPane5c *FUN_000eea78(HudPane5c *);
HudPane60 *FUN_000eed74(HudPane60 *);
HudPane64 *FUN_000eef78(HudPane64 *);
HudPane68 *FUN_000efe28(HudPane68 *);
HudPane84 *FUN_000f0b64(HudPane84 *);
HudPane6c *FUN_000f13e8(HudPane6c *);
HudPane70 *FUN_000f1828(HudPane70 *);
HudBank *FUN_000f2024(HudBank *);
HudPane78 *FUN_000f2410(HudPane78 *);
HudMainPane *FUN_000f31e0(HudMainPane *, int);
HudPane88 *FUN_000f5ba8(HudPane88 *);
HudPane8c *FUN_000f7558(HudPane8c *);
HudPane90 *FUN_000f7680(HudPane90 *);
HudPane94 *FUN_001ec2f8(HudPane94 *);
void FUN_001ecbbc(HudPane94 *, int *);
int *FUN_001ea814(int *);
void FUN_00103628(void *, int);
}

/* Builds the HUD manager's owned panes and fills its gauge and entry tables. */
extern "C" void FUN_000f79b8(HudManager *self)
{
    FUN_00000020(DAT_002d8234);
    if (self->pane98 == 0) {
        int *p = new int;
        if (p) p = FUN_001ea814(p);
        self->pane98 = p;
    }
    if (self->pane90 == 0) {
        HudPane90 *p = new HudPane90;
        if (p) p = FUN_000f7680(p);
        self->pane90 = p;
    }
    HudMainPane *main = (HudMainPane *)operator new(sizeof(HudMainPane));
    if (main) main = FUN_000f31e0(main, 0);
    self->main = main;
    main->Start();
    HudPane58 *p58 = new HudPane58;
    if (p58) p58 = FUN_000ee6d4(p58);
    self->pane58 = p58;
    FUN_00103628(p58, 1);
    p58->shown = 1;
    if (self->unk156 != 0) {
        HudPane60 *p = new HudPane60;
        if (p) p = FUN_000eed74(p);
        self->pane60 = p;
        FUN_00103628(p, 1);
        p->shown = 1;
    } else {
        HudPane5c *p = new HudPane5c;
        if (p) p = FUN_000eea78(p);
        self->pane5c = p;
        FUN_00103628(p, 1);
        p->shown = 1;
    }
    HudPane64 *p64 = new HudPane64;
    if (p64) p64 = FUN_000eef78(p64);
    self->pane64 = p64;
    FUN_00103628(p64, 1);
    p64->shown = 1;
    HudPane68 *p68 = new HudPane68;
    if (p68) p68 = FUN_000efe28(p68);
    self->pane68 = p68;
    FUN_00103628(p68, 1);
    p68->shown = 1;
    p68->unk94 = 0;
    HudPane6c *p6c = new HudPane6c;
    if (p6c) p6c = FUN_000f13e8(p6c);
    self->pane6c = p6c;
    HudPane70 *p70 = new HudPane70;
    if (p70) p70 = FUN_000f1828(p70);
    self->pane70 = p70;
    HudBank *p74 = new HudBank;
    if (p74) p74 = FUN_000f2024(p74);
    self->pane74 = p74;
    HudPane78 *p78 = new HudPane78;
    if (p78) p78 = FUN_000f2410(p78);
    self->pane78 = p78;
    HudSpriteA *a = new HudSpriteA;
    if (a) {
        a->sprite = 0;
        HudSprite *s = new HudSprite;
        if (s) s = FUN_00050fc0(s);
        a->sprite = s;
        FUN_000511c4(s, DAT_002d79e0, 0);
        FUN_00051398(a->sprite, DAT_002d6c9c);
        a->unk4 = 0;
        a->flag = 0;
        a->on = 1;
    }
    self->spriteA = a;
    HudSpriteB *b = new HudSpriteB;
    if (b) {
        b->sprite = 0;
        HudSprite *s = new HudSprite;
        if (s) s = FUN_00050fc0(s);
        b->sprite = s;
        FUN_000511c4(s, DAT_002d7a14, 0);
        FUN_00051398(b->sprite, DAT_002d6c9c);
        b->unk8 = -1.0f;
        b->flag = 1;
        b->on = 1;
        b->unk8 = -1.0f;
    }
    self->spriteB = b;
    HudPane84 *p84 = new HudPane84;
    if (p84) p84 = FUN_000f0b64(p84);
    self->pane84 = p84;
    HudPane88 *p88 = new HudPane88;
    if (p88) p88 = FUN_000f5ba8(p88);
    self->pane88 = p88;
    HudPane8c *p8c = new HudPane8c;
    if (p8c) p8c = FUN_000f7558(p8c);
    self->pane8c = p8c;
    HudPane94 *p94 = new HudPane94;
    if (p94) p94 = FUN_001ec2f8(p94);
    self->pane94 = p94;
    FUN_001ecbbc(p94, self->pane98);
    for (unsigned i = 0; i < HUD_MANAGER_GAUGES; i++)
        self->gauge[i] = 0;
    self->gauge[0] = self->main->src58;
    self->gauge[1] = self->main->src5c;
    self->gauge[2] = self->main->src60;
    self->gauge[3] = self->main->src64;
    self->gauge[8] = self->main->sub1b8->src58;
    self->gauge[9] = self->main->sub1b8->src5c;
    self->gauge[10] = self->pane74->unk54;
    for (unsigned i = 0; i < HUD_MANAGER_GAUGES; i++)
        self->entry[i] = DAT_002c0c74[i];
    self->unk14c = 0;
    self->unk154 = 1;
    self->unk155 = 0;
    FUN_00000028();
}

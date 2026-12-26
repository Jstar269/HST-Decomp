/* HSTMATCH module=hstp_trans_main.prx start=0x000fd0ac end=0x000fd524 symbol=FUN_000fd0ac lang=c++ */
/* Clone of src/eboot/hud_manager_build_000f79b8.cpp (hstclone.py tag c1222a): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly, starting from an earlier Ghidra-shaped near-miss draft (lane fm11), retyped; exact match verified; names and types await human review. MATCH-PENDING matching idiom: `(HudMainPane *)operator new(sizeof(HudMainPane))` then `if (main) main = ctor(main, 0)`: the pane class is polymorphic with an out-of-line constructor, and `new HudMainPane(0)` gives a saved-register form instead. */
#include "hst/hud_manager.h"

#pragma opt_unroll_loops off

extern "C" {
extern const HudPoint DAT_002d0ee4[];
extern float DAT_0037da74;
extern char DAT_0037e7b8[];
extern char DAT_0037e7ec[];
extern char DAT_0037f00c[];
void FUN_00000020(const char *);
void FUN_00000028();
HudSprite *FUN_000518d4(HudSprite *);
void FUN_00051ad8(HudSprite *, const char *, int);
void FUN_00051d38(HudSprite *, float);
HudPane58 *FUN_000f3d9c(HudPane58 *);
HudPane5c *FUN_000f4140(HudPane5c *);
HudPane60 *FUN_000f443c(HudPane60 *);
HudPane64 *FUN_000f4640(HudPane64 *);
HudPane68 *FUN_000f54f0(HudPane68 *);
HudPane84 *FUN_000f622c(HudPane84 *);
HudPane6c *FUN_000f6ab0(HudPane6c *);
HudPane70 *FUN_000f6ef0(HudPane70 *);
HudBank *FUN_000f76ec(HudBank *);
HudPane78 *FUN_000f7ad8(HudPane78 *);
HudMainPane *FUN_000f88a8(HudMainPane *, int);
HudPane88 *FUN_000fb29c(HudPane88 *);
HudPane8c *FUN_000fcc4c(HudPane8c *);
HudPane90 *FUN_000fcd74(HudPane90 *);
HudPane94 *FUN_001fa638(HudPane94 *);
void FUN_001faf2c(HudPane94 *, int *);
int *FUN_001f8ab8(int *);
void FUN_00108f54(void *, int);
}

/* Builds the HUD manager's owned panes and fills its gauge and entry tables. */
extern "C" void FUN_000fd0ac(HudManager *self)
{
    FUN_00000020(DAT_0037f00c);
    if (self->pane98 == 0) {
        int *p = new int;
        if (p) p = FUN_001f8ab8(p);
        self->pane98 = p;
    }
    if (self->pane90 == 0) {
        HudPane90 *p = new HudPane90;
        if (p) p = FUN_000fcd74(p);
        self->pane90 = p;
    }
    HudMainPane *main = (HudMainPane *)operator new(sizeof(HudMainPane));
    if (main) main = FUN_000f88a8(main, 0);
    self->main = main;
    main->Start();
    HudPane58 *p58 = new HudPane58;
    if (p58) p58 = FUN_000f3d9c(p58);
    self->pane58 = p58;
    FUN_00108f54(p58, 1);
    p58->shown = 1;
    if (self->unk156 != 0) {
        HudPane60 *p = new HudPane60;
        if (p) p = FUN_000f443c(p);
        self->pane60 = p;
        FUN_00108f54(p, 1);
        p->shown = 1;
    } else {
        HudPane5c *p = new HudPane5c;
        if (p) p = FUN_000f4140(p);
        self->pane5c = p;
        FUN_00108f54(p, 1);
        p->shown = 1;
    }
    HudPane64 *p64 = new HudPane64;
    if (p64) p64 = FUN_000f4640(p64);
    self->pane64 = p64;
    FUN_00108f54(p64, 1);
    p64->shown = 1;
    HudPane68 *p68 = new HudPane68;
    if (p68) p68 = FUN_000f54f0(p68);
    self->pane68 = p68;
    FUN_00108f54(p68, 1);
    p68->shown = 1;
    p68->unk94 = 0;
    HudPane6c *p6c = new HudPane6c;
    if (p6c) p6c = FUN_000f6ab0(p6c);
    self->pane6c = p6c;
    HudPane70 *p70 = new HudPane70;
    if (p70) p70 = FUN_000f6ef0(p70);
    self->pane70 = p70;
    HudBank *p74 = new HudBank;
    if (p74) p74 = FUN_000f76ec(p74);
    self->pane74 = p74;
    HudPane78 *p78 = new HudPane78;
    if (p78) p78 = FUN_000f7ad8(p78);
    self->pane78 = p78;
    HudSpriteA *a = new HudSpriteA;
    if (a) {
        a->sprite = 0;
        HudSprite *s = new HudSprite;
        if (s) s = FUN_000518d4(s);
        a->sprite = s;
        FUN_00051ad8(s, DAT_0037e7b8, 0);
        FUN_00051d38(a->sprite, DAT_0037da74);
        a->unk4 = 0;
        a->flag = 0;
        a->on = 1;
    }
    self->spriteA = a;
    HudSpriteB *b = new HudSpriteB;
    if (b) {
        b->sprite = 0;
        HudSprite *s = new HudSprite;
        if (s) s = FUN_000518d4(s);
        b->sprite = s;
        FUN_00051ad8(s, DAT_0037e7ec, 0);
        FUN_00051d38(b->sprite, DAT_0037da74);
        b->unk8 = -1.0f;
        b->flag = 1;
        b->on = 1;
        b->unk8 = -1.0f;
    }
    self->spriteB = b;
    HudPane84 *p84 = new HudPane84;
    if (p84) p84 = FUN_000f622c(p84);
    self->pane84 = p84;
    HudPane88 *p88 = new HudPane88;
    if (p88) p88 = FUN_000fb29c(p88);
    self->pane88 = p88;
    HudPane8c *p8c = new HudPane8c;
    if (p8c) p8c = FUN_000fcc4c(p8c);
    self->pane8c = p8c;
    HudPane94 *p94 = new HudPane94;
    if (p94) p94 = FUN_001fa638(p94);
    self->pane94 = p94;
    FUN_001faf2c(p94, self->pane98);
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
        self->entry[i] = DAT_002d0ee4[i];
    self->unk14c = 0;
    self->unk154 = 1;
    self->unk155 = 0;
    FUN_00000028();
}

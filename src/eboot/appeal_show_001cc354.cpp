/* HSTMATCH module=EBOOT.BIN start=0x001cc354 end=0x001cc510 symbol=FUN_001cc354 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/panel_data.h"

struct Actor {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10();
    virtual int Kind();
};

struct AppealOwner {
    char pad00[0x98];
    Actor *actor;    /* 0x98 */
    char pad9c[0xc0 - 0x9c];
    int chara_id;    /* 0xc0 */
    char padc4[0x15c - 0xc4];
    PanelData *panel; /* 0x15c */
};

extern "C" {
extern char DAT_002eab78[]; /* "APPEAL%d_PC_%02d" */
extern unsigned int DAT_0034a10c;
void FUN_000143b0(char *, const char *, ...);
int FUN_00229470(void *, TextBank *, char *);
TextBank *FUN_0018c9f4(int);
u8 *FUN_002294f4(void *, TextBank *, char *, int);
void FUN_0018a950(u32, char *);
void FUN_001cd88c(PanelData *, int, int);
int FUN_002297d8(void *, char *, int);
}

static inline char *Lookup(TextBank *bank, int idx)
{
    if (bank->loaded == 0)
        return DAT_002c0e20;
    if (bank->header->groupCount < 1)
        return DAT_002c0e1c;
    if (idx < 0 || idx >= bank->groups[0].count)
        return DAT_002c0e18;
    return (char *)bank->groups[0].strings[idx];
}

static inline void AdvanceRandom()
{
    DAT_0034a10c = DAT_0034a10c * 0x343fd + 0x269ec3;
}

/* Shows the appeal line `appeal` of the owner's character on its panel. */
extern "C" void FUN_001cc354(AppealOwner *self, int appeal)
{
    char key[256];
    TextBank *names = FUN_0018c9f4(12);
    int id = self->chara_id;
    char *text = Lookup(names, id);
    FUN_000143b0(key, DAT_002eab78, appeal, id);
    FUN_00229470(self->panel->map34, self->panel->bank, key);
    AdvanceRandom();
    PanelData *panel = self->panel;
    u8 *found = FUN_002294f4(panel->map34, panel->bank, key, 0);
    if (found != 0) {
        panel->unk63 = 0;
        panel->unk64 = 0;
        panel->text = found;
        panel->unk6c = 0;
        panel->unk70 = 0;
        FUN_0018a950(panel->unk20, text);
        FUN_001cd88c(panel, 2, 1);
    }
    panel->unk74 = -1;
    panel->unk78 = -1;
    FUN_002297d8(panel->map34, key, 0);
    Actor *actor = self->actor;
    if (actor != 0) {
        bool playable = actor->Kind() == 2;
        if (!playable)
            playable = actor->Kind() == 3;
        if (playable)
            self->panel->unk5c = self->actor;
    }
}

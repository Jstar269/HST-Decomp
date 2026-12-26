/* HSTMATCH module=hstp_trans_main.prx start=0x001daa88 end=0x001dac44 symbol=FUN_001daa88 lang=c++ */
/* Clone of src/eboot/appeal_show_001cc354.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */
#define HST_TEXT_BANK_SHARING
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
extern char DAT_0039298c[]; /* "APPEAL%d_PC_%02d" */
extern unsigned int DAT_003f3444;
void FUN_000143b0(char *, const char *, ...);
int FUN_002389e4(void *, TextBank *, char *);
TextBank *FUN_001991d4(int);
u8 *FUN_00238a68(void *, TextBank *, char *, int);
void FUN_0019709c(u32, char *);
void FUN_001dbf68(PanelData *, int, int);
int FUN_00238d4c(void *, char *, int);
}

static inline char *Lookup(TextBank *bank, int idx)
{
    if (bank->loaded == 0)
        return DAT_002d10d4;
    if (bank->header->groupCount < 1)
        return DAT_002d10d0;
    if (idx < 0 || idx >= bank->groups[0].count)
        return DAT_002d10cc;
    return (char *)bank->groups[0].strings[idx];
}

static inline void AdvanceRandom()
{
    DAT_003f3444 = DAT_003f3444 * 0x343fd + 0x269ec3;
}

/* Shows the appeal line `appeal` of the owner's character on its panel. */
extern "C" void FUN_001daa88(AppealOwner *self, int appeal)
{
    char key[256];
    TextBank *names = FUN_001991d4(12);
    int id = self->chara_id;
    char *text = Lookup(names, id);
    FUN_000143b0(key, DAT_0039298c, appeal, id);
    FUN_002389e4(self->panel->map34, self->panel->bank, key);
    AdvanceRandom();
    PanelData *panel = self->panel;
    u8 *found = FUN_00238a68(panel->map34, panel->bank, key, 0);
    if (found != 0) {
        panel->unk63 = 0;
        panel->unk64 = 0;
        panel->text = found;
        panel->unk6c = 0;
        panel->unk70 = 0;
        FUN_0019709c(panel->unk20, text);
        FUN_001dbf68(panel, 2, 1);
    }
    panel->unk74 = -1;
    panel->unk78 = -1;
    FUN_00238d4c(panel->map34, key, 0);
    Actor *actor = self->actor;
    if (actor != 0) {
        bool playable = actor->Kind() == 2;
        if (!playable)
            playable = actor->Kind() == 3;
        if (playable)
            self->panel->unk5c = self->actor;
    }
}

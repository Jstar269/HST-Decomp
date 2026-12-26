/* HSTMATCH module=hstp_trans_main.prx start=0x001da150 end=0x001da430 symbol=FUN_001da150 lang=c++ */
/* Reconstruction by an AI agent: port of panel_pick_text_001cb980.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
/* The shared text lookup uses this module's fallback strings. */
#define DAT_002c0e20 DAT_002d10d4
#define DAT_002c0e1c DAT_002d10d0
#define DAT_002c0e18 DAT_002d10cc
#include "hst/types.h"
#include "hst/panel_data.h"

struct Prim {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14();
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24();
    virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28(); virtual void d29();
    virtual void d30();
    virtual void Show(int, int);
    char pad04[0xe0 - 4];
};

struct Obj {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8(); virtual void d9();
    virtual void d10();
    virtual int Kind();
    int regs;
    char pad08[0x30 - 8];
    int name_id;
    int text_id;
};

struct Actor : Prim, Obj {
};

struct Owner {
    char pad00[0x64];
    char **names;
    char pad68[0x15c - 0x68];
    PanelData *panel;
};

extern "C" {
extern int DAT_003928a8;
extern char *DAT_002d6940[];
extern unsigned int DAT_003f3444;

int FUN_002389e4(void *, TextBank *, char *);
int FUN_00014934(char *, char *);
int FUN_0023b838(int, int, int, int);
TextBank *FUN_001991d4(int);
u8 *FUN_00238a68(void *, TextBank *, char *, int);
void FUN_0019709c(u32, char *);
void FUN_001dbf68(PanelData *, int, int);
int FUN_00238d4c(void *, char *, int);
void FUN_001361c0(float, Actor *, int, int, int, int, int);
void FUN_000954d4(float, Actor *);
}

static inline const int &Max(const int &a, const int &b)
{
    return a < b ? b : a;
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

extern "C" void FUN_001d9bf4(Owner *, char *, Obj *, char *);

extern "C" void FUN_001da150(Owner *self, Obj *obj, char *key, int mode)
{
    if (obj == 0)
        return;

    char buf[256];
    FUN_001d9bf4(self, buf, obj, key);
    int idx = 0;
    int n = FUN_002389e4(self->panel->map34, self->panel->bank, buf);
    int count = Max(n, DAT_003928a8);
    int kind = 21;
    for (unsigned i = 0; i < 19; i++) {
        if (FUN_00014934(key, DAT_002d6940[i]) == 0) {
            kind = i + 2;
            break;
        }
    }
    int id = obj->text_id;
    switch (mode) {
    case 0:
        DAT_003f3444 = DAT_003f3444 * 0x343fd + 0x269ec3;
        idx = (int)((DAT_003f3444 >> 16) & 0x7fff) % count;
        break;
    case 1:
        idx = FUN_0023b838(id, kind, count, 0);
        break;
    case 2:
        idx = FUN_0023b838(id, kind, count, 1);
        break;
    }
    char *text = Lookup(FUN_001991d4(7), id);
    PanelData *panel = self->panel;
    u8 *found = FUN_00238a68(panel->map34, panel->bank, buf, idx);
    if (found != 0) {
        panel->unk63 = 0;
        panel->unk64 = 0;
        panel->text = found;
        panel->unk6c = 0;
        panel->unk70 = 1;
        FUN_0019709c(panel->unk20, text);
        FUN_001dbf68(panel, 2, 1);
    }
    panel->unk74 = -1;
    panel->unk78 = -1;
    int r = FUN_00238d4c(panel->map34, buf, idx);
    if (r >= 0) {
        Actor *a = static_cast<Actor *>(obj);
        FUN_001361c0(-1.0f, a, r, 0, 0, 1, 1);
        FUN_000954d4(0.0f, a);
    } else {
        static_cast<Actor *>(obj)->Show(0, 1);
    }
    self->panel->unk5c = obj;
}

/* HSTMATCH module=hstp_trans_main.prx start=0x00233394 end=0x002339dc symbol=FUN_00233394 lang=c++ */
/* Reconstruction by an AI agent: port of src/eboot/draw_dual_entries_00223e20.cpp from the other module (addresses by hstclone.py, text-bank strings of this module by an AI agent); corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/dual_entry_pane.h"
#define HST_TEXT_BANK_SHARING
#include "hst/text_bank_lookup.h"
struct CVec {
    float x, y, z, w;
    CVec() {}
    CVec(const CVec &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
} __attribute__((aligned(16)));
struct Label {
    char pad0[0x60];
    float x;
    char pad64[0x94];
    const char *text;
    char padfc[0x1c];
    unsigned color;
    char pad11c[0x4];
    CVec tint;
    char pad130[0x8];
    int dirty;
};
struct Transform {
    char pad0[0x60];
    float x;
    float y;
    char pad68[0x10];
    float scale;
};
struct Target {
    char pad0[0x114];
    int name;
    char pad118[0x14c];
    unsigned char kind;
};

struct Sprite {
    int color;
    short x, y, right, bottom;
    char pad[24];
    int frame, base;
    void setX(short v)
    {
        short dx = v - x;
        x = v;
        right += dx;
    }
    void setFrame(int v)
    {
        frame = v;
        base = v;
    }
};
struct Parts {
    PaneBase base;
    Transform *transform;
    int unk5c;
    Sprite *number;
    void *layer;
    Sprite *empty, *middle, *arrow;
    Label *label;
};
struct Display {
    union {
        DualEntryPane pane;
        Parts parts;
    };
    int textX, numberX, middleX;
};
extern "C" {
extern float DAT_0039947c, DAT_003f35c0, DAT_003f35c4, DAT_003f35d0;
extern int DAT_003994bc, DAT_00399448, DAT_00399460, DAT_00399478;
extern char DAT_003ba4b0[], DAT_003d4510[];
extern void *DAT_003da704;
float FUN_000f3560(float, float, float, float);
CVec *FUN_0009575c(Target *);
void FUN_00051138(void *, void *);
void FUN_00022570(CVec *, void *, CVec *);
void FUN_000224c0(CVec *, CVec *, float);
void FUN_00105470(Sprite *, int);
float FUN_0000bd44(float);
void FUN_00108558(Label *);
void FUN_00108dac(Display *);
TextBank *FUN_001991d4(int);
void FUN_00113a50(Label *);
void FUN_00108aec(Display *);
}
inline CVec operator*(CVec &v, float f)
{
    CVec r;
    FUN_000224c0(&r, &v, f);
    return r;
}
extern "C" void FUN_00233394(Display *self)
{
    DualEntryPane &p = self->pane;
    Parts &w = self->parts;
    if (p.base.hidden)
        return;
    for (int i = 0; i < DUAL_ENTRY_COUNT; ++i) {
        if (!p.key[i])
            continue;
        float x = p.unk8c[i], y = p.unk94[i], scale = p.unk9c[i];
        if (i == p.cur) {
            x = FUN_000f3560(x, 0, DAT_0039947c, 0.01f);
            y = FUN_000f3560(y, 0, DAT_0039947c, 0.01f);
            scale = FUN_000f3560(scale, 1, DAT_0039947c, 0.01f);
        } else {
            x = FUN_000f3560(x, -DAT_003f35c0, DAT_0039947c, 0.01f);
            y = FUN_000f3560(y, -DAT_003f35c4, DAT_0039947c, 0.01f);
            scale = FUN_000f3560(scale, DAT_003f35d0, DAT_0039947c, 0.01f);
        }
        p.unk8c[i] = x;
        p.unk94[i] = y;
        p.unk9c[i] = scale;
        CVec pos = *FUN_0009575c(reinterpret_cast<Target *>(p.key[i]));
        int kind = reinterpret_cast<Target *>(p.key[i])->kind;
        int h = kind == 40 ? DAT_003994bc + 160 : DAT_003994bc + 130 + kind / 5 * 10;
        pos.w = 1;
        pos.y -= 0.01f * h;
        FUN_00051138(DAT_003ba4b0, DAT_003da704);
        FUN_00022570(&pos, DAT_003d4510, &pos);
        if (pos.w > 0) {
            FUN_000224c0(&pos, &pos, 1 / pos.w);
            pos.x -= 1808;
            pos.y -= 1912;
        }
        if (!p.unka4[i]) {
            p.unka4[i] = 1;
            p.unka6[i] = pos.x < 150 ? 1 : 0;
        }
        if (p.id[i] >= 0) {
            FUN_00105470(w.arrow, 0);
            FUN_00105470(w.middle, 0);
            FUN_00105470(w.empty, 1);
            FUN_00105470(w.number, 0);
            w.number->setFrame(DAT_00399448 + p.id[i]);
        } else {
            FUN_00105470(w.arrow, 1);
            FUN_00105470(w.middle, 1);
            FUN_00105470(w.empty, 0);
            FUN_00105470(w.number, 1);
            x += 50;
        }
        w.empty->setFrame(DAT_00399460 + (p.unka6[i] ? 4 : 0));
        w.arrow->setFrame(DAT_00399478 + (p.unka6[i] ? 4 : 0));
        if (p.unka6[i]) {
            w.transform->x = FUN_0000bd44(50 + (pos.x - 170));
            w.label->x = self->textX + 12;
            FUN_00108558(w.label);
            w.number->setX(self->numberX + 12);
            w.middle->setX(self->middleX + 12);
        } else {
            w.transform->x = FUN_0000bd44(pos.x - 112 - 170 + x);
            w.label->x = self->textX;
            FUN_00108558(w.label);
            w.number->setX(self->numberX);
            w.middle->setX(self->middleX);
        }
        w.transform->y = FUN_0000bd44(pos.y - 72 - 29 + y);
        w.transform->scale = scale;
        FUN_00108dac(self);
        int name = reinterpret_cast<Target *>(p.key[i])->name;
        const char *text = TextGet(FUN_001991d4(7), 0, name);
        Label *label = w.label;
        label->text = text;
        label->dirty = 1;
        FUN_00113a50(label);
        Label *l = w.label;
        l->color = 0x80808080;
        CVec color;
        color.x = 128;
        color.y = 128;
        color.z = 128;
        color.w = 128;
        l->tint = color * (1.0f / 125);
        FUN_00108aec(self);
    }
}

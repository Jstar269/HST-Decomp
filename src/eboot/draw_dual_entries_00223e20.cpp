/* HSTMATCH module=EBOOT.BIN start=0x00223e20 end=0x00224468 symbol=FUN_00223e20 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the flag of the pane is called hidden, which is what it means; exact match verified; names and types await human review. */
#include "hst/dual_entry_pane.h"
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
extern float DAT_002f10b0, DAT_0034a290, DAT_0034a294, DAT_0034a2a0;
extern int DAT_002f10f0, DAT_002f107c, DAT_002f1094, DAT_002f10ac;
extern char DAT_00311170[], DAT_0032b1d0[];
extern void *DAT_003313c4;
float FUN_000ede98(float, float, float, float);
CVec *FUN_00093838(Target *);
void FUN_00050824(void *, void *);
void FUN_00022548(CVec *, void *, CVec *);
void FUN_00022498(CVec *, CVec *, float);
void FUN_000ffb3c(Sprite *, int);
float FUN_0000bd2c(float);
void FUN_00102c54(Label *);
void FUN_00103480(Display *);
TextBank *FUN_0018c9f4(int);
void FUN_0010d4a8(Label *);
void FUN_001031e8(Display *);
}
inline CVec operator*(CVec &v, float f)
{
    CVec r;
    FUN_00022498(&r, &v, f);
    return r;
}
extern "C" void FUN_00223e20(Display *self)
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
            x = FUN_000ede98(x, 0, DAT_002f10b0, 0.01f);
            y = FUN_000ede98(y, 0, DAT_002f10b0, 0.01f);
            scale = FUN_000ede98(scale, 1, DAT_002f10b0, 0.01f);
        } else {
            x = FUN_000ede98(x, -DAT_0034a290, DAT_002f10b0, 0.01f);
            y = FUN_000ede98(y, -DAT_0034a294, DAT_002f10b0, 0.01f);
            scale = FUN_000ede98(scale, DAT_0034a2a0, DAT_002f10b0, 0.01f);
        }
        p.unk8c[i] = x;
        p.unk94[i] = y;
        p.unk9c[i] = scale;
        CVec pos = *FUN_00093838(reinterpret_cast<Target *>(p.key[i]));
        int kind = reinterpret_cast<Target *>(p.key[i])->kind;
        int h = kind == 40 ? DAT_002f10f0 + 160 : DAT_002f10f0 + 130 + kind / 5 * 10;
        pos.w = 1;
        pos.y -= 0.01f * h;
        FUN_00050824(DAT_00311170, DAT_003313c4);
        FUN_00022548(&pos, DAT_0032b1d0, &pos);
        if (pos.w > 0) {
            FUN_00022498(&pos, &pos, 1 / pos.w);
            pos.x -= 1808;
            pos.y -= 1912;
        }
        if (!p.unka4[i]) {
            p.unka4[i] = 1;
            p.unka6[i] = pos.x < 150 ? 1 : 0;
        }
        if (p.id[i] >= 0) {
            FUN_000ffb3c(w.arrow, 0);
            FUN_000ffb3c(w.middle, 0);
            FUN_000ffb3c(w.empty, 1);
            FUN_000ffb3c(w.number, 0);
            w.number->setFrame(DAT_002f107c + p.id[i]);
        } else {
            FUN_000ffb3c(w.arrow, 1);
            FUN_000ffb3c(w.middle, 1);
            FUN_000ffb3c(w.empty, 0);
            FUN_000ffb3c(w.number, 1);
            x += 50;
        }
        w.empty->setFrame(DAT_002f1094 + (p.unka6[i] ? 4 : 0));
        w.arrow->setFrame(DAT_002f10ac + (p.unka6[i] ? 4 : 0));
        if (p.unka6[i]) {
            w.transform->x = FUN_0000bd2c(50 + (pos.x - 170));
            w.label->x = self->textX + 12;
            FUN_00102c54(w.label);
            w.number->setX(self->numberX + 12);
            w.middle->setX(self->middleX + 12);
        } else {
            w.transform->x = FUN_0000bd2c(pos.x - 112 - 170 + x);
            w.label->x = self->textX;
            FUN_00102c54(w.label);
            w.number->setX(self->numberX);
            w.middle->setX(self->middleX);
        }
        w.transform->y = FUN_0000bd2c(pos.y - 72 - 29 + y);
        w.transform->scale = scale;
        FUN_00103480(self);
        int name = reinterpret_cast<Target *>(p.key[i])->name;
        const char *text = TextGet(FUN_0018c9f4(7), 0, name);
        Label *label = w.label;
        label->text = text;
        label->dirty = 1;
        FUN_0010d4a8(label);
        Label *l = w.label;
        l->color = 0x80808080;
        CVec color;
        color.x = 128;
        color.y = 128;
        color.z = 128;
        color.w = 128;
        l->tint = color * (1.0f / 125);
        FUN_001031e8(self);
    }
}

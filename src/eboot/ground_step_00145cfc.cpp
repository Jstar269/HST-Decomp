/* HSTMATCH module=EBOOT.BIN start=0x00145cfc end=0x00145f14 symbol=FUN_00145cfc lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */

/* The two slots start at 0xf0 in each part. lo and hi are inclusive. */
struct GroundSlot {
    char pad0[0x1c];
    float unk1c;
    char pad20[0x14];
};

struct GroundPart {
    char pad0[0x80];
    float phase;
    char pad84[0xc0 - 0x84];
    unsigned char fC0;
    char padC1[3];
    float fC4;
    char padC8[8];
    float fD0;
    char padD4[0xf0 - 0xd4];
    GroundSlot slots[2];
    int lo;
    int hi;
};

struct GroundItem {
    char pad0[4];
    unsigned char active;
    char pad5[0x20 - 5];
    GroundPart sub;
};

struct GroundObject {
    char pad0[0x80];
    float phase;
};

struct GroundItems {
    GroundItem **data;
    unsigned count;
    GroundItem *operator[](unsigned index) const { return data[index]; }
};

struct GroundUpdate {
    int unk0;
    GroundObject *object;
    unsigned char flag8;
    char pad9[0x148 - 9];
    GroundItems items;
    char pad150[0xd1c - 0x150];
    unsigned char flagD1C;
};

extern "C" {
extern const float DAT_002dc060;
unsigned char FUN_00057b58(float, GroundPart *, int, int);
void FUN_00058ddc(GroundPart *, int, int);
void FUN_00058ec4(GroundPart *, float, int);
void FUN_00059084(GroundPart *, int);
void FUN_00059174(GroundPart *);
void FUN_0005f0d8(void *);
}

static inline bool AnyGroundSlot(GroundItem *it)
{
    GroundPart *s = &it->sub;
    for (int j = s->lo; j <= s->hi; j++)
        if (s->slots[j].unk1c != 0.0f)
            return true;
    return false;
}

extern "C" void FUN_00145cfc(GroundUpdate *self)
{
    float step = 1.0f;
    const float period = 600.0f;
    if (self->flagD1C != 0) {
        FUN_0005f0d8(self->object);
        GroundObject *o = self->object;
        float t = o->phase + step;
        float lim = DAT_002dc060;
        if (t >= lim)
            t -= lim;
        o->phase = t;
    }
    if (self->flag8 != 0)
        FUN_0005f0d8(self->object);
    int i = 0;
    if (self->items.count != 0) {
        do {
            GroundItem *it = self->items[i];
            GroundPart *s;
            /* Reset an empty active part, update other active parts, and advance every phase. */
            if (it->active != 0 && !AnyGroundSlot(it)) {
                FUN_00057b58(0.0f, &it->sub, 0, 0);
                s = &self->items[i]->sub;
                FUN_00058ddc(s, 1, -1);
                s->fC0 = 1;
                s = &self->items[i]->sub;
                FUN_00058ec4(s, 1.0f, -1);
                s->fC4 = 1.0f;
                s = &self->items[i]->sub;
                FUN_00059084(s, -1);
                s->fD0 = s->fC4;
            } else if (it->active != 0) {
                s = &it->sub;
                FUN_00059174(s);
                FUN_0005f0d8(s);
            }
            float phase = self->items[i]->sub.phase;
            phase += step;
            if (phase >= period)
                phase -= period;
            self->items[i]->sub.phase = phase;
            i++;
        } while (i < self->items.count);
    }
}

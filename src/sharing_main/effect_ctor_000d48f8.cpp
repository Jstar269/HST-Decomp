/* HSTMATCH module=hstp_trans_main.prx start=0x000d48f8 end=0x000d4b28 symbol=FUN_000d48f8 lang=c++ */
/* Clone of src/eboot/effect_ctor_000d0cfc.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lanes sx1 and terraflex); exact match verified; names and types await human review. */
/* Constructor of the swing trail effect: empty lists, then the default tables of colours and settings. */
struct Tag {};
enum { ROW_COUNT = 2, INITIAL_ITEMS = 16 };

struct Vec {
    int *data;
    unsigned size;
    unsigned cap;
    Vec() : data(0), size(0), cap(0) {}
    void shrink(int n) { size -= n; }
    void clear() { shrink(size); }
    void reserve(unsigned n, Tag);
};
struct Quad {
    float x, y, z, w;
    Quad &operator=(const Quad &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};
struct Settings {
    unsigned char flag;     /* 0x00 */
    short unk02;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    short unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    int unk30;
    short unk34;
    int unk38;
};
struct EffectBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void Reset();
};
struct Effect : EffectBase {
    char pad04[0x84 - 0x04];
    Settings settings;      /* 0x84 */
    char padc0[0xc8 - 0xc0];
    Vec list;               /* 0xc8 */
    char padd4[0xe0 - 0xd4];
    Quad color[10];                    /* 0xe0 */
    Vec points;             /* 0x180 */
    char pad18c[0x198 - 0x18c];
    unsigned char unk198;
    int unk19c;
    char pad1a0[0x1a8 - 0x1a0];
    Vec items;              /* 0x1a8 */
    Vec free;               /* 0x1b4 */
    unsigned char unk1c0;
    int unk1c4;
    char pad1c8[0x1cc - 0x1c8];
    int unk1cc;
};
extern "C" {
extern const Settings DAT_002d06cc;
extern Quad DAT_002d0710[10];
extern const void *DAT_003b076c[];
void FUN_000d9170(Vec *self, unsigned count);
void FUN_000ea194(Effect *self);
}
inline void Vec::reserve(unsigned n, Tag)
{
    if (cap < n)
        FUN_000d9170(this, n);
}
inline void Zero(Vec &v) { v.data = 0; v.size = 0; v.cap = 0; }

extern "C" Effect *FUN_000d48f8(Effect *self)
{
    FUN_000ea194(self);
    *(const void ***)self = DAT_003b076c;
    Zero(self->list);
    Zero(self->points);
    self->unk198 = 0;
    self->unk19c = 0;
    Vec &items = self->items;
    Zero(items);
    Zero(self->free);
    self->unk1c0 = 0;
    self->unk1c4 = 0;
    self->unk1cc = 0;
    self->list.clear();
    items.reserve(INITIAL_ITEMS, Tag());
    self->Reset();
    for (int i = 0; i < 10; i++)
        self->color[i] = DAT_002d0710[i];
    self->settings = DAT_002d06cc;
    return self;
}

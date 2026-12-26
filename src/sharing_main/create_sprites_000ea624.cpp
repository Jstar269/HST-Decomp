/* HSTMATCH module=hstp_trans_main.prx start=0x000ea624 end=0x000ea80c symbol=FUN_000ea624 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s1, Sonnet 5.6); exact match verified; names and types await human review. */
extern "C" void FUN_000e5ac0(const char *, ...);
extern "C" const char DAT_0037d8c4[], DAT_0037d934[], DAT_0037d8f8[];
struct Vec4_000ea624 {
    float x, y, z, w;
    Vec4_000ea624() {}
    Vec4_000ea624(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};
struct Sprite_000ea624 {
    virtual ~Sprite_000ea624();
    char pad_04[0xb0 - 4];
    Vec4_000ea624 color;
    void SetColor(Vec4_000ea624 c) { color = c; }
};
struct Self_000ea624 {
    char pad_00[0x40];
    Sprite_000ea624 *first;
    Sprite_000ea624 *second;
    char pad_48[0x80 - 0x48];
    int unk_80;
};
extern "C" void *FUN_00000bcc(unsigned);
extern "C" Sprite_000ea624 *FUN_000e8274(void *, Self_000ea624 *, int, int);
extern "C" void FUN_0001ef34(Self_000ea624 *, Sprite_000ea624 *);
static inline Sprite_000ea624 *Make_000ea624(Self_000ea624 *self, int image, int extra)
{
    void *m = FUN_00000bcc(192);
    Sprite_000ea624 *s = (Sprite_000ea624 *)m;
    if (m != 0)
        s = FUN_000e8274(m, self, image, extra);
    return s;
}
static inline void Release_000ea624(Sprite_000ea624 *&p)
{
    if (p) {
        delete p;
        p = 0;
    }
}
extern "C" void FUN_000ea624(Self_000ea624 *self, int a, int b, int c)
{
    if (self->first)
        Release_000ea624(self->first);
    if (self->second)
        Release_000ea624(self->second);
    self->first = Make_000ea624(self, a, c);
    self->first->SetColor(Vec4_000ea624(128.0f, 128.0f, 128.0f, 128.0f));
    self->second = Make_000ea624(self, b, c);
    self->second->SetColor(Vec4_000ea624(128.0f, 128.0f, 128.0f, 128.0f));
    if (!self->first) {
        FUN_000e5ac0(DAT_0037d8c4, DAT_0037d934, DAT_0037d8f8, 1250);
        for (;;) {}
    }
    FUN_0001ef34(self, self->first);
    FUN_0001ef34(self, self->second);
    self->unk_80 = 0;
}

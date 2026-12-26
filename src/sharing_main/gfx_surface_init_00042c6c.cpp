/* HSTMATCH module=hstp_trans_main.prx start=0x00042c6c end=0x00042ee8 symbol=FUN_00042c6c lang=c++ rodata=0x002cbec8 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
struct Info {
    char pad0[0x50];
    unsigned short w;
    unsigned short h;
    char pad54[0x108 - 0x54];
};

struct Gfx {
    char pad0[0x19088];
    int ctx;
    int surf;
    int ext;
    int m29094;
    int w;
    int h;
    int count;
    char pad290a4[0x190b4 - 0x190a4];
    int totalW;
    int totalH;
};

extern "C" {
extern const char DAT_00375690[];
extern const char DAT_00375704[];
extern const char DAT_003756c4[];
extern unsigned int DAT_003eaae0;
extern char DAT_003756d4[];
extern char DAT_00371f50[];
int FUN_002c7868(int, int, int, int *);
int FUN_002c7840(int, Info *);
int FUN_002c7870(int, const char *, int, int *);
void FUN_00042c40(const char *, ...);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00042c40(DAT_00375690, txt, DAT_003756c4, line); for (;;) {} } } while (0)

extern "C" void FUN_00042c6c(Gfx *self)
{
    int type = 0;
    switch (DAT_003eaae0) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        type = 9;
        break;
    case 9:
        type = 17;
        break;
    case 10:
        break;
    }
    int err;
    Info info;
    self->surf = FUN_002c7868(self->ctx, type, 0, &err);
    if (err)
        FUN_00042c40(DAT_003756d4, err);
    HST_ASSERT(err == 0, DAT_00375704, 515);
    err = FUN_002c7840(self->surf, &info);
    if (err)
        FUN_00042c40(DAT_003756d4, err);
    HST_ASSERT(err == 0, DAT_00375704, 521);
    switch (DAT_003eaae0) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        self->ext = FUN_002c7870(self->ctx, DAT_00371f50, 8680, &err);
        if (err)
            FUN_00042c40(DAT_003756d4, err);
        HST_ASSERT(err == 0, DAT_00375704, 550);
        self->m29094 = 0;
        break;
    default:
        self->ext = 0;
        self->m29094 = 0;
        break;
    }
    self->w = info.w;
    self->w = (self->w + 3) / 4 * 4;
    self->h = info.h;
    self->count = (self->totalW / self->w) * (self->totalH / self->h);
}

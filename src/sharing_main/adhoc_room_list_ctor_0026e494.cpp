/* HSTMATCH module=hstp_trans_main.prx start=0x0026e494 end=0x0026e5f8 symbol=FUN_0026e494 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; names and types await human review. */
struct SpriteItem {
    char pad[0x48];
};

struct GlobalCtx {
    char pad00[0x40];
    void *unk40;
};

struct HudFade {
    char pad00[0x0c];
    int unk0c;
    char pad10[0x52 - 0x10];
    unsigned char unk52;
};

struct RoomList {
    void *vtable;
    char pad04[0x3c - 4];
    void *unk3c;
    void *unk40;
    void *unk44;
    void *unk48;
    SpriteItem *sprites;
};

extern "C" {
extern char DAT_003b2c68;
extern GlobalCtx *DAT_003e1a08;
extern char DAT_003b7ebc[];
extern char DAT_003a6668[];
extern char DAT_003eaad8[];
extern char DAT_003a6680[];
extern char DAT_003a66a8[];
extern unsigned char DAT_003eaaf6;
extern HudFade *DAT_003daec4;
void FUN_0001ec44(RoomList *);
void FUN_0001c684(void *, int, const char *);
void FUN_001c0e00(void *, int);
void *FUN_00000bcc(unsigned int);
void *FUN_0026c924(void *);
void *FUN_00000a90(unsigned int);
void *FUN_000008d8(void *, void *, void *, int, int);
void FUN_000518d4();
void FUN_000519d4();
void FUN_00051ad8(SpriteItem *, const char *, int);
void FUN_00051d38(SpriteItem *, float);
void FUN_0001c73c(void *);
void FUN_0026e73c(RoomList *, int);
void FUN_002924a0(void *);
void FUN_001c21b8(void *, int);
void FUN_001c1f44(void *, int);
}

extern "C" RoomList *FUN_0026e494(RoomList *self)
{
    FUN_0001ec44(self);
    self->vtable = &DAT_003b2c68;
    self->unk3c = DAT_003e1a08->unk40;
    self->unk40 = 0;
    self->unk44 = 0;
    self->unk48 = 0;
    self->sprites = 0;
    FUN_0001c684(DAT_003b7ebc, 1, DAT_003a6668);
    FUN_001c0e00(DAT_003eaad8, 0);
    void *p = FUN_00000bcc(0x3cc);
    if (p != 0)
        p = FUN_0026c924(p);
    self->unk40 = p;
    SpriteItem *arr = (SpriteItem *)FUN_000008d8(FUN_00000a90(0xa0), (void *)FUN_000518d4, (void *)FUN_000519d4, 0x48, 2);
    self->sprites = arr;
    FUN_00051ad8(&arr[0], DAT_003a6680, 0);
    FUN_00051d38(&self->sprites[0], 0.0f);
    FUN_00051ad8(&self->sprites[1], DAT_003a66a8, 0);
    FUN_00051d38(&self->sprites[1], 0.0f);
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0026e73c(self, 0);
    FUN_002924a0(self->unk3c);
    DAT_003eaaf6 = 1;
    FUN_001c21b8(DAT_003eaad8, 1);
    FUN_001c1f44(DAT_003eaad8, 1);
    HudFade *f = DAT_003daec4;
    f->unk0c = 0;
    f->unk52 = 0;
    return self;
}

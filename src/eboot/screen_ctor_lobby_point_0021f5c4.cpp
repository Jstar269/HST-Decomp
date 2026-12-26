/* HSTMATCH module=EBOOT.BIN start=0x0021f5c4 end=0x0021f750 symbol=FUN_0021f5c4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane p1, Claude Sonnet 5.6); exact match verified; names and types await human review. */

#include "hst/screen_part.h"

/* The object that shows the screen's sparkle effect; slot 2 of its virtual interface opens a model file. */
struct EffectModel {
    virtual void v0();
    virtual void v1();
    virtual int Open(const char *path, const char *directory, int a, int b, int c, int mode);
};

/* The screen object built here. */
struct LobbyPointScreen {
    void *vtable;            /* 0x00 */
    char pad04[0x51];
    unsigned char unk55;     /* 0x55 */
    char pad56[2];
    int unk58;               /* 0x58 */
    int unk5c;               /* 0x5c */
    int unk60;               /* 0x60 */
    int layer[1];            /* 0x64 layers loaded from the layout */
    PartList<9> part;        /* 0x68 */
    EffectModel *effect;     /* 0x8c */
};

extern "C" {
extern char DAT_00309704[];          /* this screen's virtual table */
extern char DAT_002f0a68[];          /* layout file "data/menu/lobby/lobbyinpane/pointlay.lay" */
extern float DAT_002eff88;
extern char DAT_002f0a94[];          /* directory "data/menu/lobby/lobby_kiraobj/" */
extern char DAT_002f0ab4[];          /* model file name format */
extern char DAT_002f0ad0[];          /* animation file name format */
extern const char *DAT_002f0960[1];  /* layer names */
extern PartDesc DAT_002f09f0[9];
void FUN_00102e38(LobbyPointScreen *);
void FUN_00104118(LobbyPointScreen *, const char *, int);
void FUN_00103540(LobbyPointScreen *, float);
void FUN_000143b0(char *, const char *, ...);  /* formats into a buffer */
void *FUN_00000bcc(unsigned int);              /* operator new */
EffectModel *FUN_00056b98(void *);
void FUN_000573a0(EffectModel *, int, const char *, int, int);
int FUN_001039d8(LobbyPointScreen *, const char *, int);
LayoutPart *FUN_001026b8(int, int);
void FUN_0021fb38(LobbyPointScreen *);
}

/* Constructor of the lobby's point screen: loads the layout, the sparkle model with its animation, the layer
   and nine parts. */
extern "C" LobbyPointScreen *FUN_0021f5c4(LobbyPointScreen *self)
{
    char path[128];
    char directory[128];
    int i;

    FUN_00102e38(self);
    self->vtable = DAT_00309704;
    self->effect = 0;
    FUN_00104118(self, DAT_002f0a68, 0);
    FUN_00103540(self, DAT_002eff88);
    FUN_000143b0(directory, DAT_002f0a94);
    FUN_000143b0(path, DAT_002f0ab4, directory);
    void *memory = FUN_00000bcc(0x1b0);
    EffectModel *effect = (EffectModel *)memory;
    if (effect != 0) {
        effect = FUN_00056b98(effect);
    }
    self->effect = effect;
    effect->Open(path, directory, 0, 0, 0, 3);
    FUN_000143b0(path, DAT_002f0ad0, directory);
    FUN_000573a0(self->effect, 0, path, 0, 0);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002f0960[i], 0);
    }
    for (i = 0; i < 9; i++) {
        PartDesc *desc = &DAT_002f09f0[i];
        LayoutPart *part = FUN_001026b8(self->layer[desc->layer], desc->id);

        self->part[i] = part;
        desc->handle = part->handle;
    }
    self->unk60 = -1;
    self->unk58 = 0;
    self->unk5c = 0;
    self->unk55 = 0;
    FUN_0021fb38(self);
    return self;
}

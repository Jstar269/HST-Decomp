/* HSTMATCH module=hstp_trans_main.prx start=0x0022eb38 end=0x0022ecc4 symbol=FUN_0022eb38 lang=c++ */
/* Twin of src/eboot/screen_ctor_lobby_point_0021f5c4.cpp with the Sharing module's addresses (lane p1, Claude Sonnet 5.6); exact match verified; names and types await human review. */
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
extern char DAT_003b29d0[];          /* this screen's virtual table */
extern char DAT_00398e34[];          /* layout file "data/menu/lobby/lobbyinpane/pointlay.lay" */
extern float DAT_00398354;
extern char DAT_00398e60[];          /* directory "data/menu/lobby/lobby_kiraobj/" */
extern char DAT_00398e80[];          /* model file name format */
extern char DAT_00398e9c[];          /* animation file name format */
extern const char *DAT_00398d2c[1];  /* layer names */
extern PartDesc DAT_00398dbc[9];
void FUN_0010873c(LobbyPointScreen *);
void FUN_00109a44(LobbyPointScreen *, const char *, int);
void FUN_00108e6c(LobbyPointScreen *, float);
void FUN_000143b0(char *, const char *, ...);  /* formats into a buffer */
void *FUN_00000bcc(unsigned int);              /* operator new */
EffectModel *FUN_000577ec(void *);
void FUN_00057ff4(EffectModel *, int, const char *, int, int);
int FUN_00109304(LobbyPointScreen *, const char *, int);
LayoutPart *FUN_00108124(int, int);
void FUN_0022f0ac(LobbyPointScreen *);
}

/* Constructor of the lobby's point screen: loads the layout, the sparkle model with its animation, the layer
   and nine parts. */
extern "C" LobbyPointScreen *FUN_0022eb38(LobbyPointScreen *self)
{
    char path[128];
    char directory[128];
    int i;

    FUN_0010873c(self);
    self->vtable = DAT_003b29d0;
    self->effect = 0;
    FUN_00109a44(self, DAT_00398e34, 0);
    FUN_00108e6c(self, DAT_00398354);
    FUN_000143b0(directory, DAT_00398e60);
    FUN_000143b0(path, DAT_00398e80, directory);
    void *memory = FUN_00000bcc(0x1b0);
    EffectModel *effect = (EffectModel *)memory;
    if (effect != 0) {
        effect = FUN_000577ec(effect);
    }
    self->effect = effect;
    effect->Open(path, directory, 0, 0, 0, 3);
    FUN_000143b0(path, DAT_00398e9c, directory);
    FUN_00057ff4(self->effect, 0, path, 0, 0);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_00109304(self, DAT_00398d2c[i], 0);
    }
    for (i = 0; i < 9; i++) {
        PartDesc *desc = &DAT_00398dbc[i];
        LayoutPart *part = FUN_00108124(self->layer[desc->layer], desc->id);

        self->part[i] = part;
        desc->handle = part->handle;
    }
    self->unk60 = -1;
    self->unk58 = 0;
    self->unk5c = 0;
    self->unk55 = 0;
    FUN_0022f0ac(self);
    return self;
}

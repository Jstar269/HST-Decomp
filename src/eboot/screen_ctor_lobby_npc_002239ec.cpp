/* HSTMATCH module=EBOOT.BIN start=0x002239ec end=0x00223ba0 symbol=FUN_002239ec lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane p1, Claude Sonnet 5.6); exact match verified; names and types await human review. */

#include "hst/screen_part.h"

/* A colour or vector of four floats. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
} __attribute__((aligned(16)));

/* The drawn sprite of a layout part. */
struct Sprite {
    char pad00[0x118];
    unsigned int color;      /* 0x118 */
    char pad11c[4];
    Vec4 tint;               /* 0x120 */
};

/* A layer of the layout; slot 5 of its virtual interface takes a state. */
struct Layer {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void SetState(int state);
};

/* The screen object built here. */
struct LobbyNpcScreen {
    void *vtable;            /* 0x00 */
    char pad04[0x54];
    Layer *layer[1];         /* 0x58 layers loaded from the layout */
    PartList<6> part;        /* 0x5c */
    Sprite *cursor[1];       /* 0x74 sprite of the highlighted part */
    char pad78[0xa8 - 0x78];
    int unka8;               /* 0xa8 */
    int unkac;               /* 0xac */
    int unkb0;               /* 0xb0 */
};

/* The screen's virtual interface; slot 1 is called once it is set up. */
struct ScreenVirtual {
    virtual void v0();
    virtual void Refresh();
};

extern "C" {
extern char DAT_00309644[];          /* this screen's virtual table */
extern char DAT_002f10b8[];          /* layout file "data/menu/lobby/lobby_npc/lobbynpclayout.lay" */
extern float DAT_002eff88;
extern int DAT_00310fc4;
extern const char *DAT_002f101c[1];  /* layer names */
extern short DAT_002f10b4;
extern PartDesc DAT_002f1068[6];
extern int DAT_0034a284[1];
void FUN_00102e38(LobbyNpcScreen *);
void FUN_00104118(LobbyNpcScreen *, const char *, int);
void FUN_00103540(LobbyNpcScreen *, float);
void FUN_00042ff4(int, float);
Layer *FUN_001039d8(LobbyNpcScreen *, const char *, int);
LayoutPart *FUN_001026b8(Layer *, int);
void FUN_00022498(Vec4 *, const Vec4 *, float);
}

static inline Vec4 operator*(const Vec4 &v, float scale)
{
    Vec4 result;
    FUN_00022498(&result, &v, scale);
    return result;
}

/* Constructor of the lobby's NPC screen: loads the layout, its layer and six parts, and gives the
   highlighted part's sprite its colour. */
extern "C" LobbyNpcScreen *FUN_002239ec(LobbyNpcScreen *self)
{
    int i;

    FUN_00102e38(self);
    self->vtable = DAT_00309644;
    FUN_00104118(self, DAT_002f10b8, 1);
    FUN_00103540(self, DAT_002eff88);
    FUN_00042ff4(DAT_00310fc4, 100000.0f);
    for (i = 0; i < 1; i++) {
        Layer *layer = self->layer[i] = FUN_001039d8(self, DAT_002f101c[i], 0);
        layer->SetState(DAT_002f10b4);
    }
    for (i = 0; i < 6; i++) {
        PartDesc *desc = &DAT_002f1068[i];
        LayoutPart *part = FUN_001026b8(self->layer[desc->layer], desc->id);

        self->part[i] = part;
        desc->handle = part->handle;
    }
    for (i = 0; i < 1; i++) {
        int marked = DAT_0034a284[i];
        Sprite *sprite = self->part[marked]->sprite;

        self->cursor[i] = sprite;
        sprite->color = 0x80808080;
        sprite->tint = Vec4(128.0f, 128.0f, 128.0f, 128.0f) * 0.008f;
    }
    self->unka8 = self->part[0]->unk04;
    self->unkac = self->part[1]->unk04;
    self->unkb0 = self->part[4]->unk04;
    ((ScreenVirtual *)self)->Refresh();
    return self;
}

/* HSTMATCH module=hstp_trans_main.prx start=0x00232f60 end=0x00233114 symbol=FUN_00232f60 lang=c++ */
/* Twin of src/eboot/screen_ctor_lobby_npc_002239ec.cpp with the Sharing module's addresses (lane p1, Claude Sonnet 5.6); exact match verified; names and types await human review. */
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
extern char DAT_003b2910[];          /* this screen's virtual table */
extern char DAT_00399484[];          /* layout file "data/menu/lobby/lobby_npc/lobbynpclayout.lay" */
extern float DAT_00398354;
extern int DAT_003ba2c4;
extern const char *DAT_003993e8[1];  /* layer names */
extern short DAT_00399480;
extern PartDesc DAT_00399434[6];
extern int DAT_003f35b4[1];
void FUN_0010873c(LobbyNpcScreen *);
void FUN_00109a44(LobbyNpcScreen *, const char *, int);
void FUN_00108e6c(LobbyNpcScreen *, float);
void FUN_000430d8(int, float);
Layer *FUN_00109304(LobbyNpcScreen *, const char *, int);
LayoutPart *FUN_00108124(Layer *, int);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
}

static inline Vec4 operator*(const Vec4 &v, float scale)
{
    Vec4 result;
    FUN_000224c0(&result, &v, scale);
    return result;
}

/* Constructor of the lobby's NPC screen: loads the layout, its layer and six parts, and gives the
   highlighted part's sprite its colour. */
extern "C" LobbyNpcScreen *FUN_00232f60(LobbyNpcScreen *self)
{
    int i;

    FUN_0010873c(self);
    self->vtable = DAT_003b2910;
    FUN_00109a44(self, DAT_00399484, 1);
    FUN_00108e6c(self, DAT_00398354);
    FUN_000430d8(DAT_003ba2c4, 100000.0f);
    for (i = 0; i < 1; i++) {
        Layer *layer = self->layer[i] = FUN_00109304(self, DAT_003993e8[i], 0);
        layer->SetState(DAT_00399480);
    }
    for (i = 0; i < 6; i++) {
        PartDesc *desc = &DAT_00399434[i];
        LayoutPart *part = FUN_00108124(self->layer[desc->layer], desc->id);

        self->part[i] = part;
        desc->handle = part->handle;
    }
    for (i = 0; i < 1; i++) {
        int marked = DAT_003f35b4[i];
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

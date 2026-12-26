/* HSTMATCH module=hstp_trans_main.prx start=0x00200668 end=0x002009a8 symbol=FUN_00200668 lang=c++ */
/* Reconstruction by an AI agent: port of result_screen_update_001f2264.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Slot {
    unsigned char done;
    char pad[0x120 - 1];
};

struct Pos {
    char pad[0x60];
    float x;
    float y;
};

struct Layer {
    Pos *pos;
};

struct Ctx {
    char pad[4];
    Layer *layer;
    char pad08[0x74 - 8];
    float sx;
    float sy;
};

struct Fade {
    char pad[0xc];
    float level;
};

struct Board {
    char pad[0x98];
    unsigned char shown;
};

struct Screen {
    char pad00[0x44];
    int started;
    char pad48[0x3cc - 0x48];
    int slot;
    char pad3d0[0x510 - 0x3d0];
    void *view;
    char pad514[0x560 - 0x514];
    void *effect;
    char pad564[0x584 - 0x564];
    Board *board;
    char pad588[0x5a0 - 0x588];
    unsigned char win;
    unsigned char draw;
    unsigned char skip;
    char pad5a3[0x819c - 0x5a3];
    int state;
    int count;
};

extern "C" {
extern Slot DAT_003eabf4[];
extern void *DAT_003ea914;
extern Ctx *DAT_003ea8ec;
extern Fade *DAT_003daec4;
void FUN_001f5dd8(void *);
void FUN_00208a44(Screen *);
void FUN_00209128(Screen *);
void FUN_00201c30(Screen *);
void FUN_0020de38(void);
void FUN_001ef838(void *);
void FUN_0019cdc8(void *, int);
int FUN_0019cf34(void *);
void FUN_000649e4(float, Fade *, int);
void FUN_00064ad8(float, Fade *, int);
void FUN_00203184(Screen *);
void FUN_001ee980(void *);
void FUN_00225de4(void *);
void FUN_00202778(Screen *);
void FUN_001eec00(void *, int);
void FUN_001f08bc(void *);
void FUN_001f5e54(void *);
void FUN_002031c4(Screen *);
void FUN_00202dcc(Screen *);
}

static inline void SetPos(float y)
{
    Ctx *c = DAT_003ea8ec;
    c->layer->pos->x = 240.0f;
    c->layer->pos->y = y;
}

extern "C" void FUN_00200668(Screen *self)
{
    if (self->started == 0) {
        FUN_001f5dd8(self->view);
        bool fresh = true;
        if (DAT_003eabf4[self->slot].done != 0)
            fresh = false;
        if (fresh) {
            FUN_00208a44(self);
            FUN_00209128(self);
        }
        if (self->skip != 0 || !fresh) {
            FUN_00201c30(self);
            self->state = 2;
            self->count = 0;
        } else {
            FUN_0020de38();
            FUN_001ef838(self->view);
            FUN_0019cdc8(DAT_003ea914, 3);
            FUN_0020de38();
            SetPos(168.0f);
            self->state = 0;
            self->count = 0;
        }
    }
    switch (self->state) {
    case 0:
        self->state = 1;
        self->count = 0;
        break;
    case 1:
        if (FUN_0019cf34(DAT_003ea914) != 0) {
            Ctx *c = DAT_003ea8ec;
            if (c != 0) {
                c->sx = 1.0f;
                c->sy = 1.0f;
                SetPos(136.0f);
            }
            if (self->win != 0 || self->draw != 0) {
                FUN_000649e4(65535.0f, DAT_003daec4, 5);
                self->state = 3;
                self->count = 0;
            } else {
                FUN_00201c30(self);
                self->state = 2;
                self->count = 0;
            }
        }
        break;
    case 2:
        break;
    case 3:
        self->count++;
        if (DAT_003daec4->level == 0.0f && self->count > 6) {
            FUN_00203184(self);
            FUN_001ee980(self->view);
            self->board->shown = 1;
            FUN_00201c30(self);
            FUN_00225de4(self->effect);
            FUN_0020de38();
            self->state = 2;
            self->count = 0;
            FUN_00064ad8(65535.0f, DAT_003daec4, 5);
            FUN_00202778(self);
            FUN_001eec00(self->view, 2);
            FUN_001f08bc(self->view);
            FUN_001f5e54(self->view);
        }
        break;
    }
    FUN_002031c4(self);
    FUN_00202dcc(self);
}

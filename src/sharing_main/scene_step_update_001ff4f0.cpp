/* HSTMATCH module=hstp_trans_main.prx start=0x001ff4f0 end=0x001ff8a8 symbol=FUN_001ff4f0 lang=c++ */
/* Reconstruction by an AI agent: port of scene_step_update_001f10ec.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Bits {
    signed char lo : 2;
    signed char mode : 2;
    signed char hi : 4;
};

struct Config {
    char pad[0x8b];
    Bits bits;
};

struct View {
    char pad[0x1b30];
    int state;
};

struct Entry {
    int kind;
    int arg;
    unsigned char flag;
};

struct Scene {
    char pad0[0x44];
    int started;
    char pad1[0x3c4 - 0x48];
    int f3c4;
    char pad2[0x510 - 0x3c8];
    View *view;
    char pad3[0x58c - 0x514];
    unsigned char busy;
    char pad4[0x5b8 - 0x58d];
    int sound;
    char pad5[0x12dc - 0x5bc];
    int state;
    Entry entries[10];
    int pad1358;
    int sel;
    int count;
    unsigned char is5;
};

extern "C" {
extern char DAT_003eaad8[];
extern Config *DAT_003751d4;
extern int DAT_00396800;
extern int DAT_00396804;
void FUN_00202b14(Scene *, int);
void FUN_00203440(Scene *, int);
void FUN_001eec00(View *, int);
void FUN_001f0be4(View *);
void FUN_001f4168(View *, int, int, unsigned char);
void FUN_001f5214(View *, int);
int FUN_001c0bb0(void *, int);
void FUN_001f4334(View *, unsigned char);
void FUN_001f52f8(View *);
void FUN_001f0b34(View *);
int FUN_001f5358(View *);
void FUN_00202a7c(Scene *, int);
int FUN_001f5300(View *);
void FUN_001bfc3c(void *, int);
void FUN_001ff3b8(Scene *);
void FUN_002031c4(Scene *);
void FUN_00202d34(Scene *);
}

inline bool Active(View *o)
{
    switch (o->state) {
    case 1:
    case 2:
    case 3:
        return true;
    }
    return false;
}

inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

inline void Leave(Scene *self)
{
    bool go;
    if (self->busy != 0)
        go = false;
    else
        go = DAT_003751d4->bits.mode == 0;
    if (go) {
        FUN_001bfc3c(DAT_003eaad8, 3);
        FUN_001ff3b8(self);
    }
}

extern "C" void FUN_001ff4f0(Scene *self)
{
    if (self->started == 0) {
        self->state = 1;
        self->count = 0;
        FUN_00202b14(self, 0);
        FUN_00203440(self, self->f3c4);
        FUN_001eec00(self->view, 2);
        FUN_001f0be4(self->view);
        if (self->entries[self->sel].kind != 5)
            self->is5 = 0;
        else
            self->is5 = 1;
        FUN_001f4168(self->view, self->entries[self->sel].kind, self->entries[self->sel].arg,
                     self->entries[self->sel].flag);
        FUN_001f5214(self->view, self->entries[self->sel].kind);
        if (self->entries[self->sel].flag != 0)
            self->sound = FUN_001c0bb0(DAT_003eaad8, 13);
        else
            self->sound = FUN_001c0bb0(DAT_003eaad8, 12);
    }
    switch (self->state) {
    case 1:
        if (++self->count == 5)
            FUN_001f4334(self->view, self->is5);
        if (self->count > 30) {
            self->state = 2;
            self->count = 0;
        }
        break;
    case 2:
        self->count++;
        self->count = Clamp(self->count, DAT_00396800, DAT_00396804);
        if (self->count == 6) {
            if (Active(self->view))
                FUN_001f52f8(self->view);
        }
        if (self->count == 10) {
            if (!Active(self->view))
                FUN_001f0b34(self->view);
        }
        if (Active(self->view)) {
            if (FUN_001f5358(self->view))
                FUN_00202a7c(self, 0);
            if (self->count > 10 && FUN_001f5300(self->view)) {
                FUN_001f0b34(self->view);
                Leave(self);
            }
        } else if (self->count > 10) {
            Leave(self);
        }
        break;
    }
    FUN_002031c4(self);
    FUN_00202d34(self);
}

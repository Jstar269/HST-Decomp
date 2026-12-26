/* HSTMATCH module=EBOOT.BIN start=0x002a9540 end=0x002a9950 symbol=FUN_002a9540 lang=c++ bss=0x0034b4c8 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
    Mat4(const Mat4 &o)
    {
        r0.x = o.r0.x; r0.y = o.r0.y; r0.z = o.r0.z; r0.w = o.r0.w;
        r1.x = o.r1.x; r1.y = o.r1.y; r1.z = o.r1.z; r1.w = o.r1.w;
        r2.x = o.r2.x; r2.y = o.r2.y; r2.z = o.r2.z; r2.w = o.r2.w;
        r3.x = o.r3.x; r3.y = o.r3.y; r3.z = o.r3.z; r3.w = o.r3.w;
    }
};

struct Model;

struct Loader {
    virtual ~Loader();
    char pad04[0xdc];
};

struct Alloc {};

extern "C" {
void *FUN_00000bcc(unsigned size);
void FUN_00000a00(void *);
int FUN_00049094(int);
Loader *FUN_00091830(void *);
void FUN_00091c48(Loader *, int level);
void FUN_00055e48(Model *, int);
void FUN_000b42f8(void *, int);
void FUN_00057b58(Model *, int, int, float);
void FUN_00058ddc(Model *, int, int);
void FUN_00058ec4(Model *, int, float);
void FUN_00059084(Model *, int);
void FUN_000550ec(Model *, float percent);
void FUN_00055044(Model *, const Mat4 *);
void FUN_0004d278(Mat4 *, const Mat4 *, float);
void FUN_0004d2cc(Mat4 *, const Mat4 *, float);
void FUN_0004d320(Mat4 *, const Mat4 *, float);
void FUN_001fe0f4(int);
void FUN_001fe0e8(int);
extern const Mat4 DAT_002bc410;         /* identity */
extern float DAT_0034b4e0;
extern float DAT_00302be8;
extern float DAT_0034b4e4;
extern float DAT_00302be4;
}

struct ModelList {
    Model **data;
    unsigned size;
    int cap;
    ~ModelList() { if (this != 0) FUN_000b42f8(this, 0); }
    void shrink(int n, Alloc) { size -= n; }
    void clear() { shrink(size, Alloc()); }
};

/* One shown player: the loader of the character and the models built from it. */
struct ShownPlayer {
    Loader *loader;                     /* 0x00 */
    ModelList models;                   /* 0x04 */
    int unk10;
    int unk14;
    unsigned char unk18;
    unsigned char hidden;               /* 0x19 */
    unsigned char active;               /* 0x1a */
    int unk1c;

    ShownPlayer()
    {
        loader = 0;
        models.data = 0;
        models.size = 0;
        models.cap = 0;
        unk10 = 0;
        hidden = 0;
        active = 1;
        unk14 = 0;
        unk18 = 0;
        unk1c = 0;
        Loader *p = (Loader *)FUN_00000bcc(0xe0);
        if (p)
            p = FUN_00091830(p);
        loader = p;
        FUN_00091c48(p, -1);
    }
    ~ShownPlayer()
    {
        FUN_00049094(1);
        if (loader) {
            delete loader;
            loader = 0;
        }
        for (unsigned i = 0; i < models.size; i++) {
            if (models.data[i]) {
                FUN_00055e48(models.data[i], 1);
                models.data[i] = 0;
            }
        }
        models.clear();
    }
};

inline void *operator new(unsigned, void *p) { return p; }

struct PlayerScreen {
    char pad0000[0x30c6];
    unsigned char unk30c6;
    char pad30c7[0x30e4 - 0x30c7];
    int *selected;                      /* 0x30e4 */
    int *unk30e8;                       /* 0x30e8 */
    char pad30ec[0x3104 - 0x30ec];
    ShownPlayer *players[4];            /* 0x3104 */
    unsigned char unk3114;
    int unk3118;                        /* 0x3118 */
    Model *model;                       /* 0x311c */
};

inline float radians(float deg) { return 0.017453292f * deg; }

/* Put the shared model at its place and build the four players again. */
extern "C" void FUN_002a9540(PlayerScreen *self)
{
    if (self->selected != 0 && self->selected == self->unk30e8) {
        self->unk3114 = 0;
        self->unk3118 = *self->selected;
        return;
    }
    if (self->unk3114)
        return;
    self->unk30c6 = 0;
    self->unk3114 = 1;
    self->unk3118 = 0;
    if (self->model) {
        FUN_00057b58(self->model, 0, 0, 0.0f);
        FUN_00058ddc(self->model, 1, -1);
        FUN_00058ec4(self->model, -1, 1.0f);
        FUN_00059084(self->model, -1);
        Mat4 m = DAT_002bc410;
        static Vec4 pos(-0.025f, 0.09f, 1.0f, 1.0f);
        FUN_0004d278(&m, &m, radians(DAT_0034b4e0));
        FUN_0004d2cc(&m, &m, radians(DAT_00302be8));
        FUN_0004d320(&m, &m, radians(DAT_0034b4e4));
        m.r3 = pos;
        FUN_000550ec(self->model, DAT_00302be4);
        FUN_00055044(self->model, &m);
    }
    FUN_001fe0f4(1);
    for (int i = 0; i < 4; i++) {
        if (self->players[i]) {
            delete self->players[i];
            self->players[i] = 0;
        }
        if (self->players[i] == 0) {
            void *p = FUN_00000bcc(sizeof(ShownPlayer));
            self->players[i] = new (p) ShownPlayer;
        }
    }
    FUN_001fe0e8(0);
    self->unk30e8 = 0;
}

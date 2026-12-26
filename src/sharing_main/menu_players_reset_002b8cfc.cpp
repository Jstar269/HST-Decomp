/* HSTMATCH module=hstp_trans_main.prx start=0x002b8cfc end=0x002b910c symbol=FUN_002b8cfc lang=c++ bss=0x003f4808 */
/* Reconstruction by an AI agent: port of menu_players_reset_002a9540.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
int FUN_00048e38(int);
Loader *FUN_000934c8(void *);
void FUN_000938e0(Loader *, int level);
void FUN_000569f4(Model *, int);
void FUN_000b75e8(void *, int);
void FUN_000587ac(Model *, int, int, float);
void FUN_00059ac0(Model *, int, int);
void FUN_00059ba8(Model *, int, float);
void FUN_00059d68(Model *, int);
void FUN_00055c0c(Model *, float percent);
void FUN_00055b64(Model *, const Mat4 *);
void FUN_0004d5f0(Mat4 *, const Mat4 *, float);
void FUN_0004d644(Mat4 *, const Mat4 *, float);
void FUN_0004d698(Mat4 *, const Mat4 *, float);
void FUN_0020c8c4(int);
void FUN_0020c8b8(int);
extern const Mat4 DAT_002cc260;         /* identity */
extern float DAT_003f4820;
extern float DAT_003abcc4;
extern float DAT_003f4824;
extern float DAT_003abcc0;
}

struct ModelList {
    Model **data;
    unsigned size;
    int cap;
    ~ModelList() { if (this != 0) FUN_000b75e8(this, 0); }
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
            p = FUN_000934c8(p);
        loader = p;
        FUN_000938e0(p, -1);
    }
    ~ShownPlayer()
    {
        FUN_00048e38(1);
        if (loader) {
            delete loader;
            loader = 0;
        }
        for (unsigned i = 0; i < models.size; i++) {
            if (models.data[i]) {
                FUN_000569f4(models.data[i], 1);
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
extern "C" void FUN_002b8cfc(PlayerScreen *self)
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
        FUN_000587ac(self->model, 0, 0, 0.0f);
        FUN_00059ac0(self->model, 1, -1);
        FUN_00059ba8(self->model, -1, 1.0f);
        FUN_00059d68(self->model, -1);
        Mat4 m = DAT_002cc260;
        static Vec4 pos(-0.025f, 0.09f, 1.0f, 1.0f);
        FUN_0004d5f0(&m, &m, radians(DAT_003f4820));
        FUN_0004d644(&m, &m, radians(DAT_003abcc4));
        FUN_0004d698(&m, &m, radians(DAT_003f4824));
        m.r3 = pos;
        FUN_00055c0c(self->model, DAT_003abcc0);
        FUN_00055b64(self->model, &m);
    }
    FUN_0020c8c4(1);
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
    FUN_0020c8b8(0);
    self->unk30e8 = 0;
}

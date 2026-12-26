/* HSTMATCH module=hstp_trans_main.prx start=0x000d7660 end=0x000d7d78 symbol=FUN_000d7660 lang=c++ */
/* Reconstruction by an AI agent: port of racket_trail_update_000d399c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Per-frame update of the four racket trails: every frame adds the line between two racket bones; when a swing
   starts, a new trail is made and gets extra lines before and after the racket along the bone directions. */
#pragma inline_depth(8)
#pragma exceptions off

#define PLAYER_COUNT 4
#define STATE_REMOVED 6

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    Vec4 &operator=(const Vec4 &o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

struct RacketModel;

struct MotionHolder {
    char pad00[0x64];
    RacketModel *racket;    /* 0x64 */
};

struct TrailPlayer {
    char pad000[0x3c];
    int state;              /* 0x3c */
    char pad040[0x4cf - 0x40];
    unsigned char extend;   /* 0x4cf the new trail grows away from the racket */
    char pad4d0[0x5bc - 0x4d0];
    MotionHolder *motion;   /* 0x5bc */
};

struct TrailGame {
    char pad00[0x70];
    TrailPlayer *players[PLAYER_COUNT];     /* 0x70 */
};

struct Trail {
    virtual ~Trail();
    char pad004[0x610 - 4];
    Vec4 from;              /* 0x610 */
    Vec4 to;                /* 0x620 */
    inline void Add(const Vec4 &a, const Vec4 &b);
};

struct TrailSlot {
    int tipBone;            /* 0x0 */
    int gripBone;           /* 0x4 */
    int unk8;
    Trail *trail;           /* 0xc */
    void Remove() { if (trail) { delete trail; trail = 0; } }
};

struct TrailEffect {
    char pad00[0x48];
    TrailSlot *slots;       /* 0x48 */
    TrailSlot &Slot(unsigned i) { return slots[i]; }
    char pad4c[0x60 - 0x4c];
    Vec4 tip[PLAYER_COUNT]; /* 0x60 positions of the last frame */
    Vec4 grip[PLAYER_COUNT]; /* 0xa0 */
};

extern TrailGame *DAT_003e19f0;

extern "C" {
Mat4 FUN_00055d60(RacketModel *, int);
int FUN_000eeaf0(Trail *);
int FUN_000b6770(TrailPlayer *);
int FUN_000b66f0(TrailPlayer *);
void FUN_000d738c(TrailEffect *, int, int);
void FUN_00022440(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0002245c(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000224c0(Vec4 *, const Vec4 *, float);
void FUN_00022540(Vec4 *, const Vec4 *);
}

inline void Trail::Add(const Vec4 &a, const Vec4 &b)
{
    from = a;
    to = b;
    FUN_000eeaf0(this);
}

inline Vec4 operator+(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_00022440(&r, &a, &b); return r; }
inline Vec4 operator-(const Vec4 &a, const Vec4 &b) { Vec4 r; FUN_0002245c(&r, &a, &b); return r; }
inline Vec4 operator*(const Vec4 &a, float s) { Vec4 r; FUN_000224c0(&r, &a, s); return r; }
inline void Normalize(Vec4 &a) { Vec4 r; FUN_00022540(&r, &a); r.w = 0.0f; a = r; }

extern "C" void FUN_000d7660(TrailEffect *self)
{
    for (int i = 0; i < PLAYER_COUNT; i++) {
        TrailPlayer *player = DAT_003e19f0->players[i];
        if (player == 0 || player->motion == 0)
            continue;
        RacketModel *racket = player->motion->racket;
        if (racket == 0)
            continue;
        TrailSlot *slot = &self->Slot(i);
        if (slot->trail) {
            slot->trail->Add(FUN_00055d60(racket, slot->tipBone).r3, FUN_00055d60(racket, slot->gripBone).r3);
            if (!FUN_000b6770(player))
                slot->Remove();
        }
        if (FUN_000b66f0(player)) {
            FUN_000d738c(self, i, 0);
            if (slot->trail) {
                Vec4 tipDir = FUN_00055d60(racket, slot->tipBone).r1;
                Normalize(tipDir);
                Vec4 gripDir = FUN_00055d60(racket, slot->gripBone).r1;
                Normalize(gripDir);
                if (player->extend) {
                    {
                        Vec4 tip = FUN_00055d60(racket, slot->tipBone).r3 + tipDir * 1.5f;
                        Vec4 grip = FUN_00055d60(racket, slot->gripBone).r3 + gripDir * 1.5f;
                        slot->trail->Add(tip, grip);
                    }
                    {
                        Vec4 tip = FUN_00055d60(racket, slot->tipBone).r3 + tipDir;
                        Vec4 grip = FUN_00055d60(racket, slot->gripBone).r3 + gripDir;
                        slot->trail->Add(tip, grip);
                    }
                } else {
                    {
                        Vec4 tip = FUN_00055d60(racket, slot->tipBone).r3 - tipDir * 1.0f;
                        Vec4 grip = FUN_00055d60(racket, slot->gripBone).r3 - gripDir * 1.0f;
                        slot->trail->Add(tip, grip);
                    }
                    {
                        Vec4 tip = FUN_00055d60(racket, slot->tipBone).r3 - tipDir * 0.5f;
                        Vec4 grip = FUN_00055d60(racket, slot->gripBone).r3 - gripDir * 0.5f;
                        slot->trail->Add(tip, grip);
                    }
                }
                slot->trail->Add(self->tip[i], self->grip[i]);
                slot->trail->Add(FUN_00055d60(racket, slot->tipBone).r3, FUN_00055d60(racket, slot->gripBone).r3);
            }
        }
        self->tip[i] = FUN_00055d60(racket, slot->tipBone).r3;
        self->grip[i] = FUN_00055d60(racket, slot->gripBone).r3;
        if (player->state == STATE_REMOVED && slot->trail)
            slot->Remove();
    }
}

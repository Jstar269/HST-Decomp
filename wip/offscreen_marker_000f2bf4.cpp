/* HSTMATCH module=EBOOT.BIN start=0x000f2bf4 end=0x000f31e0 symbol=FUN_000f2bf4 bss=0x00338c00 lang=c++ */
struct Vec4 {
  float x, y, z, w;
  Vec4() {}
  Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct Mat4 {
  Vec4 r0, r1, r2, r3;
};

struct Rec {
  int unk0;
  int unk4;
};

struct PlayerPanel {
  char pad00[8];
  int offX;                            /* 0x08 */
  int offY;                            /* 0x0c */
};

struct Player {
  char pad0[0x5bc];
  Rec *rec;                            /* 0x5bc */
  char pad5c0[0x788 - 0x5c0];
  PlayerPanel panel;                   /* 0x788 */
};

struct Game {
  char pad0[0x70];
  Player *players[6];                  /* 0x70 */
};

struct Cam {
  char pad0[0x198];
  int player_index;                    /* 0x198 */
};

struct SpriteHolder {
  unsigned char hidden;                /* 0x0 */
  unsigned char onScreen;              /* 0x1 */
  char pad02[2];
  void *sprite;                        /* 0x4 */
  float x;                             /* 0x8 */
};

struct SceneFlags {
  char pad00[0x78];
  unsigned char hidden;                /* 0x78 */
};

struct Scene {
  char pad00[0x80];
  SceneFlags *flags;                   /* 0x80 */
};

extern Scene *DAT_00340284;
extern unsigned char DAT_003386b8;
extern Cam *DAT_00338ac4;
extern Game *DAT_003386b0;
extern void *DAT_003313c4;
extern char DAT_00311170;
extern Mat4 DAT_0032b1d0;
extern float DAT_002d7a40[4];
extern float DAT_002d7a50, DAT_002d7a54, DAT_002d7a58, DAT_002d7a5c, DAT_002d7a60;
extern float DAT_002d7a64, DAT_002d7a68, DAT_002d7a6c, DAT_002d7a70, DAT_002d7a74;
extern float DAT_002d7a78, DAT_002d7a7c;

extern "C" {
void FUN_000938b8(Mat4 *, Rec *, int);
void FUN_00050824(void *, void *);
void FUN_00022548(Vec4 *, Mat4 *, Vec4 *);
void FUN_00022498(float, Vec4 *, Vec4 *);
void FUN_000ee088(float x, float y, float a, float ang, float scale, float sx, float sy, float w, float hgt, void *hd, int n);
}

static inline void ClampX(float fx, Vec4 *v)
{
    if (DAT_002d7a74 <= fx && fx <= 480.0f - DAT_002d7a74) {
    } else {
        if (fx < DAT_002d7a74) {
            v->x = DAT_002d7a74;
        } else {
            v->x = 480.0f - DAT_002d7a74;
            if (fx <= 480.0f - DAT_002d7a74)
                v->x = fx;
        }
    }
}

extern "C" void FUN_000f2bf4(SpriteHolder *self)
{
    if (DAT_00340284->flags->hidden == 0 && self->hidden == 0) {
        int idx = (DAT_003386b8 != 0 && DAT_00338ac4 != 0) ? DAT_00338ac4->player_index : 0;
        float tab[4];
        tab[0] = DAT_002d7a40[0];
        tab[1] = DAT_002d7a40[1];
        tab[2] = DAT_002d7a40[2];
        tab[3] = DAT_002d7a40[3];
        float slotf = tab[idx];
        Rec *rec = DAT_003386b0->players[(int)slotf]->rec;
        Vec4 v;
        Mat4 m;
        FUN_000938b8(&m, rec, rec->unk4);
        v.w = 1.0f;
        v.x = m.r3.x;
        v.y = m.r3.y;
        v.z = m.r3.z;
        FUN_00050824(&DAT_00311170, DAT_003313c4);
        FUN_00022548(&v, &DAT_0032b1d0, &v);
        if (v.w > 0.0f) {
            FUN_00022498(1.0f / v.w, &v, &v);
            v.x = v.x - 1808.0f;
            v.y = v.y - 1912.0f;
            float k = 44.0f;
            static Vec4 off = Vec4(-k * 0.5f, -k * 2.5f, 0.0f, 0.0f);
            v.x = v.x + off.x * DAT_002d7a50;
            v.y = v.y + off.y * DAT_002d7a50;
            if (self->onScreen != 0) {
                if (DAT_002d7a54 <= v.x) {
                    if (!(v.x <= DAT_002d7a58 && DAT_002d7a5c <= v.y && v.y <= DAT_002d7a60))
                        self->onScreen = 0;
                } else {
                    self->onScreen = 0;
                }
            } else {
                if (DAT_002d7a64 <= v.x && v.x <= DAT_002d7a68 && DAT_002d7a6c <= v.y && v.y <= DAT_002d7a70)
                    self->onScreen = 1;
            }
            if (self->onScreen != 0) {
                self->x = -1.0f;
            } else {
                                if (DAT_002d7a5c > v.y) {
                    ClampX(v.x, &v);
                    v.y = DAT_002d7a74;
                } else if (DAT_002d7a60 < v.y) {
                    ClampX(v.x, &v);
                    v.y = 272.0f - DAT_002d7a74;
                } else {
                    if (v.x < DAT_002d7a54)
                        v.x = DAT_002d7a74;
                    else if (DAT_002d7a68 < v.x)
                        v.x = 480.0f - DAT_002d7a74;
                    v.y = 272.0f - DAT_002d7a74;
                }
                float prev = self->x;
                float nx = v.x;
                if (0.0f <= prev) {
                    nx = prev + DAT_002d7a7c;
                    if (v.x <= prev + DAT_002d7a7c) {
                        nx = prev - DAT_002d7a7c;
                        if (prev - DAT_002d7a7c <= v.x)
                            nx = v.x;
                    }
                }
                v.x = nx;
                self->x = v.x;
                FUN_000ee088(v.x, v.y, 1.0f, 0.0f, DAT_002d7a78, 138.0f, 59.0f, 44.0f, 44.0f, self->sprite, -296);
                FUN_000ee088(v.x, v.y, 1.0f, 0.0f, DAT_002d7a78, 144.0f, 23.0f, 32.0f, 32.0f, self->sprite, -292);
                Player *pl = DAT_003386b0->players[(int)slotf];
                FUN_000ee088(v.x, v.y, 1.0f, 0.0f, (DAT_002d7a78 * 32.0f) / (float)pl->panel.offX, 0.0f, 0.0f,
                             (float)pl->panel.offX, (float)pl->panel.offY, &pl->panel, -294);
            }
        }
    }
}
// near miss (typed): 372/379 words, 183 differ; remaining: 'else set0' merging in the hysteresis test, clamp helper shape. ~12 compiles. Not reviewed.
// near miss from lane hst-hud-near (unreviewed)

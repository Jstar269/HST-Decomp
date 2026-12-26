/* HSTMATCH module=EBOOT.BIN start=0x000f2bf4 end=0x000f31e0 symbol=FUN_000f2bf4 bss=0x00338c00 lang=c++ data=0x002d7a40 */
/* Reconstruction by an AI agent from the disassembly; near miss; names and types await human review. */
/* Draws the marker over the partner's head; when it leaves the screen it slides along the edge towards the partner. */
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
extern const float DAT_002d7a50, DAT_002d7a54, DAT_002d7a58, DAT_002d7a5c, DAT_002d7a60;
extern const float DAT_002d7a64, DAT_002d7a68, DAT_002d7a6c, DAT_002d7a70;
extern float DAT_002d7a74;
extern float DAT_002d7a78;
extern float DAT_002d7a7c;

extern "C" {
void FUN_000938b8(Mat4 *, Rec *, int);
void FUN_00050824(void *, void *);
void FUN_00022548(Vec4 *, Mat4 *, Vec4 *);
void FUN_00022498(float, Vec4 *, Vec4 *);
void FUN_000ee088(void *hd, int n, float x, float y, float a, float ang, float scale, float sx, float sy, float w, float hgt);
}

static inline float Clamp(const float &v, const float &lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

static inline void KeepInside(Vec4 &v)
{
    float x = v.x;
    float margin = DAT_002d7a74;
    if (!(margin <= x && x <= 480.0f - margin))
        v.x = Clamp(v.x, DAT_002d7a74, 480.0f - margin);
}

extern "C" void FUN_000f2bf4(SpriteHolder *self)
{
    if (DAT_00340284->flags->hidden == 0 && self->hidden == 0) {
        int idx = (DAT_003386b8 != 0 && DAT_00338ac4 != 0) ? DAT_00338ac4->player_index : 0;
        float tab[4] = { 2.0f, 3.0f, 0.0f, 1.0f };
        int player = (int)tab[idx];
        Rec *rec = DAT_003386b0->players[player]->rec;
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
            if (self->onScreen) {
                if (!(DAT_002d7a54 <= v.x && v.x <= DAT_002d7a58 && DAT_002d7a5c <= v.y && v.y <= DAT_002d7a60))
                    self->onScreen = 0;
            } else {
                if (DAT_002d7a64 <= v.x && v.x <= DAT_002d7a68 && DAT_002d7a6c <= v.y && v.y <= DAT_002d7a70)
                    self->onScreen = 1;
            }
            if (self->onScreen) {
                self->x = -1.0f;
                return;
            }
            if (DAT_002d7a5c > v.y) {
                KeepInside(v);
                v.y = DAT_002d7a74;
            } else if (v.y > DAT_002d7a60) {
                KeepInside(v);
                v.y = 272.0f - DAT_002d7a74;
            } else {
                if (DAT_002d7a54 > v.x)
                    v.x = DAT_002d7a74;
                else if (v.x > DAT_002d7a68)
                    v.x = 480.0f - DAT_002d7a74;
                v.y = 272.0f - DAT_002d7a74;
            }
            float prev = self->x;
            if (prev >= 0.0f) {
                if (v.x > prev + DAT_002d7a7c)
                    v.x = prev + DAT_002d7a7c;
                else if (v.x < prev - DAT_002d7a7c)
                    v.x = prev - DAT_002d7a7c;
            }
            self->x = v.x;
            FUN_000ee088(self->sprite, 0xfed8, v.x, v.y, 1.0f, 0.0f, DAT_002d7a78, 138.0f, 59.0f, k, k);
            FUN_000ee088(self->sprite, 0xfedc, v.x, v.y, 1.0f, 0.0f, DAT_002d7a78, 144.0f, 23.0f, 32.0f, 32.0f);
            PlayerPanel *panel = &DAT_003386b0->players[player]->panel;
            float scale = 32.0f * DAT_002d7a78 / (float)panel->offX;
            FUN_000ee088(panel, 0xfeda, v.x, v.y, 1.0f, 0.0f, scale, 0.0f, 0.0f, (float)panel->offX, (float)panel->offY);
        }
    }
}
// NEAR MISS (2026-12-25, lane big3): 379/379 words, 12 differ, 0xf30dc..0xf3114: retail builds the 44.0f sizes of the first icon
// after 1.0f, 138.0f and 59.0f, and loads v.y before the stack argument is stored.
// It is EXACT when v.y of the FIRST icon alone goes through two inline functions that only hand the value on, for example
//     template <class V> static inline V Value(const V &v) { return v; }      ... v.x, Value(Value(v.y)), 1.0f ...
// One level is not enough; the same for x as well, or for the second icon too, is not exact. That form is not in src/ because the
// two functions mean nothing: what the original wrote there is open. Tried without success (about 2,900 forms): sizes as locals,
// integers, enum, array or vector; accessors X()/Y() of Vec4, operator[]; a Point type (constructor, function, by value, by
// reference); draw wrappers of one to three levels; every order of the assignments in front of the call. The nearest natural one is
// DrawIcon(sprite, id, const Point &p, ...) called with Point(v): 8 words. The twin 0xf82bc is not written.

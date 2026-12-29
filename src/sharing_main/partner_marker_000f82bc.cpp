/* HSTMATCH module=hstp_trans_main.prx start=0x000f82bc end=0x000f88a8 symbol=FUN_000f82bc bss=0x003e1f40 lang=c++ data=0x0037e818 */
/* Clone of src/eboot/partner_marker_000f2bf4.cpp: addresses substituted; exact match verified; MATCH-PENDING matching idiom: y of the first icon goes through Value() twice, which only hands it on; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: y of the first icon goes through Value() twice, which only hands it on; about 45 forms of the call and of a helper for the icons load the size first; what the original wrote there is open. */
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

extern Scene *DAT_003e95c4;
extern unsigned char DAT_003e19f8;
extern Cam *DAT_003e1e04;
extern Game *DAT_003e19f0;
extern void *DAT_003da704;
extern char DAT_003ba4b0;
extern Mat4 DAT_003d4510;
extern const float DAT_0037e828, DAT_0037e82c, DAT_0037e830, DAT_0037e834, DAT_0037e838;
extern const float DAT_0037e83c, DAT_0037e840, DAT_0037e844, DAT_0037e848;
extern float DAT_0037e84c;
extern float DAT_0037e850;
extern float DAT_0037e854;

extern "C" {
void FUN_000957dc(Mat4 *, Rec *, int);
void FUN_00051138(void *, void *);
void FUN_00022570(Vec4 *, Mat4 *, Vec4 *);
void FUN_000224c0(float, Vec4 *, Vec4 *);
void FUN_000f3750(void *hd, int n, float x, float y, float a, float ang, float scale, float sx, float sy, float w, float hgt);
}

template <class V> static inline V Value(const V &v) { return v; }

static inline float Clamp(const float &v, const float &lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

static inline void KeepInside(Vec4 &v)
{
    float x = v.x;
    float margin = DAT_0037e84c;
    if (!(margin <= x && x <= 480.0f - margin))
        v.x = Clamp(v.x, DAT_0037e84c, 480.0f - margin);
}

extern "C" void FUN_000f82bc(SpriteHolder *self)
{
    if (DAT_003e95c4->flags->hidden == 0 && self->hidden == 0) {
        int idx = (DAT_003e19f8 != 0 && DAT_003e1e04 != 0) ? DAT_003e1e04->player_index : 0;
        float tab[4] = { 2.0f, 3.0f, 0.0f, 1.0f };
        int player = (int)tab[idx];
        Rec *rec = DAT_003e19f0->players[player]->rec;
        Vec4 v;
        Mat4 m;
        FUN_000957dc(&m, rec, rec->unk4);
        v.w = 1.0f;
        v.x = m.r3.x;
        v.y = m.r3.y;
        v.z = m.r3.z;
        FUN_00051138(&DAT_003ba4b0, DAT_003da704);
        FUN_00022570(&v, &DAT_003d4510, &v);
        if (v.w > 0.0f) {
            FUN_000224c0(1.0f / v.w, &v, &v);
            v.x = v.x - 1808.0f;
            v.y = v.y - 1912.0f;
            float k = 44.0f;
            static Vec4 off = Vec4(-k * 0.5f, -k * 2.5f, 0.0f, 0.0f);
            v.x = v.x + off.x * DAT_0037e828;
            v.y = v.y + off.y * DAT_0037e828;
            if (self->onScreen) {
                if (!(DAT_0037e82c <= v.x && v.x <= DAT_0037e830 && DAT_0037e834 <= v.y && v.y <= DAT_0037e838))
                    self->onScreen = 0;
            } else {
                if (DAT_0037e83c <= v.x && v.x <= DAT_0037e840 && DAT_0037e844 <= v.y && v.y <= DAT_0037e848)
                    self->onScreen = 1;
            }
            if (self->onScreen) {
                self->x = -1.0f;
                return;
            }
            if (DAT_0037e834 > v.y) {
                KeepInside(v);
                v.y = DAT_0037e84c;
            } else if (v.y > DAT_0037e838) {
                KeepInside(v);
                v.y = 272.0f - DAT_0037e84c;
            } else {
                if (DAT_0037e82c > v.x)
                    v.x = DAT_0037e84c;
                else if (v.x > DAT_0037e840)
                    v.x = 480.0f - DAT_0037e84c;
                v.y = 272.0f - DAT_0037e84c;
            }
            float prev = self->x;
            if (prev >= 0.0f) {
                if (v.x > prev + DAT_0037e854)
                    v.x = prev + DAT_0037e854;
                else if (v.x < prev - DAT_0037e854)
                    v.x = prev - DAT_0037e854;
            }
            self->x = v.x;
            FUN_000f3750(self->sprite, 0xfed8, v.x, Value(Value(v.y)), 1.0f, 0.0f, DAT_0037e850, 138.0f, 59.0f, k, k);
            FUN_000f3750(self->sprite, 0xfedc, v.x, v.y, 1.0f, 0.0f, DAT_0037e850, 144.0f, 23.0f, 32.0f, 32.0f);
            PlayerPanel *panel = &DAT_003e19f0->players[player]->panel;
            float scale = 32.0f * DAT_0037e850 / (float)panel->offX;
            FUN_000f3750(panel, 0xfeda, v.x, v.y, 1.0f, 0.0f, scale, 0.0f, 0.0f, (float)panel->offX, (float)panel->offY);
        }
    }
}

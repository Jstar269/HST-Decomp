/* HSTMATCH module=hstp_trans_main.prx start=0x00242760 end=0x00242c24 symbol=FUN_00242760 lang=c++ */
/* Reconstruction by an AI agent: port of challenge_menu_update_00232660.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
#define SLOT_COUNT 10

struct Rect { char pad00[4]; short x0, y0, x1, y1; };
struct Icon;
struct Number { char pad00[0x24]; int value; int shown; };
struct Vec2 { float x, y; };
struct Reward { int first; int second; };
struct Profile { char pad000[0x138]; int unk138; };

struct ChallengeMenu {
    char pad000[0x68];
    Number *unk68;                      /* 0x068 */
    char pad06c[0x9c - 0x6c];
    Icon *unk9c;                        /* 0x09c */
    Icon *unka0;                        /* 0x0a0 */
    Number *first;                      /* 0x0a4 */
    Number *second;                     /* 0x0a8 */
    char pad0ac[0xc4 - 0xac];
    Rect *cursor;                       /* 0x0c4 */
    Icon *marks[SLOT_COUNT];            /* 0x0c8 */
    unsigned *colors[SLOT_COUNT];       /* 0x0f0 */
    char pad118[0x1d4 - 0x118];
    char group[8];                      /* 0x1d4 */
    int mode;                           /* 0x1dc */
    int selected;                       /* 0x1e0 */
    char pad1e4[4];
    unsigned char locked;               /* 0x1e8 */
    char pad1e9[3];
    Vec2 position;                      /* 0x1ec */
    float cursorTime;                   /* 0x1f4 */
    float glowTime;                     /* 0x1f8 */
    char pad1fc[4];
    int status[SLOT_COUNT];             /* 0x200 */
    char pad228[0x2a0 - 0x228];
    float slotX[SLOT_COUNT];            /* 0x2a0 */
    float slotY[SLOT_COUNT];            /* 0x2c8 */
};

extern "C" {
extern float DAT_0039c714, DAT_0039c718, DAT_0039c71c, DAT_0039c720, DAT_0039c724, DAT_0039c728;
extern int DAT_0039c72c, DAT_0039c730, DAT_0039c734, DAT_0039c738;
extern int DAT_0039c2c8, DAT_0039c37c, DAT_0039c388;
extern int DAT_0039c5cc[];
extern Reward DAT_0039c5e4[2][10];
void FUN_00241ca0(ChallengeMenu *);
void FUN_00242184(ChallengeMenu *, int);
void FUN_00108a2c(ChallengeMenu *);
float FUN_000f3560(float from, float to, float rate, float limit);
float FUN_0000bf4c(float);              /* sinf */
float FUN_0000bd44(float);
double FUN_0000b184(double);            /* fabs */
void FUN_00105470(Icon *, int);
void FUN_002910e4(void *, Icon *, int);
Profile *FUN_0023ce60(void);
}

/* The two numbers drop by three while the profile field is zero. */
inline int penalty(const Profile *p) { return p->unk138 == 0 ? -3 : 0; }
inline float radians(float deg) { return 0.017453292f * deg; }
inline void setNumber(Number *n, int v) { n->value = v; n->shown = v; }
inline int Clamp(const int &v, const int &lo, const int &hi)
{
    int low = lo;
    return v < low ? low : (hi < v ? hi : v);
}

/* One frame of the challenge menu: slide and pulse the cursor, light the selected slot and show its two numbers. */
extern "C" void FUN_00242760(ChallengeMenu *self)
{
    FUN_00241ca0(self);
    FUN_00242184(self, 0);
    if (!self->locked) {
        self->position.x = FUN_000f3560(self->position.x, self->slotX[self->selected], DAT_0039c714, DAT_0039c718);
        self->position.y = FUN_000f3560(self->position.y, self->slotY[self->selected], DAT_0039c714, DAT_0039c718);
    }
    Rect *cursor = self->cursor;
    if (!self->locked) {
        self->cursorTime += 1.0f;
        self->glowTime += 1.0f;
    } else {
        self->cursorTime = 0.0f;
        self->glowTime = 0.0f;
    }
    float scale = (float)(1.0 + (double)DAT_0039c71c * FUN_0000b184(FUN_0000bf4c(radians(self->cursorTime * DAT_0039c720))));
    float size = FUN_0000bd44(32.0f * scale);
    float half = size / 2.0f;
    cursor->x0 = (short)FUN_0000bd44(13.0f + self->position.x - half);
    cursor->y0 = (short)FUN_0000bd44(13.0f + self->position.y - half);
    cursor->x1 = cursor->x0 + (int)size;
    cursor->y1 = cursor->y0 + (int)size;
    for (int i = 0; i < SLOT_COUNT; i++) {
        unsigned *color = self->colors[i];
        float glow;
        if (i == self->selected && !self->locked)
            glow = (float)((double)DAT_0039c724 * FUN_0000b184(FUN_0000bf4c(radians(self->glowTime * DAT_0039c728))));
        else
            glow = 0.0f;
        *color = (((int)(128.0f * glow) & 0xff) << 24) | 0x808080;
        Icon *mark = self->marks[i];
        if (self->mode == 0 && self->status[i] == 4) {
            FUN_00105470(mark, 0);
            FUN_002910e4(self->group, mark, 1);
        } else {
            FUN_00105470(mark, 1);
        }
    }
    setNumber(self->unk68, DAT_0039c2c8 + self->selected);
    int alt = FUN_0023ce60()->unk138 == 2;
    FUN_00105470(self->unk9c, 1);
    FUN_00105470(self->unka0, 1);
    setNumber(self->first, DAT_0039c37c + Clamp(DAT_0039c5e4[alt][DAT_0039c5cc[self->selected]].first + penalty(FUN_0023ce60()), DAT_0039c72c, DAT_0039c730));
    Profile *profile = FUN_0023ce60();
    setNumber(self->second, DAT_0039c388 + Clamp(DAT_0039c5e4[alt][DAT_0039c5cc[self->selected]].second + penalty(profile), DAT_0039c734, DAT_0039c738));
    FUN_00108a2c(self);
}

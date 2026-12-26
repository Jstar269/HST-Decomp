/* HSTMATCH module=hstp_trans_main.prx start=0x0009e5f0 end=0x0009ed90 symbol=FUN_0009e5f0 lang=c++ rodata=0x002d000c data=0x0037aa1c */
/* Reconstruction by an AI agent: port of start_position_pick_0009c1a0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Picks the place where a player stands before a rally: collects the start markers of the court on the player's side,
   takes one at random (doubles partners take different halves of the list), and may swap it for the marker in front. */
#pragma inline_depth(8)
#pragma exceptions off
#include "hst/rule_obj.h"

#define COURT_MARKER_COUNT 16
#define PERCENT 0.01f
#define SEAT_HEIGHT 0.39999998f

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

extern "C" void FUN_00097e3c(const char *, const char *, const char *, int);
extern "C" const Mat4 DAT_002cc260;     /* identity */

#define COURT_ASSERT(cond, text) \
    if (!(cond)) { FUN_00097e3c("assertion \"%s\" failed: file \"%s\", line %d\n", text, "ClassGround.h", 173); for (;;) {} }

struct CourtMarkers {
    char pad000[0x390];
    Mat4 base[COURT_MARKER_COUNT];              /* 0x390 */
    unsigned char valid[COURT_MARKER_COUNT];    /* 0x790 */
    Mat4 GetBase(int num) const { COURT_ASSERT(num < COURT_MARKER_COUNT, "num<16"); return base[num]; }
};

struct Court {
    char pad000[0x40];
    CourtMarkers markers;                       /* 0x40 */
};

struct Marker {
    Mat4 m;
    int index;                                  /* 0x40 */
    Marker() : m(DAT_002cc260) {}
};

struct ByIndex {};

struct MarkerIter {
    Marker *p;
    MarkerIter(Marker *q) : p(q) {}
    MarkerIter(const MarkerIter &o) : p(o.p) {}
    MarkerIter &operator+=(int n) { p += n; return *this; }
    MarkerIter operator+(int n) const { return MarkerIter(*this) += n; }
    Marker &operator*() const { return *p; }
};

class C_000b7768 {
public:
    Marker *data;
    unsigned size;
    unsigned capacity;
    C_000b7768() : data(0), size(0), capacity(0) {}
    ~C_000b7768();
    MarkerIter iter(int n) { return MarkerIter(data) + n; }
};
struct MarkerList : C_000b7768 {};

struct StartPlayer {
    char pad000[0x148];
    int slot;                                   /* 0x148 */
    char pad14c[0x168 - 0x14c];
    unsigned seed;                              /* 0x168 */
    char pad16c[0x400 - 0x16c];
    unsigned char unk400;                       /* 0x400 */
    char pad401[7];
    unsigned char unk408;                       /* 0x408 */
    char pad409[0x508 - 0x409];
    unsigned char seated;                       /* 0x508 the marker is one with a seat */
    char pad509[7];
    Mat4 place;                                 /* 0x510 */
    char pad550[0x5a0 - 0x550];
    Vec4 side;                                  /* 0x5a0 */
    unsigned Next()
    {
        seed = seed * 0x343fd + 0x269ec3;
        return (seed >> 16) & 0x7fff;
    }
    float Rand01() { return (float)Next() * (1.0f / 32768.0f); }
    float RandRange(float lo, float hi) { return lo + (hi - lo) * Rand01(); }
};

struct PlayerSlot {
    char pad00[0x64];
    float height;                               /* 0x64 */
    char pad68[0x120 - 0x68];
};

extern "C" {
extern RuleObj *DAT_003e1e84;
extern Court *DAT_003e95e0;
extern const char DAT_0037a6cc[];       /* assert format */
extern const char DAT_0037a704[];       /* "Player", the file name */
extern PlayerSlot DAT_003eaaf0[];
void FUN_00022478(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_0009ed90(MarkerList *, const Marker &);
void FUN_000b7314(Marker *, Marker *, ByIndex);
}

inline void Mirror(Mat4 &m, const Vec4 &side)
{
    FUN_00022478(&m.r0, &m.r0, &side);
    FUN_00022478(&m.r1, &m.r1, &side);
    FUN_00022478(&m.r2, &m.r2, &side);
    FUN_00022478(&m.r3, &m.r3, &side);
}

extern "C" void FUN_0009e5f0(StartPlayer *self, int serve)
{
    self->seated = false;
    MarkerList list;
    int first, last;
    if (serve) {
        first = 0;
        last = 3;
    } else if (DAT_003e1e84->doubles) {
        first = 6;
        last = 7;
    } else {
        first = 12;
        last = 15;
    }
    for (int i = first; i <= last; i++) {
        if (DAT_003e95e0->markers.valid[i] && self->side.z * DAT_003e95e0->markers.GetBase(i).r3.z < 0.0f) {
            Marker marker;
            marker.index = i;
            marker.m = DAT_003e95e0->markers.GetBase(i);
            Mirror(marker.m, self->side);
            FUN_0009ed90(&list, marker);
        }
    }
    FUN_000b7314(list.iter(0).p, list.iter(list.size).p, ByIndex());
    unsigned lo, hi;
    if (DAT_003e1e84->doubles) {
        hi = list.size;
        lo = 0;
    } else {
        if (self->unk400 || self->unk408) {
            lo = 0;
            hi = list.size / 2;
        } else {
            lo = list.size / 2;
            hi = list.size * 2 / 2;
        }
    }
    Marker target = list.data[(int)self->RandRange((float)(int)lo, (float)(int)hi)];
    if (!serve) {
        if (!((6 <= target.index && target.index <= 7) || (12 <= target.index && target.index <= 15))) {
            FUN_00097e3c(DAT_0037a6cc, "( 6 <= target.index && target.index <= 7) || (12 <= target.index && target.index <= 15)", DAT_0037a704, 3959);
            for (;;) {}
        }
        int step = target.index >= 6 && target.index < 8 ? 2 : 4;
        if (self->Rand01() < 0.5f) {
            int index = target.index - step;
            if (DAT_003e95e0->markers.valid[index]) {
                target.index -= step;
                target.m = DAT_003e95e0->markers.GetBase(target.index);
                Mirror(target.m, self->side);
            }
        }
    }
    if ((target.index >= 4 && target.index <= 5) || (target.index >= 8 && target.index <= 11))
        self->seated = true;
    else
        self->seated = false;
    self->place = target.m;
    if (self->seated)
        self->place.r3.y -= SEAT_HEIGHT + PERCENT * DAT_003eaaf0[self->slot].height;
    self->place.r3.w = 1.0f;
}

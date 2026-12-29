/* HSTMATCH module=hstp_trans_main.prx start=0x001c34e4 end=0x001c3930 symbol=FUN_001c34e4 lang=c++ helpers=FUN_001c328c@0x001c328c-0x001c32b8 */
/* Reconstruction by an AI agent: port of lob_se_request_001b57f8.cpp from the other module, addresses and asserts taken from the disassembly (lane agy1224h2, Gemini 4 Neon, high); exact match verified; helpers=FUN_001c328c@0x001c328c-0x001c32b8 (same-file static log stub); MATCH-PENDING matching idiom: the frames loop mixes direct `size` reads (CSE'd with the guard) and const getters Count()/Data() (reloaded per pass), written as `if (i < size) do {..} while (i < Count());` with an if-assigned clamp index in at(); names and types await human review. Tried: a plain for loop with ten forms of at() and three of Count(); the compiler then takes size - 1 out of the loop. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct Frame {
    char pad0[0x14];
    float f14;
    char pad18[8];
};

struct FrameVec {
    Frame *data;
    unsigned size;
    const Frame &at(unsigned i) {
        unsigned k = i;
        if (!(i < size)) k = Count() - 1;
        return Data()[k];
    }
    unsigned Count() const { return size; }
    Frame *Data() const { return data; }
};

struct Track {
    char pad0[0x10];
    Vec4 pos;
    Vec4 vel;
    char pad30[0x26c - 0x30];
    FrameVec frames;
};

struct Ctx {
    char pad0[0x3c];
    int mode;
    char pad40[0x48];
    Track *track;
};

struct Smash {
    char pad0[0xc];
    float t;
};

struct Req {
    char pad0[0x68];
    int handle;
    int count;
    unsigned char active;
    unsigned char smash;
    char pad72[2];
    Track *track;
};

extern "C" {
extern Ctx *DAT_003e19f0;
extern char DAT_003eaad8[];
extern Smash DAT_003e1aa0;
extern char DAT_00391538[];
extern float DAT_0039147c;
extern float DAT_00391524;
extern float DAT_00391528;
extern float DAT_0039152c;
extern float DAT_00391530;
extern float DAT_00391534;
float FUN_00022500(const Vec4 *, const Vec4 *);
float FUN_00022e6c(float);
void FUN_001c0018(void *, int *);
int FUN_001bfd3c(void *, int, const Vec4 *, int);
int FUN_001bfc3c(void *, int);
void FUN_001c01a0(void *, int *, float, float);
void FUN_001c6408(Req *);
static void FUN_001c328c(...) {}
}

static inline float Clamp(float value, const float &lo, const float &hi)
{
    return value < lo ? lo : (!(value > hi) ? value : hi);
}

static inline float Length(Vec4 v)
{
    return FUN_00022e6c(FUN_00022500(&v, &v));
}

static inline Smash *ActiveSmash()
{
    return DAT_003e1aa0.t > 0.0f ? &DAT_003e1aa0 : 0;
}

extern "C" void FUN_001c34e4(Req *self, int kind, int type, Track *track)
{
    FUN_001c0018(DAT_003eaad8, &self->handle);
    self->active = 0;
    self->smash = 0;
    self->count = 0;
    if (track != 0) {
        self->track = track;
    } else {
        track = DAT_003e19f0->track;
        self->track = track;
    }
    Vec4 pos = track->pos;
    bool started = false;
    if (type == 0) {
        switch (kind) {
        case 1:
            if (DAT_003e19f0->mode == 7) {
                self->handle = FUN_001bfd3c(DAT_003eaad8, 0x36, &pos, 0);
                started = true;
            }
            break;
        case 2:
            self->active = 1;
            break;
        default:
            if (DAT_003e19f0->mode == 7) {
                self->handle = FUN_001bfd3c(DAT_003eaad8, 0x34, &pos, 0);
                started = true;
            }
            break;
        }
    } else if (type == 1) {
        if (DAT_003e19f0->mode == 7) {
            float speed = Length(track->vel);
            if (speed >= DAT_00391524 * 1000.0f / 3600.0f) {
                self->handle = FUN_001bfd3c(DAT_003eaad8, 0x35, &pos, 0);
                started = true;
            }
        }
    } else if (type == 2) {
        if (DAT_003e19f0->mode == 7) {
            self->handle = FUN_001bfd3c(DAT_003eaad8, 0x35, &pos, 0);
            started = true;
        }
    } else if (type == 6) {
        FUN_001bfd3c(DAT_003eaad8, 0x39, &pos, 0);
        if (DAT_003e19f0->mode == 7) {
            self->handle = FUN_001bfd3c(DAT_003eaad8, 0x38, &pos, 0);
            self->smash = 1;
        }
    }
    if (ActiveSmash() != 0) {
        self->active = 1;
        FUN_001c328c(DAT_00391538);
    }
    if (started) {
        Vec4 vel = DAT_003e19f0->track->vel;
        float speed = FUN_00022e6c(FUN_00022500(&vel, &vel));
        float v = DAT_00391528 * speed;
        float vol = Clamp(v, DAT_0039152c, DAT_00391530);
        self->count = (int)(vol * DAT_0039147c);
        if (self->count > 0)
            FUN_001c01a0(DAT_003eaad8, &self->handle, vol, vol);
        else
            FUN_001c6408(self);
    }
    if (self->active) {
        FrameVec &v = self->track->frames;
        float best = 1.0f;
        unsigned i = 0;
        if ((int)i < (int)v.size) {
            do {
                float f = v.at(i).f14;
                if (f > best)
                    break;
                best = f;
                i++;
            } while ((int)i < (int)v.Count());
        }
        if (best < DAT_00391534)
            self->handle = FUN_001bfc3c(DAT_003eaad8, 0x37);
    }
}

/* HSTMATCH module=hstp_trans_main.prx start=0x000593fc end=0x0005982c symbol=FUN_000593fc lang=c++ data=0x00376c70 */
/* Reconstruction by an AI agent: port of channel_set_frame_00058748.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Put one motion channel of an object at a frame: wrap or clamp the frame, evaluate the motion (blended into the next
   one, which takes over when the blend is complete) and refresh the bone matrices after the last channel
   (motionobject.cpp, by the asserts of the debug build). */
struct Mat4;
struct Skeleton;

struct Model {
    char pad00[0x08];
    Skeleton *skeleton;       /* 0x08 */
};

struct Clip {
    int handle;               /* 0x00 */
    int boneCount;            /* 0x04 */
    float length;             /* 0x08 in frames */
};

struct Motion {
    Clip *clip;               /* 0x00 */
};

struct Channel {
    int id;                   /* 0x00 */
    Motion *motion;           /* 0x04 */
    unsigned char loops;      /* 0x08 */
    float loopStart;          /* 0x0c */
    float unk10;              /* 0x10 */
    float lastFrame;          /* 0x14 */
    float frame;              /* 0x18 */
    int unk1c;                /* 0x1c */
    int nextId;               /* 0x20 */
    Motion *next;             /* 0x24 the motion it blends into */
    float blendStart;         /* 0x28 frames after the end */
    float blendEnd;           /* 0x2c */
    float nextStart;          /* 0x30 */
};

template <class T> inline const T &Min(const T &a, const T &b) { return b < a ? b : a; }
template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }

/* no change for a channel */
#define MOTION_KEEP 0x7fff

struct Object;
extern "C" int FUN_00058588(Object *, int id0, float frame0, int id1, float frame1);

struct Object {
    char pad000[0x08c];
    Model *model;             /* 0x08c */
    char pad090[0x0e0 - 0x090];
    Motion **motions;         /* 0x0e0 */
    int motionCount;          /* 0x0e4 */
    char pad0e8[0x0f0 - 0x0e8];
    Channel channels[2];      /* 0x0f0 */
    int first;                /* 0x158 first channel in use */
    int last;                 /* 0x15c last channel in use */
    Mat4 *pose;               /* 0x160 */
    char pad164[0x16c - 0x164];
    void *scales;             /* 0x16c */
    char pad170[0x180 - 0x170];
    Object *parent;           /* 0x180 */

    /* The motion that follows the one of a channel; -1 for none. */
    void SetNext(int index, int id, float start, float end)
    {
        Channel &c = channels[index];
        if (c.nextId != id) {
            c.nextId = id;
            if (c.nextId >= 0 && c.nextId < motionCount)
                c.next = motions[c.nextId];
            else
                c.next = 0;
            c.blendStart = start;
            c.blendEnd = Max(end, start);
            c.nextStart = 0.0f;
        }
    }

    /* Start a motion on one channel and leave the other one alone. */
    void Play(int index, int id, float frame)
    {
        int ids[2];
        float frames[2];
        for (int i = 0; i < 2; i++) {
            if (i == index) {
                ids[i] = id;
                frames[i] = frame;
            } else {
                ids[i] = MOTION_KEEP;
                frames[i] = 0.0f;
            }
        }
        FUN_00058588(this, ids[0], frames[0], ids[1], frames[1]);
    }
};

extern "C" {
void FUN_000351f0(Skeleton *, Mat4 *);                    /* bone matrices */
int FUN_000588b4(Object *, int channel);                  /* the channel blends now */
void FUN_00057530(Motion *, Mat4 *, float frame, int flags, Motion *next, float nextFrame, float rate);
float FUN_0000bc4c(float);                                /* cosf */
void FUN_0005982c(Object *);
void FUN_00059f10(Object *);
}

extern "C" void FUN_000593fc(Object *self, int index, int evaluate, float frame)
{
    Channel &c = self->channels[index];
    c.frame = frame;
    int refresh = self->parent != 0;
    if (c.motion != 0 && evaluate != 0) {
        float length = c.motion->clip->length;
        if (c.loops && length != 0.0f && c.next == 0) {
            if (c.frame >= length) {
                do {
                    c.frame -= length - c.loopStart;
                } while (c.frame >= length);
            } else {
                while (c.frame < c.loopStart)
                    c.frame += length - c.loopStart;
            }
        } else {
            if (c.frame > length && c.next == 0)
                c.frame = length;
            else if (c.frame < 0.0f)
                c.frame = 0.0f;
        }
        if (index == self->first && self->scales != 0)
            FUN_000351f0(self->model->skeleton, self->pose);
        if (c.lastFrame != c.frame || self->scales != 0) {
            c.lastFrame = c.frame;
            if (FUN_000588b4(self, index)) {
                float rate;
                if (c.blendEnd == c.blendStart) {
                    rate = 1.0f;
                } else {
                    rate = (c.frame - (length + c.blendStart)) / (c.blendEnd - c.blendStart);
                    rate = Min(rate, 1.0f);
                }
                float nextFrame = c.frame - (length + c.nextStart);
                if (rate == 1.0f && nextFrame >= 0.0f) {
                    int nextId = self->channels[index].nextId;
                    self->SetNext(index, -1, 0.0f, 0.0f);
                    self->Play(index, nextId, nextFrame);
                    return;
                }
                nextFrame = Max(nextFrame, 0.0f);
                rate = FUN_0000bc4c(rate * 3.1415927f) * -0.5f + 0.5f;
                FUN_00057530(c.motion, self->pose, c.frame, 546, c.next, nextFrame, rate);
            } else {
                FUN_00057530(c.motion, self->pose, c.frame, 546, 0, 0.0f, 0.0f);
            }
        }
        if (index == self->last && self->scales != 0)
            FUN_0005982c(self);
        refresh = 1;
    }
    if (refresh != 0 && index == self->last)
        FUN_00059f10(self);
}

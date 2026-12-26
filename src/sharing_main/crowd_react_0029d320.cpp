/* HSTMATCH module=hstp_trans_main.prx start=0x0029d320 end=0x0029d550 symbol=FUN_0029d320 lang=c++ */
/* Clone of src/eboot/crowd_react_0028bb2c.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Reaction of the audience characters near the given object: each one that is registered for the current stage and
   stands within the radius starts its reaction motion. */
enum { ACTOR_CHARACTER = 5, STATE_HIDDEN = 0, STATE_IDLE = 1, STATE_WAIT = 2 };

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
} __attribute__((aligned(16)));

struct Motion {
    int unk00;
    int unk04;
    float start;            /* 0x08 */
};
struct MotionSlot {
    Motion *motion;
};
struct Model {
    virtual void m0();
    virtual void SetResource(int resource);
    char pad04[0x8c - 0x04];
    int resource;           /* 0x8c */
    char pad90[0xf4 - 0x90];
    MotionSlot *slot;       /* 0xf4 */
    float StartTime() const { return slot != 0 ? slot->motion->start : 0.0f; }
};
struct Actor {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual const Vec4 *Position();
    virtual void m7();
    virtual void SetState(int state, int flag);
    virtual void m9();
    virtual void m10();
    virtual int Kind();
};
struct Character : Actor {
    char pad04[0x54 - 0x04];
    unsigned char visible;  /* 0x54 */
    char pad55[0x70 - 0x55];
    int resource;           /* 0x70 */
    Model *model;           /* 0x74 */
    char pad78[0x7c - 0x78];
    int motion;             /* 0x7c */
    char pad80[0x88 - 0x80];
    int id;                 /* 0x88 */
    char pad8c[0x90 - 0x8c];
    int state;              /* 0x90 */
    char pad94[0xec - 0x94];
    unsigned char reacting; /* 0xec */
};
struct ActorList {
    Actor **data;
    int size;
    int cap;
};
struct ActorIter {
    Actor **p;
    ActorIter(Actor **q) : p(q) {}
    ActorIter &operator++() { ++p; return *this; }
    Actor *&operator*() const { return *p; }
};
inline bool operator==(const ActorIter &a, const ActorIter &b) { return a.p == b.p; }
inline bool operator!=(const ActorIter &a, const ActorIter &b) { return !(a == b); }
struct ActorVec : ActorList {
    ActorIter begin() const { return ActorIter(data); }
    ActorIter end() { return ActorIter(data + size); }
};
struct Stage {
    char pad00[0x7c];
    ActorVec actors;        /* 0x7c */
    char pad88[0xcc - 0x88];
    int group;              /* 0xcc */
    int area;               /* 0xd0 */
};
extern "C" {
float fabsf(float x);
extern float DAT_003a7de8; /* 1.0f */
extern Stage *DAT_003f344c;
Vec4 *FUN_0002245c(Vec4 *out, const Vec4 *a, const Vec4 *b);
void FUN_00058090(Model *model, int channel, int motion, int flag);
void FUN_00059c1c(Model *model, float time, int channel);
void FUN_0005ff00(Model *model, float time);
unsigned char FUN_0023c928(int group, int area, int id);
Character *FUN_0029a2c8(Actor *actor);
}

inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    FUN_0002245c(&r, &a, &b);
    return r;
}

extern "C" void FUN_0029d320(void *, Actor *target, float radius)
{
    ActorVec &actors = DAT_003f344c->actors;
    for (ActorIter it = actors.begin(); it != actors.end(); ++it) {
        Actor *actor = *it;
        if (actor == 0 || actor->Kind() != ACTOR_CHARACTER)
            continue;
        Character *character = FUN_0029a2c8(actor);
        if (!FUN_0023c928(DAT_003f344c->group, DAT_003f344c->area, character->id))
            continue;
        Vec4 d = *actor->Position() - *target->Position();
        if (d.x * d.x + d.z * d.z < radius * radius && fabsf(d.y) < DAT_003a7de8) {
            switch (character->state) {
            case STATE_HIDDEN:
                character->visible = 0;
                break;
            case STATE_IDLE:
            case STATE_WAIT:
                if (character->resource != character->model->resource)
                    character->model->SetResource(character->resource);
                FUN_00058090(character->model, 0, character->motion, 0);
                character->SetState(0, 0);
                character->reacting = 1;
                Model *model = character->model;
                float time = model->StartTime();
                FUN_00059c1c(model, time, -1);
                FUN_0005ff00(model, time);
                break;
            }
        }
    }
}

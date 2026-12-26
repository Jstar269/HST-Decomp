/* HSTMATCH module=EBOOT.BIN start=0x001cebb8 end=0x001cee14 symbol=FUN_001cebb8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */

#pragma inline_depth(8)

#define KIND_ENEMY 4
#define KIND_ITEM 5

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct Actor {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual const Vec4 *Position();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual int Kind();
    char pad04[0x34 - 4];
    int id;                 /* 0x34 */
    char pad38[0x54 - 0x38];
    unsigned char active;   /* 0x54 */
};

/* State of an actor of kind 4. */
struct EnemyLook {
    char pad00[0x50];
    Vec4 direction;         /* 0x50 */
};

struct EnemyState {
    char pad00[0x70];
    EnemyLook *look;        /* 0x70 */
};

/* State of an actor of kind 5. */
struct ItemState {
    char pad00[0xec];
    unsigned char taken;    /* 0xec */
};

struct Finder {
    char pad00[0x30];
    Vec4 origin;            /* 0x30 */
    void *owner;            /* 0x40 */
};

extern "C" {
extern const float DAT_002ea2e4;    /* reach, 1.5f */
extern const float DAT_002ea2e8;    /* height, 1.0f */
float fabsf(float x);
void FUN_00022434(Vec4 *out, const Vec4 *a, const Vec4 *b);
float FUN_000224d8(const Vec4 *a, const Vec4 *b);
void FUN_00022518(Vec4 *out, const Vec4 *a);
EnemyState *FUN_00288af0(Actor *actor);
ItemState *FUN_00288b2c(Actor *actor);
bool FUN_0028bd5c(void *owner, Actor *actor);
}

static inline Vec4 Sub(const Vec4 &a, const Vec4 &b)
{
    Vec4 out;
    FUN_00022434(&out, &a, &b);
    return out;
}

static inline Vec4 Normalize(Vec4 v)
{
    Vec4 out;
    FUN_00022518(&out, &v);
    out.w = 0.0f;
    return out;
}

static inline float Square(float v) { return v * v; }

static inline bool IsNear(const Vec4 &offset)
{
    if (Square(offset.x) + Square(offset.z) < DAT_002ea2e4 * DAT_002ea2e4 && fabsf(offset.y) < DAT_002ea2e8) {
        return true;
    }
    return false;
}

static inline bool IsReached(Finder *self, Actor *actor)
{
    return IsNear(Sub(self->origin, *actor->Position()));
}

static inline bool CanTake(Finder *self, Actor *actor)
{
    bool ok = !FUN_00288b2c(actor)->taken;
    if (ok) {
        ok = IsReached(self, actor);
    }
    return ok;
}

static inline bool CanCatch(Finder *self, Actor *actor)
{
    bool ok = IsReached(self, actor);
    if (ok) {
        ok = FUN_0028bd5c(self->owner, actor);
    }
    return ok;
}


/* Way from the finder to the actor. */
static inline Vec4 Way(Finder *self, Actor *actor)
{
    return Sub(*actor->Position(), self->origin);
}

/* Cosine between the actor's look and the way to it. */
static inline float LookDot(Finder *self, Actor *actor)
{
    Vec4 to = Normalize(Way(self, actor));
    return FUN_000224d8(&FUN_00288af0(actor)->look->direction, &to);
}

/* Tells whether the actor can be used from here. */
extern "C" bool FUN_001cebb8(Finder *self, Actor *actor)
{
    bool found = false;
    if (actor != 0 && actor->active != 0) {
        if (actor->Kind() == KIND_ITEM) {
            found = CanTake(self, actor);
        } else if (actor->Kind() == KIND_ENEMY) {
            found = CanCatch(self, actor);
            if (found) {
                if (LookDot(self, actor) >= 0.0f) {
                    found = false;
                } else {
                    found = true;
                }
            }
        }
    }
    return found;
}

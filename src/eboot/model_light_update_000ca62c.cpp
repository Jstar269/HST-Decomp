/* HSTMATCH module=EBOOT.BIN start=0x000ca62c end=0x000ca9c8 symbol=FUN_000ca62c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the effect of a player is updated by an inline member with its own checks, through the getter that effect_scene_update has too; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the null tests of effects and enabled are repeated, in the loop and in UpdatePlayerEffect() (retail has both; 4 words short with one). */
#define ANIM_COUNT 10     /* animation slots updated each frame */
#define PLAYER_COUNT 4    /* players with an effect element */

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Cam {
    char pad0[0x20];
    Vec4 vel;
    char pad1[0x2f0 - 0x30];
    Vec4 pos;
    Vec4 GetPos() const { return pos; }
};

struct Player {
    char pad0[0x4da];
    unsigned char hidden;
};

struct Game {
    char pad0[0x3c];
    int mode;
    char pad1[0x70 - 0x40];
    Player *players[PLAYER_COUNT];
    char pad2[0x88 - 0x80];
    Cam *cam;
};

struct Node {
    char pad0[0x40];
    Vec4 pos;
    void SetPos(const Vec4 &p) { pos = p; }
};

struct Key {
    char pad0[0x30];
    float weight;
};

extern "C" void FUN_0005f1e8(void *, void *);

struct Anim {
    char pad00[0xdc];
    Key keys[2];
    char pad0[0x158 - 0x144];
    int first;
    int last;
    bool Active() const
    {
        for (int i = first; i <= last; i++) {
            if (keys[i].weight != 0.0f)
                return true;
        }
        return false;
    }
};

inline void Apply(Anim *a, void *model)
{
    if (a->Active())
        FUN_0005f1e8(a, model);
}

struct Effect {
    char data[0x1b0];
};

struct Self {
    char pad0[0x5c];
    void *model;
    char pad1[0x70 - 0x60];
    void *sound;
    Node *node0;
    Node *node1;
    unsigned char restart;
    char pad2[0x18c - 0x7d];
    Anim *anims[ANIM_COUNT];
    char pad3[0x1c0 - 0x1b4];
    void *extra;
    unsigned char hasExtra;
    char pad4[0x1d0 - 0x1c5];
    Effect *effects;
    unsigned char *enabled;
    Effect *PlayerEffect(unsigned player) const { return &effects[player]; }
    void UpdatePlayerEffect(int player) const
    {
        if (effects != 0 && enabled != 0 && enabled[player] != 0)
            FUN_0005f1e8(PlayerEffect(player), 0);
    }
};

extern "C" {
extern Game *DAT_003386b0;
extern void *DAT_003313c4;
extern unsigned int DAT_002d5ab0;
void FUN_000c85f0(Self *);
void FUN_0005ba78(void *, void *);
void FUN_0005c76c(void *, float, float, float, float);
void FUN_0005c854(void *, int, Vec4 *, Vec4 *);
float FUN_000224d8(const Vec4 *, const Vec4 *);
void FUN_0005f1e8(void *, void *);
void FUN_00063ebc(void *, float, float);
}

/* Per-frame update: set the model lights and ambient colour, move the two nodes to the camera position, apply the animations (while the camera is moving fast in mode 7), drive the sound, and update the effect element of each visible player. */
extern "C" void FUN_000ca62c(Self *self)
{
    FUN_000c85f0(self);
    FUN_0005ba78(self->model, DAT_003313c4);
    FUN_0005c76c(self->model, 0.5f, 0.5f, 0.5f, 1.0f);
    Vec4 dir0;
    Vec4 col0;
    Vec4 dir1;
    Vec4 col1;
    col0.x = 0.5f;
    col0.y = 0.5f;
    col0.z = 0.5f;
    col0.w = 0.0f;
    dir0.x = -1.0f;
    dir0.y = 1.0f;
    dir0.z = -1.0f;
    dir0.w = 0.0f;
    FUN_0005c854(self->model, 0, &dir0, &col0);
    col1.x = 0.0f;
    col1.y = 0.0f;
    col1.z = 0.0f;
    col1.w = 0.0f;
    dir1.x = 1.0f;
    dir1.y = -1.0f;
    dir1.z = 1.0f;
    dir1.w = 0.0f;
    FUN_0005c854(self->model, 1, &dir1, &col1);
    Cam *cam = DAT_003386b0->cam;
    if (self->node0 != 0)
        self->node0->SetPos(cam->GetPos());
    if (self->node1 != 0)
        self->node1->SetPos(cam->GetPos());
    for (int i = 0; i < ANIM_COUNT; i++) {
        if (i == 7 || i == 3)
            continue;
        Vec4 v;
        Cam *c = DAT_003386b0->cam;
        v.x = c->vel.x;
        v.y = c->vel.y;
        v.z = c->vel.z;
        v.w = c->vel.w;
        if (FUN_000224d8(&v, &v) > 400.0f && DAT_003386b0->mode == 7 && (DAT_002d5ab0 & 0x1000) != 0) {
            Apply(self->anims[i], self->model);
        }
    }
    if (self->sound != 0) {
        if (self->restart != 0) {
            self->restart = 0;
            FUN_00063ebc(self->sound, 65279.0f, 0.0f);
        } else {
            FUN_00063ebc(self->sound, 65279.0f, 0.8f);
        }
    }
    if (self->hasExtra != 0)
        FUN_0005f1e8(self->extra, 0);
    for (int i = 0; i < PLAYER_COUNT; i++) {
        Player *p = DAT_003386b0->players[i];
        if (p != 0 && p->hidden == 0 && self->effects != 0 && self->enabled != 0)
            self->UpdatePlayerEffect(i);
    }
}

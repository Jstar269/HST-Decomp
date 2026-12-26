/* HSTMATCH module=EBOOT.BIN start=0x000d3730 end=0x000d399c symbol=FUN_000d3730 lang=c++ rodata=0x2c0580 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane dsn8); exact match verified; names and types await human review. */
/* Rebuilds the aura of one player: frees the old one and creates a new grey one unless the player's motion or type
   rules it out. */
#pragma inline_depth(8)
enum { AURA_SIZE = 0x630, FLAG_AURA = 0x1000 };

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
};
struct Aura {
    virtual ~Aura();
    char pad004[0x600 - 0x004];
    Vec4 colour;            /* 0x600 */
    void SetColour(Vec4 c) { colour = c; }
};
struct Slot {
    int unk00[3];
    Aura *aura;             /* 0x0c */
};
struct Player {
    char pad000[0x4d8];
    bool serving;           /* 0x4d8 */
    char pad4d9[0x4e4 - 0x4d9];
    int phase;              /* 0x4e4 */
    int action;             /* 0x4e8 */
};
struct Game {
    char pad00[0x70];
    Player *players[4];     /* 0x70 */
    Player *GetPlayer(int i) { return players[i]; }
};
struct Texture;
struct Effect {
    char pad00[0x3c];
    Texture **textures;     /* 0x3c */
    char pad40[0x48 - 0x40];
    Slot *slots;            /* 0x48 */
    Slot *GetSlot(int i) { return &slots[i]; }
};
extern "C" {
extern unsigned DAT_002d5ab0;
extern Game *DAT_003386b0;
void *FUN_00000bcc(int size); /* operator new */
void FUN_0001f21c(Effect *effect, Aura *aura);
void FUN_00051398(Texture *texture, float depth);
void FUN_000513a0(Texture *texture, int mode);
int FUN_000b13c4(Player *player);
int FUN_000b3490(Player *player);
int FUN_000b34d0(Player *player);
Aura *FUN_000e985c(void *mem, Texture *texture);
}
inline void Destroy(Aura *&aura)
{
    if (aura) {
        delete aura;
        aura = 0;
    }
}
static inline int MotionKind(const Player *player)
{
    int phase = player->phase;
    switch (player->action) {
    case 0:
        switch (phase) {
        case 0:
            if (player->serving)
                return 6;
            return 8;
        case 1:
            return 1;
        case 2:
            return 2;
        }
        break;
    case 1:
        return 5;
    case 7:
        return 3;
    case 8:
    case 9:
    case 10:
        return 7;
    case 2:
        return 4;
    case 3:
        return 0;
    case 4:
        return 9;
    case 5:
        return 9;
    case 6:
        return 1;
    case 11:
        return 3;
    case 12:
        return 3;
    }
}
extern "C" void FUN_000d3730(Effect *self, int index, int texture)
{
    FUN_000513a0(self->textures[texture], 1);
    FUN_00051398(self->textures[texture], 4700.0f);

    Slot *slot = self->GetSlot(index);
    if (slot->aura)
        Destroy(slot->aura);

    Player *player = DAT_003386b0->GetPlayer(index);
    if ((DAT_002d5ab0 & FLAG_AURA) != 0) {
        int kind = MotionKind(player);
        if (FUN_000b3490(player) == 0 && FUN_000b34d0(player) == 0 && kind != 2 && kind != 1 && kind != 7
            && FUN_000b13c4(player) == 0) {
            Aura *aura = (Aura *)FUN_00000bcc(AURA_SIZE);
            if (aura)
                aura = FUN_000e985c(aura, self->textures[texture]);
            slot->aura = aura;
            FUN_0001f21c(self, slot->aura);
            slot->aura->SetColour(Vec4(128.0f, 128.0f, 128.0f, 128.0f));
        }
    }
}

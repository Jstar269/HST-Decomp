/* HSTMATCH module=hstp_trans_main.prx start=0x000d738c end=0x000d7660 symbol=FUN_000d738c lang=c++ rodata=0x002d07b0 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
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
extern const char DAT_0037c690[];
extern const char DAT_0037cd88[];
extern const char DAT_0037d234[];
extern const char DAT_0037c6c8[];
void FUN_000cb244(const char *, ...);
extern unsigned DAT_0037c440;
extern Game *DAT_003e19f0;
void *FUN_00000bcc(int size);
void FUN_0001ef34(Effect *effect, Aura *aura);
void FUN_00051d38(Texture *texture, float depth);
void FUN_00051d40(Texture *texture, int mode);
int FUN_000b43b0(Player *player);
int FUN_000b66a8(Player *player);
int FUN_000b66e8(Player *player);
Aura *FUN_000ee930(void *mem, Texture *texture);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_000cb244(DAT_0037c690, txt, DAT_0037c6c8, line); for (;;) {} } } while (0)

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
        default:
            HST_ASSERT(false, DAT_0037cd88, 3724);
            break;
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
extern "C" void FUN_000d738c(Effect *self, int index, int texture)
{
    FUN_00051d40(self->textures[texture], 1);
    FUN_00051d38(self->textures[texture], 4700.0f);

    Slot *slot = self->GetSlot(index);
    if (slot->aura)
        Destroy(slot->aura);

    Player *player = DAT_003e19f0->GetPlayer(index);
    if ((DAT_0037c440 & FLAG_AURA) != 0) {
        int kind = MotionKind(player);
        if (FUN_000b66a8(player) == 0 && FUN_000b66e8(player) == 0 && kind != 2 && kind != 1 && kind != 7
            && FUN_000b43b0(player) == 0) {
            Aura *aura = (Aura *)FUN_00000bcc(AURA_SIZE);
            if (aura)
                aura = FUN_000ee930(aura, self->textures[texture]);
            slot->aura = aura;
            HST_ASSERT(slot->aura, DAT_0037d234, 3765);
            FUN_0001ef34(self, slot->aura);
            slot->aura->SetColour(Vec4(128.0f, 128.0f, 128.0f, 128.0f));
        }
    }
}

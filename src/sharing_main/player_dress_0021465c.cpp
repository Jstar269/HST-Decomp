/* HSTMATCH module=hstp_trans_main.prx start=0x0021465c end=0x00214960 symbol=FUN_0021465c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6, from the draft wip/player_setup_00205df4.cpp); exact match verified; names and types await human review. */
/* Dress a player model: free the old slots and motions, apply the new outfit and load what it needs. */
struct Outfit {
    int character;            /* 0x00 */
    int unk04[5];             /* 0x04 */
};

struct Character {
    char pad00[0xc];
    unsigned char unk0c;      /* 0x0c */
    unsigned char unk0d;      /* 0x0d */
    char pad0e[0x24 - 0xe];
    unsigned char unk24;      /* 0x24 */
};

struct Model {
    virtual void s0();
    virtual void Update();
    char pad04[0x64 - 4];
    void *motions;            /* 0x64 */
};

struct Alloc {};

struct Vector {
    void **data;
    unsigned size;
    unsigned capacity;
    void shrink(int n, Alloc) { size -= n; }
    void *At(unsigned i) const { return data[i]; }
    void clear() { shrink(size, Alloc()); }
};

struct Player {
    Model *model;             /* 0x00 */
    int unk04;                /* 0x04 */
    int unk08;                /* 0x08 */
    Vector motions;           /* 0x0c */
    char pad18[0x48 - 0x18];
    int unk48;                /* 0x48 */
    int state;                /* 0x4c */
    int wait;                 /* 0x50 */
    Outfit outfit;            /* 0x54 */
    bool unk6c;               /* 0x6c */
    char pad6d[3];
    int unk70;                /* 0x70 */
    bool keep;                /* 0x74 */
    char pad75[3];
    unsigned char mode;       /* 0x78 */
};

extern "C" {
extern const int DAT_002d9848[6];
extern const char DAT_003977c8[];     /* "\n\n=====================================\n" */
extern const char DAT_003977f4[];     /* "IsFinishBGTask() == false %s:%d\n" */
extern const char DAT_00397818[];     /* "util_player.cpp" */
extern const char DAT_00397828[];     /* "=====================================\n\n" */
int FUN_00048e38(int);
void FUN_00214254(const char *, ...);
void FUN_00094a98(Model *, int);
void FUN_000569f4(void *, int);
void FUN_00011090(void *, const void *, unsigned);
Character *FUN_0019fc84(int);
void FUN_002134f0(Model *, bool *, bool *, bool *, const Outfit *, int, int, int, int, int, int);
void FUN_002138e4(Player *, int);
void FUN_00213b20(Player *, int, int);
void FUN_00058090(void *, int, void *, int);
void FUN_00096348(Model *);
void FUN_000942c8(Model *, int);
}

static inline int SlotKind(int i)
{
    if (i >= 0 && i < 6)
        return DAT_002d9848[i];
    return 0;
}

static inline void FreeSlot(Model *model, int i) { FUN_00094a98(model, SlotKind(i)); }

extern "C" void FUN_0021465c(Player *self, bool keep, const Outfit *outfit, int flags, int a, int b, unsigned char mode)
{
    self->keep = keep;
    if (!FUN_00048e38(0)) {
        FUN_00214254(DAT_003977c8);
        FUN_00214254(DAT_003977f4, DAT_00397818, 1008);
        FUN_00214254(DAT_00397828);
    }
    FUN_00048e38(1);
    if (!self->keep) {
        for (int i = 0; i < 6; i++)
            FreeSlot(self->model, i);
    }
    for (unsigned i = 0; i < self->motions.size; i++) {
        if (self->motions.data[i]) {
            FUN_000569f4(self->motions.data[i], 1);
            self->motions.data[i] = 0;
        }
    }
    self->motions.clear();
    self->unk6c = false;
    FUN_00011090(&self->outfit, outfit, sizeof(Outfit));
    bool body = false;
    bool face = false;
    bool motion = false;
    Character *character = FUN_0019fc84(outfit->character);
    int unk0d = character->unk0d;
    int unk0c = character->unk0c;
    self->mode = mode;
    int kind = mode;
    if (!self->keep) {
        FUN_002134f0(self->model, &face, &body, &motion, outfit, a, b, kind, unk0d, unk0c, 0);
    } else {
        FUN_002134f0(self->model, &face, &body, &motion, outfit, a, b, kind, unk0d, unk0c, 0);
        face = true;
        body = true;
        motion = true;
    }
    if (face)
        FUN_002138e4(self, self->outfit.character);
    if (body)
        FUN_00213b20(self, 1, kind);
    if (motion) {
        void *motions = self->model->motions;
        if (motions) {
            for (int i = 0; i < 6; i++)
                FUN_00058090(motions, i, self->motions.At(i), kind);
        }
    }
    FUN_00096348(self->model);
    self->unk70 = character->unk24;
    FUN_000942c8(self->model, flags);
    self->model->Update();
    if (self->state != 3)
        self->wait = 3;
    else if (self->wait)
        self->wait = 0;
    self->unk48 = 1;
}

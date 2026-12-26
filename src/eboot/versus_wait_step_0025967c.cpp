/* HSTMATCH module=EBOOT.BIN start=0x0025967c end=0x00259a1c symbol=FUN_0025967c lang=c++ */
/* Clone of src/sharing_main/versus_wait_step_00269b2c.cpp (hstclone.py tag a1225hEh): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Waiting step of the versus screen: takes over the profile of every player whose data changed, queues the reload of
   the model, and tells the match when all of them are ready. */
struct Slots {
    int unk000;               /* 0x000 */
    unsigned char loaded[4];  /* 0x004 */
    char pad008[0x1dc - 8];
    int busy[4];              /* 0x1dc */
    int reloads[5];           /* 0x1ec, deque of int */
    int unk200;               /* 0x200 */
    bool IsBusy(int i, int state) const { return busy[i] == state; }
    bool IsReady(int i) const { return loaded[i] && IsBusy(i, 0); }
    bool IsIdle() const { return !unk200; }
};

struct Look {
    short parts[6];           /* 0x00 */
    unsigned char face;       /* 0x0c */
    unsigned char skin;       /* 0x0d */
    char pad0e[0x66 - 0xe];
    unsigned char voice;      /* 0x66 */
    char pad67[200 - 0x67];
    Look &operator=(const Look &o);
};

struct Look;
extern "C" Look *FUN_00259a1c(Look *, const Look *);
inline Look &Look::operator=(const Look &o) { return *FUN_00259a1c(this, &o); }

struct Point { float x, y; };

struct Profile {
    Look look;                /* 0x000 */
    unsigned char unk0c8;     /* 0x0c8 */
    unsigned char unk0c9;
    unsigned char unk0ca;
    unsigned char unk0cb;
    char name[32];            /* 0x0cc */
    unsigned char unk0ec;     /* 0x0ec */
    unsigned char unk0ed;
    unsigned char changed;    /* 0x0ee */
    unsigned char unk0ef;
    unsigned char unk0f0;     /* 0x0f0 */
    int unk0f4;               /* 0x0f4 */
    int unk0f8;               /* 0x0f8 */
    float unk0fc;             /* 0x0fc */
    unsigned char unk100;     /* 0x100 */
    unsigned char locked;     /* 0x101 */
    int unk104;               /* 0x104 */
    char title[16];           /* 0x108 */
    Point unk118;             /* 0x118 */
};

struct Entry {
    char pad000[0xc];
    int unk00c;               /* 0x00c */
    char pad010[0x40 - 0x10];
    Profile profile;          /* 0x040 */
    char pad160[0x458 - 0x160];
};

struct Match {
    char unk000;
    unsigned char online;     /* 0x001 */
    char pad002[0x617 - 2];
    bool ready;               /* 0x617 */
    char pad618[0x1aa0 - 0x618];
    Entry entries[8];         /* 0x1aa0 */
};

struct Profiles {
    char pad000[0x18];
    Profile players[4];       /* 0x018 */
};

struct Buttons;

struct PlayerView {
    char pad000[0x14];
    Buttons *buttons;         /* 0x014 */
    char pad018[0xa4 - 0x18];
};

struct Screen {
    char pad000[0x60];
    Slots slots;              /* 0x060 */
    char pad264[0x270 - 0x264];
    PlayerView views[4];      /* 0x270 */
    char pad500[0x640 - 0x500];
    Match *match;             /* 0x640 */
    bool twoPlayers;          /* 0x644 */
    char pad645[0x6e8 - 0x645];
    int unk6e8[2];            /* 0x6e8 */
    Entry entries[4];         /* 0x6f0 */
    int PlayerCount() const { return twoPlayers ? 2 : 4; }
};

extern "C" {
extern Profiles DAT_003417b8;
void FUN_002543a4(Slots *);
void FUN_00254bd0(Slots *, int);
void FUN_0025a548(int *, const int *);
void FUN_00011090(void *, const void *, unsigned);
void FUN_0027fc70(int *, Buttons *, bool);
}

inline bool operator==(const Entry &a, const Entry &b)
{
    return a.profile.look.parts[0] == b.profile.look.parts[0]
        && a.profile.look.parts[1] == b.profile.look.parts[1]
        && a.profile.look.parts[2] == b.profile.look.parts[2]
        && a.profile.look.parts[3] == b.profile.look.parts[3]
        && a.profile.look.parts[4] == b.profile.look.parts[4]
        && a.profile.look.parts[5] == b.profile.look.parts[5]
        && a.profile.look.face == b.profile.look.face
        && a.profile.look.skin == b.profile.look.skin
        && a.profile.look.voice == b.profile.look.voice;
}

extern "C" void FUN_0025967c(Screen *self)
{
    FUN_002543a4(&self->slots);
    bool ready = true;
    for (int i = 0; i < self->PlayerCount(); i++) {
        if (self->match->online) {
            if (self->match->entries[4].unk00c <= 0) {
                ready = false;
                continue;
            }
            if (i == 1)
                continue;
        }
        if (!(self->entries[i] == self->match->entries[i])) {
            if (self->match->entries[i].profile.changed) {
                if (self->match->entries[i].profile.locked)
                    continue;
                FUN_00011090(&self->entries[i].profile.look, &self->match->entries[i].profile.look, sizeof(Look));
                DAT_003417b8.players[i] = self->match->entries[i].profile;
                int player = i;
                FUN_0025a548(self->slots.reloads, &player);
                FUN_00254bd0(&self->slots, player);
            }
        }
        if (!self->slots.IsReady(i))
            ready = false;
    }
    if (ready)
        self->match->ready = true;
    if (self->match->online)
        self->match->ready = ready && self->slots.IsIdle();
    for (int i = 0; i < self->PlayerCount(); i++)
        FUN_0027fc70(self->unk6e8, self->views[i].buttons, i == 0 ? 1 : 0);
}

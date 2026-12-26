/* HSTMATCH module=hstp_trans_main.prx start=0x000987e4 end=0x00098af8 symbol=FUN_000987e4 lang=c++ */
/* Reconstruction by an AI agent: port of shot_event_receive_000966ac.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Takes the shot another console has sent for a player: passes the receipt on to the local players' rows, copies the shot
   into the player when it is newer than the last one and plays it. */
#pragma inline_depth(8)

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

/* Shot as it is recorded and sent. */
struct ShotEvent {
    Vec4 pos;               /* 0x00 */
    Vec4 vel;               /* 0x10 */
    float spinX;            /* 0x20 */
    float spinY;            /* 0x24 */
    float gravity;          /* 0x28 */
    float unk2c;            /* 0x2c */
    int ended : 1;          /* 0x30 */
    int phase : 2;
    int low : 3;
    int unk30 : 26;
    short high;             /* 0x34 */
    signed char voice;      /* 0x36 */
    signed char unk37;      /* 0x37 */
    int serial;             /* 0x38 */

    int Order() const { return high << 2 | low; }
};

/* Row of a player in the online session. */
struct SessionRow {
    unsigned char active;   /* 0x00 */
    char pad01[0xc - 0x1];
    signed char received[4]; /* 0x0c */
    char pad10[0xf0 - 0x10];
    ShotEvent shot;         /* 0xf0 */
};

struct Player {
    char pad000[0x144];
    int team;               /* 0x144 */
    int index;              /* 0x148 */
    char pad14c[0x1b4 - 0x14c];
    bool remote;            /* 0x1b4 */
    char pad1b5[0x2b0 - 0x1b5];
    ShotEvent shot;         /* 0x2b0 */
};

struct Root {
    char pad00[0x70];
    Player *players[4];     /* 0x70 */
};

struct Rules {
    char pad00[0x45];
    bool singles;           /* 0x45 */
};

extern "C" {
extern Root *DAT_003e19f0;
extern bool DAT_003e19f8;
extern ShotEvent DAT_003e1a60;        /* last shot taken */
extern void *DAT_003e1e30;            /* online session */
extern Rules *DAT_003e1e84;
extern const char DAT_0037a738[];     /* "ReceiveShot %d %d\n" */
extern const char DAT_0037a6cc[];     /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_0037a720[];     /* "cmpValOld != cmpValNew" */
extern const char DAT_0037a704[];     /* "Player.cpp" */
void FUN_00097e3c(const char *, ...);
void FUN_00098af8(const SessionRow *row);
void FUN_000b3d2c(Player *player, const ShotEvent *shot, int now, int late);
void FUN_000b42c4(Player *player, const ShotEvent *shot);
SessionRow *FUN_000c8538(void *session, int index);
void FUN_000e0e68(Rules *rules, int value);
}

static inline bool IsRemote(const Player *player) { return DAT_003e19f8 && player->remote; }
static inline bool IsLocal(const Player *player) { return DAT_003e19f8 && !player->remote; }
static inline int PlayerCount() { return DAT_003e1e84->singles ? 2 : 4; }

/* Assertion of the debug build: prints the text and hangs. */
#define HST_ASSERT(cond, line) do { if (!(cond)) { FUN_00097e3c(DAT_0037a6cc, DAT_0037a720, DAT_0037a704, line); for (;;) {} } } while (0)

/* The shot counts as new when the phase, the end mark or the order differs from the last one. */
static inline bool IsNext(const ShotEvent &last, const ShotEvent &shot)
{
    bool next = false;
    if (last.phase != shot.phase) {
        next = true;
    } else if (!last.ended && shot.ended) {
        next = true;
    } else {
        int cmpValOld = last.Order();
        int cmpValNew = shot.Order();
        HST_ASSERT(cmpValOld != cmpValNew, 1427);
        if (cmpValOld > cmpValNew)
            next = true;
    }
    return next;
}

extern "C" bool FUN_000987e4(Player *self)
{
    if (IsRemote(self) && DAT_003e1e30) {
        SessionRow *row = FUN_000c8538(DAT_003e1e30, self->index);
        if (row->active && self->shot.serial != row->shot.serial) {
            const SessionRow *own = FUN_000c8538(DAT_003e1e30, self->index);
            signed char received = own->received[self->index];
            int count = PlayerCount();
            for (int i = 0; i < count; i++) {
                if (IsLocal(DAT_003e19f0->players[i])) {
                    SessionRow *other = FUN_000c8538(DAT_003e1e30, i);
                    other->received[self->index] = received;
                }
            }
            self->shot.serial = row->shot.serial;
            if (IsNext(DAT_003e1a60, row->shot)) {
                FUN_00097e3c(DAT_0037a738, self->team, self->index);
                self->shot = row->shot;
                FUN_00098af8(row);
                FUN_000e0e68(DAT_003e1e84, self->shot.unk37);
                if (self->shot.ended)
                    FUN_000b42c4(self, &self->shot);
                else
                    FUN_000b3d2c(self, &self->shot, 1, 1);
                return true;
            }
        }
    }
    return false;
}

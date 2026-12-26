/* HSTMATCH module=EBOOT.BIN start=0x000966ac end=0x00096994 symbol=FUN_000966ac lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6); exact match verified; names and types await human review. */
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
extern Root *DAT_003386b0;
extern bool DAT_003386b8;
extern ShotEvent DAT_00338720;        /* last shot taken */
extern void *DAT_00338af0;            /* online session */
extern Rules *DAT_00338b44;
extern const char DAT_002d4378[];     /* "ReceiveShot %d %d\n" */
void FUN_00096994(const char *, ...);
void FUN_000969c0(const SessionRow *row);
void FUN_000b0d40(Player *player, const ShotEvent *shot, int now, int late);
void FUN_000b12d8(Player *player, const ShotEvent *shot);
SessionRow *FUN_000c4ba0(void *session, int index);
void FUN_000dcd64(Rules *rules, int value);
}

static inline bool IsRemote(const Player *player) { return DAT_003386b8 && player->remote; }
static inline bool IsLocal(const Player *player) { return DAT_003386b8 && !player->remote; }
static inline int PlayerCount() { return DAT_00338b44->singles ? 2 : 4; }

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
        if (cmpValOld > cmpValNew)
            next = true;
    }
    return next;
}

extern "C" bool FUN_000966ac(Player *self)
{
    if (IsRemote(self) && DAT_00338af0) {
        SessionRow *row = FUN_000c4ba0(DAT_00338af0, self->index);
        if (row->active && self->shot.serial != row->shot.serial) {
            const SessionRow *own = FUN_000c4ba0(DAT_00338af0, self->index);
            signed char received = own->received[self->index];
            int count = PlayerCount();
            for (int i = 0; i < count; i++) {
                if (IsLocal(DAT_003386b0->players[i])) {
                    SessionRow *other = FUN_000c4ba0(DAT_00338af0, i);
                    other->received[self->index] = received;
                }
            }
            self->shot.serial = row->shot.serial;
            if (IsNext(DAT_00338720, row->shot)) {
                FUN_00096994(DAT_002d4378, self->team, self->index);
                self->shot = row->shot;
                FUN_000969c0(row);
                FUN_000dcd64(DAT_00338b44, self->shot.unk37);
                if (self->shot.ended)
                    FUN_000b12d8(self, &self->shot);
                else
                    FUN_000b0d40(self, &self->shot, 1, 1);
                return true;
            }
        }
    }
    return false;
}

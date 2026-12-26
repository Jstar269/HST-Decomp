/* HSTMATCH module=EBOOT.BIN start=0x000fb0d4 end=0x000fb2d0 symbol=FUN_000fb0d4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lanes fm7 and fm10); exact match verified; names and types await human review. */
/* Starts a player's voice clip: finds the current player's model when none is given, turns some types into their loud
   form and hands the clip to the sound pool. */
enum { PARTNER_VOICE = 4, SILENT_VOICE = 17 };
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
} __attribute__((aligned(16)));
struct Order {
    int player[4];
};
struct Skeleton {
    char pad00[0x8c];
    int active;             /* 0x8c */
};
struct Model {
    int unk00;
    int unk04;
    char pad08[0x58 - 0x08];
    Skeleton *skeleton;     /* 0x58 */
};
struct Player {
    char pad000[0x5bc];
    Model *model;           /* 0x5bc */
};
struct Game {
    char pad00[0x70];
    Player *players[4];     /* 0x70 */
    Player *GetPlayer(int i) { return players[i]; }
};
struct Profile {
    char pad00[0x45];
    unsigned char locked;   /* 0x45 */
    char pad46[0x50 - 0x46];
    int own;                /* 0x50 */
    char pad54[0x98 - 0x54];
    int watched;            /* 0x98 */
    bool IsOpen() const { return !locked; }
    int CurrentPlayer() const
    {
        int player = watched;
        if (player < 0)
            player = own;
        return player;
    }
};
struct Pool;
struct Sound {
    char pad00[0x88];
    Pool *pool;             /* 0x88 */
};
struct Voices {
    char pad00[0x3c];
    Sound *sound;           /* 0x3c */
};
extern "C" {
extern const Order DAT_002d8250;
extern Game *DAT_003386b0;
extern Profile *DAT_00338b44;
void FUN_000f5cd8(Pool *pool, int type, Skeleton *skeleton, int arg3, const Vec4 &position, int id);
}

extern "C" void FUN_000fb0d4(Voices *self, int type, Skeleton *skeleton, int arg3, int arg4, Vec4 position, int id, bool loud)
{
    if (type == PARTNER_VOICE && !DAT_00338b44->IsOpen())
        return;
    if (type == SILENT_VOICE)
        return;
    Skeleton *target;
    int part;
    if (skeleton) {
        target = skeleton;
        part = arg3;
    } else {
        int player = DAT_00338b44->CurrentPlayer();
        if (type == PARTNER_VOICE) {
            Order partner = DAT_002d8250;
            player = partner.player[player];
        }
        Model *model = DAT_003386b0->GetPlayer(player)->model;
        target = model->skeleton;
        part = model->unk04;
    }
    switch (type) {
    case 1:
    case 11:
    case 2:
    case 12:
    case 14:
    case 15:
    case 7:
        break;
    default:
        id = 0;
        break;
    }
    switch (type) {
    case 1:
    case 11:
        if (loud)
            type = 14;
        break;
    case 2:
    case 12:
        if (loud)
            type = 15;
        break;
    case 0:
        if (loud)
            type = 7;
        break;
    }
    position = Vec4(0.0f, 0.0f, 0.0f, 1.0f);
    if (target && target->active && self->sound && self->sound->pool)
        FUN_000f5cd8(self->sound->pool, type, target, part, position, id);
}

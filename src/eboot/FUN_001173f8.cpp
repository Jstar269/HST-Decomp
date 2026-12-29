/* HSTMATCH module=EBOOT.BIN start=0x001173f8 end=0x001178f0 symbol=FUN_001173f8 lang=c++ helpers=FUN_00116f98@0x00116f98-0x00116fc4 */
/* Reconstruction by an AI agent from the disassembly, corrected by an AI agent (Claude Code, claude-opus-5-6): the loop over the players indexes the arrays, the shot flags are bit fields and the matrix has rows; exact match verified; names and types await human review. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

struct Vec4 {
    float x, y, z, w;
};

struct Quat {
    float x, y, z, w;
};

struct Matrix4 {
    Vec4 row[4];
    Matrix4 &operator=(const Matrix4 &o) {
        row[0].x = o.row[0].x;
        row[0].y = o.row[0].y;
        row[0].z = o.row[0].z;
        row[0].w = o.row[0].w;
        row[1].x = o.row[1].x;
        row[1].y = o.row[1].y;
        row[1].z = o.row[1].z;
        row[1].w = o.row[1].w;
        row[2].x = o.row[2].x;
        row[2].y = o.row[2].y;
        row[2].z = o.row[2].z;
        row[2].w = o.row[2].w;
        row[3].x = o.row[3].x;
        row[3].y = o.row[3].y;
        row[3].z = o.row[3].z;
        row[3].w = o.row[3].w;
        return *this;
    }
};

struct ShotPart {
    short s;
    u8 b;
    u8 pad3;
    float f;
    int pad8;
};

struct PlayerFrame {
    Quat rot;               // 0x00
    Vec4 pos;               // 0x10
    u16 f20;                // 0x20
    struct {
        char b0 : 3;          // 0x22
        char b1 : 5;
        char b2 : 2;          // 0x23
        char b3 : 1;
        char b4 : 1;
        char b5 : 1;
        char b6 : 3;
    } flags;
    int f24;                // 0x24
    int f28;                // 0x28
    int pad2c;              // 0x2c
    ShotPart parts[2];      // 0x30 (2 * 12 = 24 bytes)
    int f48;                // 0x48 (72)
    int f4c;                // 0x4c (76)
    u8 f50;                 // 0x50 (80)
    u8 f51[2];              // 0x51 (81..82)
    u8 f53;                 // 0x53 (83)
    u8 f54;                 // 0x54 (84)
    u8 f55;                 // 0x55 (85)
    u8 pad56[2];            // 0x56
    int f58;                // 0x58 (88)
    int pad5c;              // 0x5c
};

struct CommonFrame {
    Vec4 v;
    float f0, f1, f2, f3, f4, f5;
    short s0;
    u16 s1;
} __attribute__((aligned(16)));

struct ReplayShot {
    Vec4 pos;               // 0x00
    u8 pad10[32];           // 0x10..0x2f
    struct {
        char b0 : 3;          // 0x30
        char player : 3;      // whose shot it is
        char b2 : 2;
        char b3 : 1;          // 0x31
        char kind : 5;
        char b5 : 2;
    } flags;
    u8 pad32[6];            // 0x32..0x37
    int f38;                // 0x38 (56)
    u8 pad3c[4];            // 0x3c..0x3f
    int f40;                // 0x40 (64)
    u8 pad44[12];           // 0x44..0x4f
    Vec4 vec_50;            // 0x50..0x5f (80)
    u8 pad60;               // 0x60 (96)
    u8 f61;                 // 0x61 (97)
    u8 pad62[14];           // 0x62..0x6f
};                          // 0x70 (112 bytes)

struct PartElement {
    int s;                  // 0x00
    u8 pad4[4];             // 0x04
    u8 b;                   // 0x08
    u8 pad9[11];            // 0x09
    float f;                // 0x14 (20)
    u8 pad18[28];           // 0x18..0x33 (20 + 4 + 28 = 52 bytes)
};

struct PartData {
    u8 pad0[240];           // 0x00
    PartElement elements[2];// 0xf0
};

struct SubPlayer {
    u8 pad0[88];            // 0x00
    PartData *parts;        // 0x58 (88)
};

struct Player {
    u8 pad0[360];           // 0x00
    int f168;               // 0x168 (360)
    u8 pad16c[996];         // 0x16c (364 + 996 = 1360 = 0x550)
    Matrix4 mtx;            // 0x550 (1360..1423, 64 bytes)
    u8 pad590[16];          // 0x590 (1424..1439, 16 bytes)
    Vec4 scale;             // 0x5a0 (1440..1455, 16 bytes)
    u8 f5b0[2];             // 0x5b0 (1456)
    u8 pad5b2[2];           // 0x5b2
    int f5b4;               // 0x5b4 (1460)
    u8 f5b8;                // 0x5b8 (1464)
    char f5b9;              // 0x5b9 (1465)
    u8 pad5ba[2];           // 0x5ba
    SubPlayer *sub;         // 0x5bc (1468)
};

struct MatchData {
    u8 pad0[112];           // 0x00
    Player *players[4];     // 0x70 (112)
};

struct CameraData {
    u8 pad0[2416];          // 0x00
    CommonFrame frame;      // 0x970 (2416)
    inline void RecordTo(CommonFrame &dst) const {
        dst = frame;
    }
};

struct ReplayObj {
    void *vtable;           // 0x00
    u8 pad4[60];            // 0x04
    u8 f40;                 // 0x40 (64)
    u8 pad41[23];           // 0x41
    int f58;                // 0x58 (88)
    int f5c;                // 0x5c (92)
    u8 pad60[4];            // 0x60
    int f64;                // 0x64 (100)
    u8 pad68[4];            // 0x68
    int f6c;                // 0x6c (108)
    u8 pad70[16];           // 0x70
    ReplayShot shots[9];    // 0x80 (128)
    PlayerFrame *player_replays[4][9]; // 0x470 (1136)
    CommonFrame *camera_replays[9];    // 0x500 (1280)
};

extern "C" MatchData *DAT_003386b0;
extern "C" CameraData *DAT_0034b5dc;
extern "C" const char DAT_002d9400[];
extern "C" const char DAT_002d9410[];

extern "C" static void FUN_00116f98(...)
{
}

extern "C" void FUN_00093a90(Vec4 *, SubPlayer *);
extern "C" void FUN_00022434(Vec4 *, const void *, const void *);
extern "C" void FUN_00022450(Vec4 *, const void *, const void *);
extern "C" void FUN_0001d3ac(Quat *, const Matrix4 *);
extern "C" void FUN_000ae5a0(Player *, PlayerFrame *);
extern "C" u8 FUN_000b21cc(Player *, int *, u8 *);

static inline Vec4 SubVec(const Vec4 *a, const Vec4 *b) {
    Vec4 r;
    FUN_00022434(&r, a, b);
    return r;
}

extern "C" void FUN_001173f8(ReplayObj *self) {
    Vec4 pos;
    Matrix4 mtx;
    Vec4 scale;
    Quat rot;

    int i;
    PlayerFrame *pf;
    Player *player;
    ReplayShot *shot;

    if (self->f5c < 0) {
        return;
    }
    shot = &self->shots[self->f5c];
    if (self->f6c == 0) {
        if (shot->f61 != 0 || shot->flags.kind == 1) {
            shot->vec_50.x = 0.0f;
            shot->vec_50.y = 0.0f;
            shot->vec_50.z = 0.0f;
            shot->vec_50.w = 0.0f;
        } else {
            Player *p0 = DAT_003386b0->players[shot->flags.player];
            FUN_00093a90(&pos, p0->sub);
            shot->vec_50 = SubVec(&shot->pos, &pos);
            scale = p0->scale;
            FUN_00022450(&shot->vec_50, &shot->vec_50, &scale);
            shot->vec_50.y = 0.0f;
            shot->vec_50.w = 0.0f;
        }
    }
    if (self->f6c < 150) {
        for (i = 0; i < 4; i++) {
            player = DAT_003386b0->players[i];
            if (player != 0) {
                pf = self->player_replays[i][self->f5c] + self->f6c;
                pf->f48 = player->f168;
                mtx = player->mtx;
                FUN_0001d3ac(&rot, &mtx);
                pf->rot = rot;
                pf->pos = mtx.row[3];
                pf->f20 = 0;
                pf->flags.b0 = 0;
                pf->flags.b1 = 0;
                pf->flags.b2 = 0;
                pf->flags.b3 = 0;
                pf->flags.b4 = 0;
                pf->flags.b5 = 0;
                pf->flags.b6 = 7;
                pf->f24 = 0;
                pf->f28 = 0;
                FUN_000ae5a0(player, pf);
                SubPlayer *sub = player->sub;
                for (unsigned int t = 0; t < 2; t++) {
                    pf->f51[t] = player->f5b0[t];
                    float f = sub->parts ? sub->parts->elements[t].f : 0.0f;
                    u8 b = sub->parts ? sub->parts->elements[t].b : 0;
                    short s = sub->parts ? sub->parts->elements[t].s : -1;
                    pf->parts[t].s = s;
                    pf->parts[t].b = b;
                    pf->parts[t].f = f;
                }
                pf->f4c = player->f5b4;
                pf->f50 = player->f5b8;
                pf->f54 = FUN_000b21cc(player, &pf->f58, &pf->f53);
                pf->f55 = player->f5b9;
            }
        }
        DAT_0034b5dc->RecordTo(self->camera_replays[self->f5c][self->f6c]);
        self->f6c++;
        shot->f40 = self->f6c;
    } else {
        if (!self->f40) {
            self->f40 = 1;
            FUN_00116f98(DAT_002d9400, DAT_002d9410, 397);
        }
    }
    self->shots[self->f64].f38 = -self->f58;
    self->f58++;
}

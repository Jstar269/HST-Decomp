/* HSTMATCH module=hstp_trans_main.prx start=0x000a2d44 end=0x000a3b70 symbol=FUN_000a2d44 lang=c++ data=0x0037ab3c */
/* Reconstruction by an AI agent: port of player_ready_motion_000a0738.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Chooses the motion a player shows between two points, with the call that goes with it: after the match, after a set or a game, or by chance after the point; then puts them at a random place in the back half of their side, looking along the court. */
#pragma inline_depth(8)

#define MOTION_NONE (-1)
#define SOUND_NONE 208
#define CHOICES 20

/* Motions a player keeps doing when they already do them */
#define MOTION_SIT 60
#define MOTION_SIT_END 224
#define MOTION_REST 61
#define MOTION_REST_END 225

/* Groups of the table of chances */
#define CHANCES_TIRED 0
#define CHANCES_WON 1
#define CHANCES_WON_CLOSE 2
#define CHANCES_LOST 3
#define CHANCES_NONE 5

#define COURT_HALF_LENGTH (13.0f * 0.9144f)     /* 13 yards */
#define COURT_HALF_WIDTH (6.0f * 0.9144f)

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Mat4 { Vec4 r0, r1, r2, r3; };

struct Random {
    unsigned seed;
    float Next()
    {
        seed = seed * 0x343fd + 0x269ec3;
        return (1.0f / 32768.0f) * (float)(seed >> 16 & 0x7fff);
    }
    int Below(int n) { return (int)((float)n * Next()); }
    float Between(float lo, float hi) { return lo + (hi - lo) * Next(); }
};

struct Track {
    char pad00[0xf0];
    int motion;                 /* 0x0f0 */
    char padf4[0x124 - 0xf4];
    int last_motion;            /* 0x124 */
};

struct FaceClip {
    char pad00[0x10];
    float start;                /* 0x10 */
};

struct Face {
    char pad00[0xa4];
    FaceClip *clip;             /* 0xa4 */
    char pada8[0xc0 - 0xa8];
    bool stopped;               /* 0xc0 */
};

struct Model {
    char pad00[0x50];
    Face *face;                 /* 0x50 */
    char pad54[0x58 - 0x54];
    Track *track;               /* 0x58 */
    int Motion() const { return track ? track->motion : MOTION_NONE; }
    int LastMotion() const { return track ? track->last_motion : MOTION_NONE; }
};

struct Chara {
    char pad00[0x2d];
    char npc_name[1];           /* 0x2d */
};

struct Player {
    char pad000[0x144];
    int team;                   /* 0x144 */
    int slot;                   /* 0x148 */
    char pad14c[0x154 - 0x14c];
    Chara *chara;               /* 0x154 */
    int is_npc;                 /* 0x158 */
    char pad15c[0x164 - 0x15c];
    int npc_kind;               /* 0x164 */
    Random random;              /* 0x168 */
    char pad16c[0x1a0 - 0x16c];
    Vec4 place;                 /* 0x1a0 */
    char pad1b0[0x4f4 - 0x1b0];
    bool posing;                /* 0x4f4 */
    int call;                   /* 0x4f8 sound of the pose */
    char pad4fc[0x550 - 0x4fc];
    Mat4 mat;                   /* 0x550 */
    char pad590[0x5bc - 0x590];
    Model *model;               /* 0x5bc */
};

struct Match {
    char pad00[0x70];
    Player *players[4];         /* 0x70 */
};

struct Rules {
    char pad00[0x45];
    unsigned char singles;      /* 0x45 */
    char pad46[0x5f - 0x46];
    unsigned char unk5f;        /* 0x5f */
    char pad60[1];
    unsigned char unk61;        /* 0x61 */
    unsigned char unk62;        /* 0x62 */
    char pad63[0x98 - 0x63];
    int point_player;           /* 0x98 who made the last point */
    int point_team;             /* 0x9c */
    unsigned game_team;         /* 0xa0 */
    unsigned set_team;          /* 0xa4 */
    char pada8[0xb8 - 0xa8];
    int sets[2];                /* 0xb8 */
    bool Won(int team) const { return point_team == team; }
    bool IsDoubles() const { return !singles; }
};

struct Pose {
    int won;                    /* motion after a point won */
    int lost;
    int next;                   /* motion that follows */
};

struct NpcPoses;

struct Weights { unsigned char v[CHOICES]; };

extern "C" {
void FUN_00097e3c(const char *, ...);
extern const char DAT_0037a6cc[];         /* "assertion ..." */
extern const char DAT_0037a704[];         /* file name */
extern Match *DAT_003e19f0;
extern NpcPoses *DAT_003e1df0;
extern Rules *DAT_003e1e84;
extern const Pose DAT_002cfdb0[CHOICES];
extern const int DAT_0037ab14[4];       /* calls after a point won, the last one for singles */
extern const int DAT_0037ab24[3];       /* the same for a guest */
extern const int DAT_0037ab30[3];       /* calls of a guest after a point lost, the first one for doubles */
extern Mat4 DAT_002cc260;         /* identity */
bool FUN_000e3144(Rules *);
bool FUN_000e23f4(Rules *, int);
bool FUN_000e2424(Rules *, int);
bool FUN_000e2454(Rules *, int);
Weights *FUN_000b603c(Player *);
int FUN_000b7180(NpcPoses *, const char *, int, int);
void *FUN_00011090(void *, const void *, unsigned);
Vec4 *FUN_00022540(Vec4 *, const Vec4 *);
Vec4 *FUN_00022520(Vec4 *, const Vec4 *, const Vec4 *);
void FUN_000b53d0(Player *, float, int, bool, int, bool, float, bool, int, int, float);
void FUN_0005fe20(float, Face *, int);
void FUN_0005ff00(Face *, float);
}

inline void Normalize(Vec4 &v) { FUN_00022540(&v, &v); v.w = 0.0f; }
inline void Cross(Vec4 &out, const Vec4 &a, const Vec4 &b) { FUN_00022520(&out, &a, &b); }

/* Axes from the way to look and a rough up; the place is the caller's. */
static inline void LookAlong(Mat4 &m, const Vec4 &way, const Vec4 &up, const Vec4 &pos)
{
    m.r2 = way;
    m.r1 = up;
    Normalize(m.r1);
    Cross(m.r0, m.r1, m.r2);
    Normalize(m.r0);
    Cross(m.r2, m.r0, m.r1);
    m.r3 = pos;
}

extern "C" void FUN_000a2d44(Player *self)
{
    self->posing = true;
    self->call = SOUND_NONE;
    int chances;
    int animNoA;
    bool guest;
    int animNoB;
    bool keep;
    int face;
    animNoA = MOTION_NONE;
    chances = CHANCES_NONE;
    guest = false;
    animNoB = MOTION_NONE;
    keep = false;
    face = MOTION_NONE;
    if (self->model->Motion() == MOTION_SIT || self->model->Motion() == MOTION_SIT_END) {
        animNoA = MOTION_SIT_END;
        keep = true;
        face = self->model->Motion();
    } else if (self->model->Motion() == MOTION_REST || self->model->Motion() == MOTION_REST_END) {
        animNoA = MOTION_REST_END;
        keep = true;
        face = self->model->Motion();
    } else if (FUN_000e3144(DAT_003e1e84) || DAT_003e1e84->set_team <= 1) {
        bool won = DAT_003e1e84->point_team == self->team;
        if (self->is_npc == 0) {
            int n = self->random.Below(2);
            if (won) {
                if (FUN_000e3144(DAT_003e1e84))
                    n = 0;
                else if (DAT_003e1e84->singles && DAT_003e1e84->sets[self->team] == 1)
                    n = 1;
                animNoA = 166 + n * 2;
                self->call = 114 + n;
            } else {
                animNoA = 170 + n * 2;
                self->call = 116 + n;
            }
        } else if (won) {
            animNoA = 186 + FUN_000b7180(DAT_003e1df0, self->chara->npc_name, 4, self->npc_kind) * 2;
            self->call = 114;
        } else {
            animNoA = 192 + FUN_000b7180(DAT_003e1df0, self->chara->npc_name, 5, self->npc_kind) * 2;
            self->call = 116;
        }
    } else if (DAT_003e1e84->game_team <= 1) {
        bool won = DAT_003e1e84->point_team == self->team;
        if (self->is_npc == 0) {
            int n = self->random.Below(2);
            if (won) {
                animNoA = 158 + n * 2;
                self->call = 104 + n;
            } else {
                if (DAT_003e1e84->IsDoubles())
                    n = 0;
                animNoA = 162 + n * 2;
                self->call = 106 + n;
            }
        } else {
            guest = true;
        }
    } else if ((unsigned)DAT_003e1e84->point_team <= 1) {
        Weights *table = FUN_000b603c(self);
        if (self->slot == DAT_003e1e84->point_player &&
            (FUN_000e23f4(DAT_003e1e84, -1) || FUN_000e2424(DAT_003e1e84, -1) || FUN_000e2454(DAT_003e1e84, -1))) {
            chances = CHANCES_TIRED;
        } else if (DAT_003e1e84->point_team == self->team) {
            if (DAT_003e1e84->unk5f || DAT_003e1e84->unk62 || DAT_003e1e84->unk61)
                chances = CHANCES_WON_CLOSE;
            else
                chances = CHANCES_WON;
        } else {
            chances = CHANCES_LOST;
        }
        unsigned char ratio[CHOICES];
    FUN_00011090(ratio, &table[chances], sizeof(ratio));
        int ratioTotal = 0;
        for (unsigned i = 0; i < CHOICES; i++) {
            for (int j = 0; j < self->slot; j++) {
                int other = DAT_003e19f0->players[j]->model->LastMotion();
                if (other >= 198 && other < 224 && other == DAT_002cfdb0[i].next)
                    ratio[i] = 0;
            }
            ratioTotal += ratio[i];
        }
        if (!(ratioTotal > 0)) {
            FUN_00097e3c(DAT_0037a6cc, "ratioTotal > 0", DAT_0037a704, 5505);
            for (;;) {}
        }
        int rest = self->random.Below(ratioTotal);
        unsigned i;
        for (i = 0; i < CHOICES - 1; i++) {
            rest -= ratio[i];
            if (rest < 0)
                break;
        }
        if (DAT_003e1e84->Won(self->team))
            animNoA = DAT_002cfdb0[i].won;
        else
            animNoA = DAT_002cfdb0[i].lost;
        if (!(animNoA >= 0)) {
            FUN_00097e3c(DAT_0037a6cc, "animNoA >= 0", DAT_0037a704, 5520);
            for (;;) {}
        }
        animNoB = DAT_002cfdb0[i].next;
        if (self->is_npc == 0) {
            bool doubles = DAT_003e1e84->IsDoubles();
            if (doubles && animNoA == 164)
                animNoA = 162;
            switch (animNoA) {
            case 158:
                self->call = 104;
                break;
            case 160:
                self->call = 105;
                break;
            case 162:
                self->call = 106;
                break;
            case 164:
                self->call = 107;
                break;
            default:
                if (DAT_003e1e84->Won(self->team)) {
                    int n = 4;
                    if (doubles)
                        n--;
                    self->call = DAT_0037ab14[self->random.Below(n)];
                } else if (doubles || self->random.Next() < 0.5f) {
                    self->call = 106;
                } else {
                    self->call = 107;
                }
                break;
            }
        } else {
            switch (animNoA) {
            case 174:
            case 176:
            case 178:
            case 180:
            case 182:
            case 184:
                guest = true;
                break;
            default:
                if (DAT_003e1e84->Won(self->team)) {
                    int n = 3;
                    if (DAT_003e1e84->IsDoubles())
                        n--;
                    self->call = DAT_0037ab24[self->random.Below(n)];
                } else {
                    int n = 3;
                    if (DAT_003e1e84->IsDoubles())
                        n -= 2;
                    self->call = DAT_0037ab30[self->random.Below(n)];
                }
                break;
            }
        }
    }
    if (guest) {
        int n = self->random.Below(2);
        if (DAT_003e1e84->point_team == self->team) {
            animNoA = 174 + FUN_000b7180(DAT_003e1df0, self->chara->npc_name, n, self->npc_kind) * 2;
            self->call = 104 + n;
        } else {
            if (DAT_003e1e84->IsDoubles())
                n = 0;
            animNoA = 180 + FUN_000b7180(DAT_003e1df0, self->chara->npc_name, 2 + n, self->npc_kind) * 2;
            self->call = 106 + n;
        }
        chances = CHANCES_NONE;
    }
    if (chances == CHANCES_WON_CLOSE)
        self->call = SOUND_NONE;

    float near_x = DAT_003e1e84->singles ? 0.0f : 1.5f;
    float far_x = COURT_HALF_WIDTH - 3.0f;
    float min_z = -COURT_HALF_LENGTH / 2.0f;
    float max_z = -COURT_HALF_LENGTH + 2.0f;
    if (DAT_003e1e84->singles) {
        if (self->place.x < 0.0f) {
            near_x *= -1.0f;
            far_x *= -1.0f;
        }
    } else {
        Player *partner = DAT_003e19f0->players[(self->slot + 2) % 4];
        if (self->place.x < partner->place.x) {
            near_x *= -1.0f;
            far_x *= -1.0f;
        }
        if (self->place.z < partner->place.z) {
            min_z = (min_z + max_z) / 2.0f;
            min_z -= 0.5f;
        } else {
            max_z = (min_z + max_z) / 2.0f;
            max_z += 0.5f;
        }
    }
    self->mat.r3.x = self->random.Between(near_x, far_x);
    self->mat.r3.z = self->random.Between(min_z, max_z);
    self->mat.r3.y = 0.0f;
    self->mat.r3.w = 1.0f;
    LookAlong(self->mat, DAT_002cc260.r2, DAT_002cc260.r1, self->mat.r3);
        if (!(animNoA >= 0)) {
        FUN_00097e3c(DAT_0037a6cc, "animNoA >= 0", DAT_0037a704, 5702);
        for (;;) {}
    }
    FUN_000b53d0(self, 0.0f, animNoA, keep, animNoB, keep, 0.0f, true, 0, 0, 0.0f);
    if (face >= 0) {
        Face *f = self->model->face;
        if (f) {
            FUN_0005fe20(0.0f, f, face);
            f->stopped = false;
            FUN_0005ff00(f, f->clip ? f->clip->start : 0.0f);
        }
    }
}

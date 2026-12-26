/* HSTMATCH module=EBOOT.BIN start=0x001b0958 end=0x001b0ef8 symbol=FUN_001b0958 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Loads the gallery's voices for a singles match: one random cheer of a man, one of a woman, and one random gasp. */
struct Match {
    char pad00[0x45];
    unsigned char singles;  /* 0x45 */
    bool IsDoubles() const { return !singles; }
};

struct Gallery {
    int sounds[0x768 / 4];  /* 0x000 */
    int faceVoices[9];      /* 0x768 */
    int cheerMan;           /* 0x78c */
    int cheerWoman;         /* 0x790 */
    int gasp;               /* 0x794 */
    unsigned char wide[4];  /* 0x798 */
    int court;              /* 0x79c */
    int defaultCourt;       /* 0x7a0 */
};

enum {
    CHEERS = 10, SIDES = 2, GASPS = 2, WOMAN_CHEER_OFFSET = 20, WOMAN_GASP_OFFSET = 4,
    CHEER_CUES = 378, CHEER_CUES_DOUBLES = 418, GASP_CUES = 458, GASP_CUES_DOUBLES = 466
};

extern "C" {
extern Match *DAT_00338b44;
extern unsigned DAT_0034178c;
extern unsigned char DAT_003417be;
extern char DAT_0030ebf4[];
extern char DAT_002c619c[];         /* "" */
extern char DAT_002c61a0[];         /* "_rev" */
extern char DAT_002e9644[];         /* "db" */
extern char DAT_002e9648[];         /* "sg" */
extern const char DAT_002e964c[];   /* "game/900_sound/005_gal%s_m%02d_%02d%s.xb" */
extern const char DAT_002e9678[];   /* "game/900_sound/005_gal%s_w%02d_%02d%s.xb" */
extern const char DAT_002e96a4[];   /* "game/900_sound/006_gaa%s_m%02d_%02d%s.xb" */
extern const char DAT_002e96d0[];   /* "game/900_sound/006_gaa%s_w%02d_%02d%s.xb" */
void FUN_0001ca58(char *text, const char *format, ...);
void FUN_0001cb88(char *path);
void FUN_001b0ef8(Gallery *self, int cue, int, int, int);
int FUN_001b1744(int court);
}

static inline bool IsDoubles()
{
    return DAT_00338b44 != 0 && DAT_00338b44->IsDoubles();
}

static inline int Rand()
{
    DAT_0034178c = DAT_0034178c * 0x343fd + 0x269ec3;
    return (DAT_0034178c >> 16) & 0x7fff;
}

static inline char *CourtSuffix(Gallery *self)
{
    int court = self->court;
    if (court < 0)
        court = self->defaultCourt;
    return FUN_001b1744(court) ? DAT_002c61a0 : DAT_002c619c;
}

extern "C" void FUN_001b0958(Gallery *self)
{
    int cheerCues;
    if (IsDoubles())
        cheerCues = CHEER_CUES_DOUBLES;
    else
        cheerCues = CHEER_CUES;
    char *kind;
    if (IsDoubles())
        kind = DAT_002e9644;
    else
        kind = DAT_002e9648;
    if (!IsDoubles()) {
        int number = Rand() % CHEERS;
        int side = Rand() % SIDES;
        if (DAT_003417be) {
            number = 0;
            side = 0;
        }
        int cue = cheerCues + number * 2 + side;
        FUN_0001ca58(DAT_0030ebf4, DAT_002e964c, kind, number, side, CourtSuffix(self));
        FUN_001b0ef8(self, cue, 0, 0, 0);
        FUN_0001cb88(DAT_0030ebf4);
        self->cheerMan = self->sounds[cue];

        int womanNumber = Rand() % CHEERS;
        int womanSide = Rand() % SIDES;
        if (DAT_003417be) {
            womanNumber = 0;
            womanSide = 0;
        }
        int womanCue = cheerCues + womanNumber * 2 + womanSide + WOMAN_CHEER_OFFSET;
        FUN_0001ca58(DAT_0030ebf4, DAT_002e9678, kind, womanNumber, womanSide, CourtSuffix(self));
        FUN_001b0ef8(self, womanCue, 0, 0, 0);
        FUN_0001cb88(DAT_0030ebf4);
        self->cheerWoman = self->sounds[cue];
    }
    if (IsDoubles())
        return;
    int gaspCues = IsDoubles() ? GASP_CUES_DOUBLES : GASP_CUES;
    if (Rand() % 2) {
        int number = Rand() % GASPS;
        int side = Rand() % SIDES;
        if (DAT_003417be) {
            number = 0;
            side = 0;
        }
        int cue = gaspCues + number * 2 + side;
        FUN_0001ca58(DAT_0030ebf4, DAT_002e96a4, kind, number, side, CourtSuffix(self));
        FUN_001b0ef8(self, cue, 0, 0, 0);
        FUN_0001cb88(DAT_0030ebf4);
        self->gasp = self->sounds[cue];
    } else {
        int number = Rand() % GASPS;
        int side = Rand() % SIDES;
        if (DAT_003417be) {
            number = 0;
            side = 0;
        }
        int cue = gaspCues + number * 2 + side + WOMAN_GASP_OFFSET;
        FUN_0001ca58(DAT_0030ebf4, DAT_002e96d0, kind, number, side, CourtSuffix(self));
        FUN_001b0ef8(self, cue, 0, 0, 0);
        FUN_0001cb88(DAT_0030ebf4);
        self->gasp = self->sounds[cue];
    }
}

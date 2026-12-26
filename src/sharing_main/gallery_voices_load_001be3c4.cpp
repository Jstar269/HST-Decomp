/* HSTMATCH module=hstp_trans_main.prx start=0x001be3c4 end=0x001be964 symbol=FUN_001be3c4 lang=c++ */
/* Reconstruction by an AI agent: port of gallery_voices_load_001b0958.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern Match *DAT_003e1e84;
extern unsigned DAT_003eaac8;
extern unsigned char DAT_003eaaf6;
extern char DAT_003b7ebc[];
extern char DAT_002d66ac[];         /* "" */
extern char DAT_002d66b0[];         /* "_rev" */
extern char DAT_003910cc[];         /* "db" */
extern char DAT_003910d0[];         /* "sg" */
extern const char DAT_003910d4[];   /* "game/900_sound/005_gal%s_m%02d_%02d%s.xb" */
extern const char DAT_00391100[];   /* "game/900_sound/005_gal%s_w%02d_%02d%s.xb" */
extern const char DAT_0039112c[];   /* "game/900_sound/006_gaa%s_m%02d_%02d%s.xb" */
extern const char DAT_00391158[];   /* "game/900_sound/006_gaa%s_w%02d_%02d%s.xb" */
void FUN_0001c5f4(char *text, const char *format, ...);
void FUN_0001c73c(char *path);
void FUN_001be964(Gallery *self, int cue, int, int, int);
int FUN_001bf768(int court);
}

static inline bool IsDoubles()
{
    return DAT_003e1e84 != 0 && DAT_003e1e84->IsDoubles();
}

static inline int Rand()
{
    DAT_003eaac8 = DAT_003eaac8 * 0x343fd + 0x269ec3;
    return (DAT_003eaac8 >> 16) & 0x7fff;
}

static inline char *CourtSuffix(Gallery *self)
{
    int court = self->court;
    if (court < 0)
        court = self->defaultCourt;
    return FUN_001bf768(court) ? DAT_002d66b0 : DAT_002d66ac;
}

extern "C" void FUN_001be3c4(Gallery *self)
{
    int cheerCues;
    if (IsDoubles())
        cheerCues = CHEER_CUES_DOUBLES;
    else
        cheerCues = CHEER_CUES;
    char *kind;
    if (IsDoubles())
        kind = DAT_003910cc;
    else
        kind = DAT_003910d0;
    if (!IsDoubles()) {
        int number = Rand() % CHEERS;
        int side = Rand() % SIDES;
        if (DAT_003eaaf6) {
            number = 0;
            side = 0;
        }
        int cue = cheerCues + number * 2 + side;
        FUN_0001c5f4(DAT_003b7ebc, DAT_003910d4, kind, number, side, CourtSuffix(self));
        FUN_001be964(self, cue, 0, 0, 0);
        FUN_0001c73c(DAT_003b7ebc);
        self->cheerMan = self->sounds[cue];

        int womanNumber = Rand() % CHEERS;
        int womanSide = Rand() % SIDES;
        if (DAT_003eaaf6) {
            womanNumber = 0;
            womanSide = 0;
        }
        int womanCue = cheerCues + womanNumber * 2 + womanSide + WOMAN_CHEER_OFFSET;
        FUN_0001c5f4(DAT_003b7ebc, DAT_00391100, kind, womanNumber, womanSide, CourtSuffix(self));
        FUN_001be964(self, womanCue, 0, 0, 0);
        FUN_0001c73c(DAT_003b7ebc);
        self->cheerWoman = self->sounds[cue];
    }
    if (IsDoubles())
        return;
    int gaspCues = IsDoubles() ? GASP_CUES_DOUBLES : GASP_CUES;
    if (Rand() % 2) {
        int number = Rand() % GASPS;
        int side = Rand() % SIDES;
        if (DAT_003eaaf6) {
            number = 0;
            side = 0;
        }
        int cue = gaspCues + number * 2 + side;
        FUN_0001c5f4(DAT_003b7ebc, DAT_0039112c, kind, number, side, CourtSuffix(self));
        FUN_001be964(self, cue, 0, 0, 0);
        FUN_0001c73c(DAT_003b7ebc);
        self->gasp = self->sounds[cue];
    } else {
        int number = Rand() % GASPS;
        int side = Rand() % SIDES;
        if (DAT_003eaaf6) {
            number = 0;
            side = 0;
        }
        int cue = gaspCues + number * 2 + side + WOMAN_GASP_OFFSET;
        FUN_0001c5f4(DAT_003b7ebc, DAT_00391158, kind, number, side, CourtSuffix(self));
        FUN_001be964(self, cue, 0, 0, 0);
        FUN_0001c73c(DAT_003b7ebc);
        self->gasp = self->sounds[cue];
    }
}

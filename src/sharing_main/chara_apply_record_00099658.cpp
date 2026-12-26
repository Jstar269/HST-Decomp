/* HSTMATCH module=hstp_trans_main.prx start=0x00099658 end=0x00099c98 symbol=FUN_00099658 lang=c++ data=0x0037a79c rodata=0x002d01e8 */
/* Reconstruction by an AI agent: port of chara_apply_record_00097520.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Dresses a player after a character record: copies the record, looks up the parameters of the character, loads the parts
   that changed (in the order of the part table), puts the pose back and asks for a new portrait. */
#include "hst/char_model.h"
#include "hst/char_param.h"
#include "hst/loader_obj.h"

#define PART_COUNT 6
#define PART_FACE 0
#define PART_BODY 2
#define PART_HEAD_ITEM 3
#define PART_FACE_ITEM 4
#define PART_RACKET 5
#define TRACK_COUNT 2

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(const Vec4 &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
} __attribute__((aligned(16)));

struct Mat4 {
    Vec4 r0, r1, r2, r3;
};

extern "C" void FUN_00097e3c(...);

struct RecordHead;
extern "C" RecordHead *FUN_00099c98(RecordHead *, const RecordHead *);

/* The first 0x9c bytes of a character record; their copy is a function of its own. */
struct RecordHead {
    short part[PART_COUNT]; /* 0x00 part numbers, negative for none */
    unsigned char bodyType; /* 0x0c */
    unsigned char variant;  /* 0x0d */
    char pad0e[0x9c - 0xe];
    RecordHead();
    RecordHead &operator=(const RecordHead &o) { FUN_00099c98(this, &o); return *this; }
    int Part(int i) const
    {
        if (!(0 <= i && i < PART_COUNT)) {
            FUN_00097e3c("assertion \"%s\" failed: file \"%s\", line %d\n", "0 <= part && part < PCP_PART_NUM", "pcdatabase.h", 83);
            for (;;) {}
        }
        return part[i];
    }
};

struct ColorQuad { float a, b, c, d; };

struct CharaRecord : RecordHead {
    unsigned char unk9c[2]; /* 0x9c */
    unsigned char unk9e;    /* 0x9e */
    unsigned char unk9f;    /* 0x9f */
    signed char unka0;      /* 0xa0 */
    ColorQuad unka4;        /* 0xa4 */
    float unkb4;            /* 0xb4 */
    int unkb8;              /* 0xb8 */
    short unkbc[6];         /* 0xbc */
    CharaRecord();
};

struct Track {
    int motion;             /* 0x00 */
    int unk4;
    unsigned char loop;     /* 0x08 */
    char pad9[0x10 - 9];
    float speed;            /* 0x10 */
    float time;             /* 0x14 */
    char pad18[0x34 - 0x18];
};

struct Body {
    char pad00[0xf0];
    Track track[TRACK_COUNT]; /* 0xf0 */
};

struct Model {
    virtual void s0();
    virtual void Update();
    char pad04[0x58 - 4];
    Body *body;             /* 0x58 */
    char pad5c[0x68 - 0x5c];
    int bodyType;           /* 0x68 */
    int Motion(int i) const { return body ? body->track[i].motion : -1; }
    unsigned char Loop(int i) const { return body ? body->track[i].loop : 0; }
    float Time(int i) const { return body ? body->track[i].time : 0.0f; }
    float Speed(int i) const { return body ? body->track[i].speed : 1.0f; }
};

struct RecordPlayer {
    char pad000[0x148];
    int slot;               /* 0x148 */
    char pad14c[4];
    int variant;            /* 0x150 */
    CharaRecord *record;    /* 0x154 */
    int group;              /* 0x158 0 or 1, after the face */
    int param;              /* 0x15c row in the parameter table */
    int aiParam;            /* 0x160 row in the computer player's table */
    char pad164[0x5bc - 0x164];
    Model *model;           /* 0x5bc */
    int unk5c0;
    int motionCount;        /* 0x5c4 */
    char pad5c8[0x784 - 0x5c8];
    unsigned char wantsPortrait; /* 0x784 */
};

struct SlotInfo {
    char pad00[0x6c];
    char name[0x120 - 0x6c]; /* 0x6c */
};

struct ParamGroup { CharParamTable table; char pad8[0x18 - 8]; };
struct AiParamGroup { char pad0[0x20]; };

struct Game {
    char pad00[0x9c];
    struct WheelState *wheel;   /* 0x9c */
};

struct EntryTable;

extern Game *DAT_003e19f0;
extern EntryTable *DAT_003e1e48;
extern const int DAT_002cfcc0[PART_COUNT];      /* order in which the parts are loaded */
extern const char *DAT_0037a784[PART_COUNT];    /* folder name of each part */
extern LoaderObj DAT_003b7ebc;
extern void (*DAT_003ba2f8)();
extern "C" bool DAT_003e1abc;
extern "C" bool DAT_003e19f8;
extern SlotInfo DAT_003eaaf0[];
extern ParamGroup *DAT_003ea848;
extern AiParamGroup *DAT_003f39dc;

extern "C" {
void FUN_0001c5f4(LoaderObj *, const char *, ...);
void FUN_0001c73c(LoaderObj *);
int FUN_000943b8(Model *, int, int, int, unsigned char);
int FUN_000944c0(Model *, int, int, int, unsigned char);
void FUN_000942c8(Model *, unsigned char);
void FUN_00094a98(Model *, int);
void FUN_00094ba4(Model *, int);
void FUN_00095080(Model *, int, unsigned char *, int);
void FUN_00095358(Model *, const Mat4 *);
void FUN_000956c4(Model *, float, int);
const Mat4 *FUN_0009573c(Model *);
void FUN_00098ee4();
void FUN_00099ed0(RecordPlayer *);
void FUN_0009ac50(RecordPlayer *);
void FUN_000b5760(RecordPlayer *, int, unsigned char, float, int, unsigned char, float, unsigned char, int, int, float);
ItemEntry *FUN_000dca74(EntryTable *, int, int);
void FUN_001220cc(struct WheelState *);
int FUN_001711f4(ParamGroup *, const char *);
int FUN_00245dd0(AiParamGroup *, const char *);
}

static inline bool UsesLowModels()
{
    return DAT_003e1abc || DAT_003e19f8;
}

extern "C" void FUN_00099658(RecordPlayer *self, const CharaRecord *record, int variant)
{
    FUN_001220cc(DAT_003e19f0->wheel);
    int variantChanged = self->variant != variant;
    *self->record = *record;
    self->variant = variant;
    self->group = FUN_000dca74(DAT_003e1e48, 0, self->record->part[PART_FACE])->ownFace != 0;
    const char *name = DAT_003eaaf0[self->slot].name;
    self->param = FUN_001711f4(&DAT_003ea848[self->group], name);
    self->aiParam = FUN_00245dd0(&DAT_003f39dc[self->group], name);

    int motion[TRACK_COUNT];
    unsigned char loop[TRACK_COUNT];
    float time[TRACK_COUNT];
    float speed[TRACK_COUNT];
    Mat4 place = *FUN_0009573c(self->model);
    for (int i = 0; i < TRACK_COUNT; i++) {
        motion[i] = self->model->Motion(i);
        loop[i] = self->model->Loop(i);
        time[i] = self->model->Time(i);
        speed[i] = self->model->Speed(i);
    }

    int kind = self->record->variant;
    unsigned char bodyMade = 0;
    unsigned char faceMade = 0;
    unsigned char racketMade = 0;
    unsigned char typeChanged = 0;
    for (unsigned i = 0; i < PART_COUNT; i++) {
        int part = DAT_002cfcc0[i];
        int id = self->record->Part(part);
        if (id >= 0) {
            if (part == PART_RACKET)
                id /= 10;
            unsigned char made = 0;
            if ((part == PART_HEAD_ITEM || part == PART_FACE_ITEM) && id == 0)
                FUN_00094a98(self->model, part);
            if (!FUN_000943b8(self->model, part, id, kind, UsesLowModels())) {
                FUN_0001c5f4(&DAT_003b7ebc, "game/400_pc/%s/%s%03d.xb", DAT_0037a784[i], DAT_0037a784[i], id);
                made = FUN_000944c0(self->model, part, id, kind, UsesLowModels());
                if (part == PART_BODY)
                    bodyMade = made;
                else if (part == PART_FACE)
                    faceMade = made;
                else if (part == PART_RACKET)
                    racketMade = made;
                FUN_0001c73c(&DAT_003b7ebc);
            }
            if (part == PART_FACE && (made || self->motionCount == 0)) {
                faceMade = true;
                FUN_00099ed0(self);
            }
        } else {
            FUN_00094a98(self->model, part);
        }
        if (part == PART_BODY) {
            int type = self->record->bodyType;
            if (type != self->model->bodyType) {
                typeChanged = true;
                FUN_0001c5f4(&DAT_003b7ebc, "game/400_pc/body_type/body_type_%03d.xb", type);
                FUN_00094ba4(self->model, type);
                FUN_0001c73c(&DAT_003b7ebc);
            }
        }
    }
    FUN_00095080(self->model, 1, self->record->unk9c, self->variant == 1);
    FUN_000942c8(self->model, self->record->unk9e);
    if (faceMade || bodyMade || racketMade || typeChanged || variantChanged)
        FUN_0009ac50(self);
    FUN_00095358(self->model, &place);
    for (int i = 0; i < TRACK_COUNT; i++)
        FUN_000956c4(self->model, i, speed[i]);
    FUN_000b5760(self, motion[0], loop[0], time[0], motion[1], loop[1], time[1], 0, 0, 0, 0.0f);
    self->model->Update();
    self->wantsPortrait = 1;
    DAT_003ba2f8 = FUN_00098ee4;
}

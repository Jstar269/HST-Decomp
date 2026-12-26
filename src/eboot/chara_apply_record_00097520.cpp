/* HSTMATCH module=EBOOT.BIN start=0x00097520 end=0x00097b2c symbol=FUN_00097520 lang=c++ data=0x002d43dc */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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

struct RecordHead;
extern "C" RecordHead *FUN_00097b2c(RecordHead *, const RecordHead *);

/* The first 0x9c bytes of a character record; their copy is a function of its own. */
struct RecordHead {
    short part[PART_COUNT]; /* 0x00 part numbers, negative for none */
    unsigned char bodyType; /* 0x0c */
    unsigned char variant;  /* 0x0d */
    char pad0e[0x9c - 0xe];
    RecordHead();
    RecordHead &operator=(const RecordHead &o) { FUN_00097b2c(this, &o); return *this; }
    int Part(int i) const { return part[i]; }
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

extern Game *DAT_003386b0;
extern EntryTable *DAT_00338b08;
extern const int DAT_002bfcd4[PART_COUNT];      /* order in which the parts are loaded */
extern const char *DAT_002d43c4[PART_COUNT];    /* folder name of each part */
extern LoaderObj DAT_0030ebf4;
extern void (*DAT_00310ff8)();
extern "C" bool DAT_0033877c;
extern "C" bool DAT_003386b8;
extern SlotInfo DAT_003417b8[];
extern ParamGroup *DAT_00341508;
extern AiParamGroup *DAT_0034a6ac;

extern "C" {
void FUN_0001ca58(LoaderObj *, const char *, ...);
void FUN_0001cb88(LoaderObj *);
int FUN_00092720(Model *, int, int, int, unsigned char);
int FUN_00092790(Model *, int, int, int, unsigned char);
void FUN_00092630(Model *, unsigned char);
void FUN_00092c38(Model *, int);
void FUN_00092d10(Model *, int);
void FUN_000931ec(Model *, int, unsigned char *, int);
void FUN_00093434(Model *, const Mat4 *);
void FUN_000937a0(Model *, float, int);
const Mat4 *FUN_00093818(Model *);
void FUN_00096dac();
void FUN_00097d64(RecordPlayer *);
void FUN_00098a0c(RecordPlayer *);
void FUN_000b270c(RecordPlayer *, int, unsigned char, float, int, unsigned char, float, unsigned char, int, int, float);
ItemEntry *FUN_000d8c24(EntryTable *, int, int);
void FUN_00117128(struct WheelState *);
int FUN_00165004(ParamGroup *, const char *);
int FUN_00235ca4(AiParamGroup *, const char *);
}

static inline bool UsesLowModels()
{
    return DAT_0033877c || DAT_003386b8;
}

extern "C" void FUN_00097520(RecordPlayer *self, const CharaRecord *record, int variant)
{
    FUN_00117128(DAT_003386b0->wheel);
    int variantChanged = self->variant != variant;
    *self->record = *record;
    self->variant = variant;
    self->group = FUN_000d8c24(DAT_00338b08, 0, self->record->part[PART_FACE])->ownFace != 0;
    const char *name = DAT_003417b8[self->slot].name;
    self->param = FUN_00165004(&DAT_00341508[self->group], name);
    self->aiParam = FUN_00235ca4(&DAT_0034a6ac[self->group], name);

    int motion[TRACK_COUNT];
    unsigned char loop[TRACK_COUNT];
    float time[TRACK_COUNT];
    float speed[TRACK_COUNT];
    Mat4 place = *FUN_00093818(self->model);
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
        int part = DAT_002bfcd4[i];
        int id = self->record->Part(part);
        if (id >= 0) {
            if (part == PART_RACKET)
                id /= 10;
            unsigned char made = 0;
            if ((part == PART_HEAD_ITEM || part == PART_FACE_ITEM) && id == 0)
                FUN_00092c38(self->model, part);
            if (!FUN_00092720(self->model, part, id, kind, UsesLowModels())) {
                FUN_0001ca58(&DAT_0030ebf4, "game/400_pc/%s/%s%03d.xb", DAT_002d43c4[i], DAT_002d43c4[i], id);
                made = FUN_00092790(self->model, part, id, kind, UsesLowModels());
                if (part == PART_BODY)
                    bodyMade = made;
                else if (part == PART_FACE)
                    faceMade = made;
                else if (part == PART_RACKET)
                    racketMade = made;
                FUN_0001cb88(&DAT_0030ebf4);
            }
            if (part == PART_FACE && (made || self->motionCount == 0)) {
                faceMade = true;
                FUN_00097d64(self);
            }
        } else {
            FUN_00092c38(self->model, part);
        }
        if (part == PART_BODY) {
            int type = self->record->bodyType;
            if (type != self->model->bodyType) {
                typeChanged = true;
                FUN_0001ca58(&DAT_0030ebf4, "game/400_pc/body_type/body_type_%03d.xb", type);
                FUN_00092d10(self->model, type);
                FUN_0001cb88(&DAT_0030ebf4);
            }
        }
    }
    FUN_000931ec(self->model, 1, self->record->unk9c, self->variant == 1);
    FUN_00092630(self->model, self->record->unk9e);
    if (faceMade || bodyMade || racketMade || typeChanged || variantChanged)
        FUN_00098a0c(self);
    FUN_00093434(self->model, &place);
    for (int i = 0; i < TRACK_COUNT; i++)
        FUN_000937a0(self->model, i, speed[i]);
    FUN_000b270c(self, motion[0], loop[0], time[0], motion[1], loop[1], time[1], 0, 0, 0, 0.0f);
    self->model->Update();
    self->wantsPortrait = 1;
    DAT_00310ff8 = FUN_00096dac;
}

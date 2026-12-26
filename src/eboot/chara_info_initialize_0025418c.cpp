/* HSTMATCH module=EBOOT.BIN start=0x0025418c end=0x00254378 symbol=FUN_0025418c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
enum { PLAYERS = 4, NAME = 17, NO_VALUE = 255 };

struct Character {
    virtual ~Character();
    char pad04[0xe0 - 4];
};

struct Camera {
    char pad000[0x200];
    float angle;              /* 0x200 */
    char pad204[0x20c - 0x204];
    int farPlane;             /* 0x20c */
    int nearPlane;            /* 0x210 */
    float slope;              /* 0x214 */
    char pad218[0x2c0 - 0x218];
};

struct ViewSetup {
    char pad00[0x80];
};

struct CharaInfo {
    int state;                          /* 0x000 */
    unsigned char joined[PLAYERS];      /* 0x004 */
    int ids[PLAYERS];                   /* 0x008 */
    char names[PLAYERS][NAME];          /* 0x018 */
    unsigned char ready[PLAYERS];       /* 0x05c */
    Camera *cameras[PLAYERS];           /* 0x060 */
    ViewSetup view;                     /* 0x070 */
    unsigned char loaded[PLAYERS];      /* 0x0f0 */
    int unkf4;                          /* 0x0f4 */
    int count;                          /* 0x0f8 */
    int unkfc[PLAYERS];
    int unk10c[PLAYERS];
    int unk11c[PLAYERS];
    int unk12c[PLAYERS];
    int unk13c[PLAYERS];
    int unk14c[PLAYERS];
    int unk15c[PLAYERS];
    int unk16c[PLAYERS];
    int unk17c[PLAYERS];
    int unk18c[PLAYERS];
    int parts[PLAYERS][4];              /* 0x19c */
    int unk1dc[PLAYERS];
};

extern "C" {
extern Character *DAT_0034b340[];
extern const char DAT_002fcf04[];   /* "Adhoc::CharaInfo::Initialize(): g_pPCObject[%d] created.\n" */
Character *FUN_00091830(void *);     /* constructor */
Camera *FUN_0005b670(void *);         /* constructor */
void FUN_00254378(const char *, ...);
float FUN_0000c000(float);
void FUN_0005bc58(Camera *);
void FUN_002530b8(ViewSetup *, Camera *);
void FUN_00254e18(CharaInfo *);
}

void *operator new(unsigned size);

static inline Character *NewCharacter()
{
    void *p = operator new(sizeof(Character));
    if (p)
        p = FUN_00091830(p);
    return (Character *)p;
}

static inline Camera *NewCamera()
{
    void *p = operator new(sizeof(Camera));
    if (p)
        p = FUN_0005b670(p);
    return (Camera *)p;
}

#define SAFE_DELETE(p) if (p) { delete (p); (p) = 0; }

/* Clears the players' records and makes a character and a camera for each of them. */
extern "C" void FUN_0025418c(CharaInfo *self, int count)
{
    for (int i = 0; i < PLAYERS; i++) {
        self->joined[i] = 0;
        self->ids[i] = 0;
        self->names[i][0] = 0;
        self->ready[i] = 0;
        self->cameras[i] = 0;
        self->loaded[i] = 0;
        self->unkfc[i] = 0;
        self->unk10c[i] = 0;
        self->unk11c[i] = 0;
        self->unk12c[i] = 0;
        self->unk13c[i] = 0;
        self->unk14c[i] = 0;
        self->unk15c[i] = 0;
        self->unk16c[i] = 0;
        self->unk17c[i] = 0;
        self->unk18c[i] = 0;
        self->parts[i][0] = NO_VALUE;
        self->parts[i][1] = NO_VALUE;
        self->parts[i][2] = NO_VALUE;
        self->parts[i][3] = NO_VALUE;
        self->unk1dc[i] = 0;
    }
    self->unkf4 = 0;
    self->state = 0;
    self->count = count;
    for (int i = 0; i < count; i++) {
        if (DAT_0034b340[i]) {
            SAFE_DELETE(DAT_0034b340[i]);
        }
        if (!DAT_0034b340[i]) {
            DAT_0034b340[i] = NewCharacter();
            FUN_00254378(DAT_002fcf04, i);
        }
        self->loaded[i] = 0;
        Camera *camera = NewCamera();
        self->cameras[i] = camera;
        camera->angle = 30.0f;
        camera->slope = FUN_0000c000(0.0087266462f * camera->angle);
        self->cameras[i]->nearPlane = 16;
        self->cameras[i]->farPlane = 0xfff0;
        FUN_0005bc58(self->cameras[i]);
        FUN_002530b8(&self->view, self->cameras[i]);
    }
    FUN_00254e18(self);
}

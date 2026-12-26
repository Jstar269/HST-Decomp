/* HSTMATCH module=hstp_trans_main.prx start=0x00264630 end=0x0026481c symbol=FUN_00264630 lang=c++ helpers=FUN_0026396c@0x0026396c-0x00263998 */
/* Clone of src/eboot/chara_info_initialize_0025418c.cpp: addresses substituted; exact match verified; names and types await human review. */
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
extern Character *DAT_003f468c[];
extern const char DAT_003a5aac[];   /* "Adhoc::CharaInfo::Initialize(): g_pPCObject[%d] created.\n" */
Character *FUN_000934c8(void *);     /* constructor */
Camera *FUN_0005c2f8(void *);         /* constructor */
static void FUN_0026396c(...) {}
float FUN_0000c018(float);
void FUN_0005c8e0(Camera *);
void FUN_0026340c(ViewSetup *, Camera *);
void FUN_002652c8(CharaInfo *);
}

void *operator new(unsigned size);

static inline Character *NewCharacter()
{
    void *p = operator new(sizeof(Character));
    if (p)
        p = FUN_000934c8(p);
    return (Character *)p;
}

static inline Camera *NewCamera()
{
    void *p = operator new(sizeof(Camera));
    if (p)
        p = FUN_0005c2f8(p);
    return (Camera *)p;
}

#define SAFE_DELETE(p) if (p) { delete (p); (p) = 0; }

/* Clears the players' records and makes a character and a camera for each of them. */
extern "C" void FUN_00264630(CharaInfo *self, int count)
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
        if (DAT_003f468c[i]) {
            SAFE_DELETE(DAT_003f468c[i]);
        }
        if (!DAT_003f468c[i]) {
            DAT_003f468c[i] = NewCharacter();
            FUN_0026396c(DAT_003a5aac, i);
        }
        self->loaded[i] = 0;
        Camera *camera = NewCamera();
        self->cameras[i] = camera;
        camera->angle = 30.0f;
        camera->slope = FUN_0000c018(0.0087266462f * camera->angle);
        self->cameras[i]->nearPlane = 16;
        self->cameras[i]->farPlane = 0xfff0;
        FUN_0005c8e0(self->cameras[i]);
        FUN_0026340c(&self->view, self->cameras[i]);
    }
    FUN_002652c8(self);
}

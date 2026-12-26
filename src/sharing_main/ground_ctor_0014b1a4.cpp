/* HSTMATCH module=hstp_trans_main.prx start=0x0014b1a4 end=0x0014bd64 symbol=FUN_0014b1a4 lang=c++ */
/* Reconstruction by an AI agent: port of ground_ctor_0013fb58.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Constructor of the ground of a court: empties all lists, creates the sky object and sets the matrices of the parts
   to the unit matrix. */
#define ConstructArray FUN_000007f4
#define ListInit FUN_0014be28
#define ListDestroy FUN_0013d980
#define NightListInit FUN_0014be14
#define NightListDestroy FUN_0014bdbc
#define CollisionInit FUN_00049194
#define SkyInit FUN_0005f898
#define GROUND DAT_003e95f0
#define GROUND_VTABLE DAT_003b1510
#define UNIT_MATRIX DAT_002cc260

enum { LAYER_COUNT = 6, PART_COUNT = 16, SKY_SIZE = 224 };

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    Vec4 row0, row1, row2, row3;
};

struct List {
    void *data;
    unsigned size;
    unsigned capacity;

    void Init()
    {
        data = 0;
        size = 0;
        capacity = 0;
    }
};

struct Sky;

struct Ground {
    const void *vtable;     /* 0x000 */
    Sky *sky;               /* 0x004 */
    int unk008;
    void *light;            /* 0x00c */
    List models;            /* 0x010 */
    List netModels;         /* 0x01c */
    List objects;           /* 0x028 */
    List shadows;           /* 0x034 */
    List layers[LAYER_COUNT]; /* 0x040 */
    List layers2[LAYER_COUNT]; /* 0x088 */
    List nightLayers[LAYER_COUNT]; /* 0x0d0 */
    List props;             /* 0x118 */
    List walkers;           /* 0x124 */
    List walkerShadows;     /* 0x130 */
    List areas;             /* 0x13c */
    List birds;             /* 0x148 */
    List markers;           /* 0x154 */
    char collision[0x390 - 0x160]; /* 0x160 */
    Matrix parts[PART_COUNT]; /* 0x390 */
    bool partMoved[PART_COUNT]; /* 0x790 */
    bool unk7a0;            /* 0x7a0 */
    List seats;             /* 0x7a4 */
    List unk7b0;            /* 0x7b0 */
    List groups;            /* 0x7bc */
    char pad7c8[0x8c8 - 0x7c8];
    List places;            /* 0x8c8 */
    List names;             /* 0x8d4 */
    List unk8e0;            /* 0x8e0 */
    char pad8ec[0x9ec - 0x8ec];
    List unk9ec;            /* 0x9ec */
    char pad9f8[0xaf8 - 0x9f8];
    List unkaf8;            /* 0xaf8 */
    char padb04[0xc04 - 0xb04];
    List unkc04;            /* 0xc04 */
    char padc10[0xd10 - 0xc10];
    List unkd10;            /* 0xd10 */
    bool unkd1c, unkd1d;    /* 0xd1c */
    int unkd20;             /* 0xd20 */
    int unkd24;             /* 0xd24 */
};

void *operator new(unsigned size);

extern "C" {
void ConstructArray(void *, void (*init)(), void (*destroy)(), unsigned size, unsigned count);
void ListInit();
void ListDestroy();
void NightListInit();
void NightListDestroy();
void CollisionInit(void *, int);
void *SkyInit(void *);
extern Ground *GROUND;
extern char GROUND_VTABLE[];
}
extern Matrix UNIT_MATRIX;

extern "C" Ground *FUN_0014b1a4(Ground *self)
{
    self->vtable = GROUND_VTABLE;
    self->sky = 0;
    self->light = 0;
    self->models.Init();
    self->netModels.Init();
    self->objects.Init();
    self->shadows.Init();
    ConstructArray(self->layers, ListInit, ListDestroy, sizeof(List), LAYER_COUNT);
    ConstructArray(self->layers2, NightListInit, NightListDestroy, sizeof(List), LAYER_COUNT);
    ConstructArray(self->nightLayers, ListInit, ListDestroy, sizeof(List), LAYER_COUNT);
    self->props.Init();
    self->walkers.Init();
    self->walkerShadows.Init();
    self->areas.Init();
    self->birds.Init();
    self->markers.Init();
    CollisionInit(self->collision, 1);
    self->seats.Init();
    self->unk7b0.Init();
    self->groups.Init();
    self->places.Init();
    self->names.Init();
    self->unk8e0.Init();
    self->unk9ec.Init();
    self->unkaf8.Init();
    self->unkc04.Init();
    self->unkd10.Init();
    self->unkd1c = false;
    void *mem = operator new(SKY_SIZE);
    if (mem != 0)
        mem = SkyInit(mem);
    self->sky = (Sky *)mem;
    GROUND = self;
    self->unkd1d = false;
    self->unk7a0 = false;
    self->unkd24 = 0;
    self->unkd20 = -1;
    for (int i = 0; i < PART_COUNT; i++)
        self->partMoved[i] = false;
    for (int i = 0; i < PART_COUNT; i++)
        self->parts[i] = UNIT_MATRIX;
    return self;
}

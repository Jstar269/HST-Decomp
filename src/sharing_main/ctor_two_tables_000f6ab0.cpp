/* HSTMATCH module=hstp_trans_main.prx start=0x000f6ab0 end=0x000f6c28 symbol=FUN_000f6ab0 lang=c++ */
/* Clone of src/eboot/ctor_two_tables_000f13e8.cpp (hstclone.py tag ds1011s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): typed parts, models and digit settings, indexed in plain loops; the layer of a row is read into a local, the fixed parts are read from the item array of the list; exact match verified; names and types await human review. */
#include "hst/inp_panes.h"

class Base2;
struct Entry;
typedef struct DigitSettings {
    char pad00[0xb8];
    int unkb8;
    int unkbc;
} DigitSettings;

extern int DAT_003b0b40;
extern int DAT_0037e544;
extern float DAT_0037da74;
extern int DAT_0037e3b0[];
extern Entry DAT_0037e484[];
extern DigitSettings *DAT_003e1e84;
extern "C" void FUN_0010873c(void *);
extern "C" void FUN_00109a44(void *, void *, int);
extern "C" void FUN_00108e6c(void *, float);
extern "C" void FUN_001090f4(void *, int);
extern "C" Base2 *FUN_00109304(void *, int, int);
extern "C" PaneItem *FUN_00108124(Base2 *, int);
extern "C" void FUN_00108dac(void *);
extern "C" void FUN_000f6c30(void *);

class Base2 {
public:
    virtual void m0();
    virtual void m1(int v);
    char pad04[0x5c];
    float unk60;
};

#define PART_COUNT 4      /* layout parts loaded from the first table */
#define MODEL_COUNT 16    /* named models looked up through the second table */
#define DIGIT_BASE 10
#define INIT_ID (-251)
#define PART2_VALUE 385.0f

/* Second-table row: which part to search, the model name, and where the looked-up value is written back. */
struct Entry {
    int idx;
    int id;
    int out;
};

struct Self {
    void *vt;
    char pad[0x50];
    PANE_LIST(Base2 *, part, PART_COUNT); /* 0x54 */
    PANE_LIST(PaneItem *, model, MODEL_COUNT);   /* 0x64 */
    int digitA;               /* 0xa4 first config value modulo 10 */
    int digitB;               /* 0xa8 second config value modulo 10 */
    int unkac;                /* 0xac */
    int unkb0;                /* 0xb0 */
    int unkb4;                /* 0xb4 */
};

/* Constructor: loads the layout, resolves the four parts and sixteen named models through the two tables,
   then reads two digit values from the global config block and resets the state. */
extern "C" Self *FUN_000f6ab0(Self *self) {
    FUN_0010873c(self);
    self->vt = &DAT_003b0b40;
    FUN_00109a44(self, &DAT_0037e544, 0);
    FUN_00108e6c(self, DAT_0037da74);
    FUN_001090f4(self, INIT_ID);
    for (int i = 0; i < PART_COUNT; i++) {
        self->part[i] = FUN_00109304(self, DAT_0037e3b0[i], 0);
    }
    for (int k = 0; k < MODEL_COUNT; k++) {
        int layer = DAT_0037e484[k].idx;
        PaneItem *item = FUN_00108124(self->part[layer], DAT_0037e484[k].id);
        self->model[k] = item;
        DAT_0037e484[k].out = item->unk24;
    }
    int a = DAT_003e1e84->unkb8;
    self->digitA = a % DIGIT_BASE;
    int b = DAT_003e1e84->unkbc;
    self->digitB = b % DIGIT_BASE;
    self->part.item[2]->m1(1);
    self->unkac = 0;
    self->unkb0 = 0;
    self->unkb4 = 0;
    self->part.item[2]->unk60 = PART2_VALUE;
    FUN_00108dac(self);
    FUN_000f6c30(self);
    return self;
}

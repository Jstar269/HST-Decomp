/* HSTMATCH module=EBOOT.BIN start=0x000f2024 end=0x000f21a4 symbol=FUN_000f2024 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane p1, Claude Sonnet 5.6); exact match verified; names and types await human review. */

#include "hst/screen_part.h"

/* The screen object built here. */
struct PartsScreen {
    void *vtable;            /* 0x00 */
    char pad04[0x50];
    int layer[1];            /* 0x54 layers loaded from the layout */
    PartList<4> part;        /* 0x58 */
    Sprite *unk68;           /* 0x68 */
    unsigned char unk6c;     /* 0x6c */
    char pad6d[0x84 - 0x6d];
    unsigned char enabled;   /* 0x84 */
};

/* The screen's virtual interface; slot 1 is called once it is set up. */
struct ScreenVirtual {
    virtual void v0();
    virtual void Refresh();
};

/* The object at DAT_00338ac4 that says which record is current. */
struct Selection {
    char pad00[0x198];
    int index;               /* 0x198 */
};

/* One 0x120-byte record of the table at DAT_003418bc. */
struct Record {
    unsigned char flag;      /* 0x00 */
    char pad01[0x11f];
};

extern "C" {
extern char DAT_00307834[];
extern char DAT_002d78a8[];
extern float DAT_002d6c9c;
extern const char *DAT_002d7848[1];
extern PartDesc DAT_002d7870[4];
extern unsigned char DAT_003386b8;
extern Selection *DAT_00338ac4;
extern int DAT_0034a678;
extern Record DAT_003418bc[];
void FUN_00102e38(PartsScreen *);
void FUN_00104118(PartsScreen *, const char *, int);
void FUN_00103540(PartsScreen *, float);
void FUN_001037c8(PartsScreen *, int);
int FUN_001039d8(PartsScreen *, const char *, int);
LayoutPart *FUN_001026b8(int, int);
}

static inline int CurrentRecord()
{
    int index = 0;

    if (DAT_003386b8 != 0) {
        Selection *selection = DAT_00338ac4;
        if (selection != 0) {
            index = selection->index;
        }
    }
    return index;
}

extern "C" PartsScreen *FUN_000f2024(PartsScreen *self)
{
    int i;

    FUN_00102e38(self);
    self->vtable = DAT_00307834;
    FUN_00104118(self, DAT_002d78a8, 0);
    FUN_00103540(self, DAT_002d6c9c);
    FUN_001037c8(self, -251);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_001039d8(self, DAT_002d7848[i], 0);
    }
    for (i = 0; i < 4; i++) {
        PartDesc *desc = &DAT_002d7870[i];
        LayoutPart *part = FUN_001026b8(self->layer[desc->layer], desc->id);

        self->part[i] = part;
        desc->handle = part->handle;
    }
    self->unk68 = self->part[2]->sprite;
    self->unk6c = 0;
    int record = CurrentRecord();
    self->enabled = 1;
    if (DAT_0034a678 == 68) {
        self->enabled = 0;
    } else if (DAT_0034a678 == 49) {
        self->enabled = 0;
    } else if (DAT_003418bc[record].flag != 0) {
        self->enabled = 0;
    }
    ((ScreenVirtual *)self)->Refresh();
    return self;
}

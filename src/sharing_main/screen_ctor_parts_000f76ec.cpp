/* HSTMATCH module=hstp_trans_main.prx start=0x000f76ec end=0x000f786c symbol=FUN_000f76ec lang=c++ */
/* Clone of src/eboot/screen_ctor_parts_000f2024.cpp: addresses substituted; exact match verified; names and types await human review. */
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
extern char DAT_003b0b00[];
extern char DAT_0037e680[];
extern float DAT_0037da74;
extern const char *DAT_0037e620[1];
extern PartDesc DAT_0037e648[4];
extern unsigned char DAT_003e19f8;
extern Selection *DAT_003e1e04;
extern int DAT_003f39a8;
extern Record DAT_003eabf4[];
void FUN_0010873c(PartsScreen *);
void FUN_00109a44(PartsScreen *, const char *, int);
void FUN_00108e6c(PartsScreen *, float);
void FUN_001090f4(PartsScreen *, int);
int FUN_00109304(PartsScreen *, const char *, int);
LayoutPart *FUN_00108124(int, int);
}

static inline int CurrentRecord()
{
    int index = 0;

    if (DAT_003e19f8 != 0) {
        Selection *selection = DAT_003e1e04;
        if (selection != 0) {
            index = selection->index;
        }
    }
    return index;
}

extern "C" PartsScreen *FUN_000f76ec(PartsScreen *self)
{
    int i;

    FUN_0010873c(self);
    self->vtable = DAT_003b0b00;
    FUN_00109a44(self, DAT_0037e680, 0);
    FUN_00108e6c(self, DAT_0037da74);
    FUN_001090f4(self, -251);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_00109304(self, DAT_0037e620[i], 0);
    }
    for (i = 0; i < 4; i++) {
        PartDesc *desc = &DAT_0037e648[i];
        LayoutPart *part = FUN_00108124(self->layer[desc->layer], desc->id);

        self->part[i] = part;
        desc->handle = part->handle;
    }
    self->unk68 = self->part[2]->sprite;
    self->unk6c = 0;
    int record = CurrentRecord();
    self->enabled = 1;
    if (DAT_003f39a8 == 68) {
        self->enabled = 0;
    } else if (DAT_003f39a8 == 49) {
        self->enabled = 0;
    } else if (DAT_003eabf4[record].flag != 0) {
        self->enabled = 0;
    }
    ((ScreenVirtual *)self)->Refresh();
    return self;
}

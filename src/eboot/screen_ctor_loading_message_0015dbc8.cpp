/* HSTMATCH module=EBOOT.BIN start=0x0015dbc8 end=0x0015dd9c symbol=FUN_0015dbc8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane p1, Claude Sonnet 5.6); exact match verified; names and types await human review. */

#include "hst/screen_part.h"

/* A layer of the layout; slot 5 of its virtual interface takes a state. */
struct Layer {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void SetState(int state);
};

struct Font;
struct Layout;

/* What the font returns for one of its 256 characters. */
struct Glyph {
    char pad00[0x20];
    int offset;              /* 0x20 added to the character code to index the width table */
};

/* Byte table of character widths. */
struct WidthTable {
    char pad00[0x10];
    unsigned char width[1];  /* 0x10 */
};

/* The loading message display built here. */
struct LoadingMessageScreen {
    int unk00;               /* 0x00 */
    unsigned char unk04;     /* 0x04 */
    unsigned char unk05;     /* 0x05 */
    int unk08;               /* 0x08 */
    int unk0c;               /* 0x0c */
    int unk10;               /* 0x10 */
    int unk14;               /* 0x14 */
    int unk18;               /* 0x18 */
    int unk1c;               /* 0x1c */
    Font *font;              /* 0x20 */
    Layer *layer[1];         /* 0x24 layers loaded from the layout */
    LayoutPart *part[6];     /* 0x28 */
    Layout *layout;          /* 0x40 */
};

extern "C" {
extern Font *DAT_003403f8;                /* font shared with other screens, if one exists */
extern WidthTable *DAT_00340400;
extern unsigned char DAT_0034100c[256];   /* width of each character */
extern char DAT_002de71c[];               /* layout file "data/menu/loadmes/numlayout.lay" */
extern const char *DAT_002de6a4[1];       /* layer names */
extern PartDesc DAT_002de6d4[6];
void *FUN_00000bcc(unsigned int);         /* operator new */
Font *FUN_00159f08(void *, int);
Glyph *FUN_0015cce8(Font *, int);
Layout *FUN_00102e38(void *);
void FUN_00104118(Layout *, const char *, int);
Layer *FUN_001039d8(Layout *, const char *, int);
LayoutPart *FUN_001026b8(Layer *, int);
void FUN_000ffc3c(LayoutPart *, int);
}

/* Allocates and constructs a layout. */
static inline Layout *NewLayout()
{
    void *memory = FUN_00000bcc(0x54);

    if (memory != 0) {
        return FUN_00102e38(memory);
    }
    return (Layout *)memory;
}

/* Constructor: takes the shared font or makes one, records the width of each character, then loads the number
   layout with its layer and six parts. */
extern "C" LoadingMessageScreen *FUN_0015dbc8(LoadingMessageScreen *self)
{
    int i;

    self->font = 0;
    self->layout = 0;
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk05 = 1;
    if (DAT_003403f8 != 0) {
        self->font = DAT_003403f8;
    } else {
        Font *created = (Font *)FUN_00000bcc(0x470);
        if (created != 0) {
            created = FUN_00159f08(created, 0);
        }
        self->font = created;
    }
    Font *font = DAT_003403f8;
    int code;
    for (code = 0; code < 256; code++) {
        Glyph *glyph = FUN_0015cce8(font, code);

        if (glyph != 0) {
            DAT_0034100c[code] = DAT_00340400->width[code + glyph->offset];
        } else {
            DAT_0034100c[code] = 0;
        }
    }
    self->layout = NewLayout();
    FUN_00104118(self->layout, DAT_002de71c, 0);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_001039d8(self->layout, DAT_002de6a4[i], 0);
        self->layer[i]->SetState(-1);
    }
    for (i = 0; i < 6; i++) {
        PartDesc *desc = &DAT_002de6d4[i];

        self->part[i] = FUN_001026b8(self->layer[desc->layer], desc->id);
        FUN_000ffc3c(self->part[i], -1);
        desc->handle = self->part[i]->handle;
    }
    self->unk08 = self->part[0]->unk04;
    self->unk0c = self->part[1]->unk04;
    self->unk10 = self->part[2]->unk04;
    self->unk14 = 0;
    self->unk18 = self->part[4]->unk04;
    self->unk1c = self->part[3]->unk04;
    return self;
}

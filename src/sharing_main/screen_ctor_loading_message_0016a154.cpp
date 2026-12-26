/* HSTMATCH module=hstp_trans_main.prx start=0x0016a154 end=0x0016a328 symbol=FUN_0016a154 lang=c++ */
/* Twin of src/eboot/screen_ctor_loading_message_0015dbc8.cpp with the Sharing module's addresses (lane p1, Claude Sonnet 5.6); exact match verified; names and types await human review. */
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
extern Font *DAT_003e9738;                /* font shared with other screens, if one exists */
extern WidthTable *DAT_003e9740;
extern unsigned char DAT_003ea34c[256];   /* width of each character */
extern char DAT_00385cd8[];               /* layout file "data/menu/loadmes/numlayout.lay" */
extern const char *DAT_00385c60[1];       /* layer names */
extern PartDesc DAT_00385c90[6];
void *FUN_00000bcc(unsigned int);         /* operator new */
Font *FUN_00166480(void *, int);
Glyph *FUN_00169290(Font *, int);
Layout *FUN_0010873c(void *);
void FUN_00109a44(Layout *, const char *, int);
Layer *FUN_00109304(Layout *, const char *, int);
LayoutPart *FUN_00108124(Layer *, int);
void FUN_00105570(LayoutPart *, int);
}

/* Allocates and constructs a layout. */
static inline Layout *NewLayout()
{
    void *memory = FUN_00000bcc(0x54);

    if (memory != 0) {
        return FUN_0010873c(memory);
    }
    return (Layout *)memory;
}

/* Constructor: takes the shared font or makes one, records the width of each character, then loads the number
   layout with its layer and six parts. */
extern "C" LoadingMessageScreen *FUN_0016a154(LoadingMessageScreen *self)
{
    int i;

    self->font = 0;
    self->layout = 0;
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk05 = 1;
    if (DAT_003e9738 != 0) {
        self->font = DAT_003e9738;
    } else {
        Font *created = (Font *)FUN_00000bcc(0x470);
        if (created != 0) {
            created = FUN_00166480(created, 0);
        }
        self->font = created;
    }
    Font *font = DAT_003e9738;
    int code;
    for (code = 0; code < 256; code++) {
        Glyph *glyph = FUN_00169290(font, code);

        if (glyph != 0) {
            DAT_003ea34c[code] = DAT_003e9740->width[code + glyph->offset];
        } else {
            DAT_003ea34c[code] = 0;
        }
    }
    self->layout = NewLayout();
    FUN_00109a44(self->layout, DAT_00385cd8, 0);
    for (i = 0; i < 1; i++) {
        self->layer[i] = FUN_00109304(self->layout, DAT_00385c60[i], 0);
        self->layer[i]->SetState(-1);
    }
    for (i = 0; i < 6; i++) {
        PartDesc *desc = &DAT_00385c90[i];

        self->part[i] = FUN_00108124(self->layer[desc->layer], desc->id);
        FUN_00105570(self->part[i], -1);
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

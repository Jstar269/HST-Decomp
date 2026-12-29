/* HSTMATCH module=EBOOT.BIN start=0x001eab84 end=0x001eadb0 symbol=__ct__13ParameterPaneFv lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor with plain arrays; exact match verified; names and types await human review. */
#include "hst/layout_pane.h"

enum {
    LAYER_COUNT = 7,
    ITEM_COUNT = 133,
    PICTURE_COUNT = 30,
    GROUP_COUNT = 6,        /* groups of items that look alike */
    GROUP_ITEMS = 22,       /* items in a group */
    GROUP_MARK = 4          /* the item of a group whose frame shows whether the group is odd */
};

/* An item whose frame is counted from a start value. */
struct FrameElement : Element {
    int firstFrame;         /* 0x28 */
};

/* The parameter pane of a match (layout inp_parameter.lay). */
struct ParameterPane : B_00102e38 {
    ParameterPane();
    virtual ~ParameterPane();

    Pane *layer[LAYER_COUNT];           /* 0x054 */
    FrameElement *item[ITEM_COUNT];     /* 0x070 */
    Pane *picture[PICTURE_COUNT];       /* 0x284 */
    int unk2fc[GROUP_COUNT];            /* 0x2fc */
    int groupItem[GROUP_COUNT];         /* 0x314 index of an item of each group */
};

extern "C" {
extern char DAT_002ee0c4[];         /* "data/menu/inpane/inp_parameter/inp_parameter.lay" */
extern float DAT_002ec1c4;
extern const char *DAT_002ed32c[LAYER_COUNT];
extern ElementDef DAT_002eda10[ITEM_COUNT];
extern int DAT_002ee04c[PICTURE_COUNT];
void FUN_00104118(ParameterPane *, const char *, int);
void FUN_00103540(float, ParameterPane *);
Pane *FUN_001039d8(ParameterPane *, const char *, int);
FrameElement *FUN_001026b8(Pane *, const char *);
void FUN_000ffc3c(FrameElement *, int);
}

/* Loads the layout, finds its layers, items and pictures, and gives the odd groups another frame of their mark. */
ParameterPane::ParameterPane()
{
    FUN_00104118(this, DAT_002ee0c4, 0);
    FUN_00103540(DAT_002ec1c4, this);
    for (int i = 0; i < LAYER_COUNT; i++) {
        (layer[i] = FUN_001039d8(this, DAT_002ed32c[i], 0))->SetPriority(-2);
    }
    for (int i = 0; i < ITEM_COUNT; i++) {
        ElementDef *def = &DAT_002eda10[i];
        FrameElement *found = FUN_001026b8(layer[def->layer], def->name);
        item[i] = found;
        if (found != 0) {
            FUN_000ffc3c(found, -256);
            def->frame = item[i]->frame;
        }
    }
    for (int i = 0; i < PICTURE_COUNT; i++) {
        picture[i] = item[DAT_002ee04c[i]]->pane;
        picture[i]->SetPriority(-16);
    }
    for (int i = 0; i < GROUP_COUNT; i++) {
        int frame = (i % 2 != 0 ? 2 : 0) + DAT_002eda10[GROUP_ITEMS * i + GROUP_MARK].frame;
        FrameElement *mark = item[GROUP_ITEMS * i + GROUP_MARK];
        mark->frame = frame;
        mark->firstFrame = frame;
    }
    unk2fc[0] = 1;
    unk2fc[1] = 2;
    unk2fc[2] = 3;
    unk2fc[3] = 4;
    unk2fc[4] = 5;
    unk2fc[5] = 6;
    groupItem[0] = 2;
    groupItem[1] = 24;
    groupItem[2] = 46;
    groupItem[3] = 68;
    groupItem[4] = 90;
    groupItem[5] = 112;
}

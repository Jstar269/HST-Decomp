/* HSTMATCH module=hstp_trans_main.prx start=0x001f8e28 end=0x001f9054 symbol=__ct__13ParameterPaneFv lang=c++ */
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
extern char DAT_00395ff0[];         /* "data/menu/inpane/inp_parameter/inp_parameter.lay" */
extern float DAT_003940f0;
extern const char *DAT_00395258[LAYER_COUNT];
extern ElementDef DAT_0039593c[ITEM_COUNT];
extern int DAT_00395f78[PICTURE_COUNT];
void FUN_00109a44(ParameterPane *, const char *, int);
void FUN_00108e6c(float, ParameterPane *);
Pane *FUN_00109304(ParameterPane *, const char *, int);
FrameElement *FUN_00108124(Pane *, const char *);
void FUN_00105570(FrameElement *, int);
}

/* Loads the layout, finds its layers, items and pictures, and gives the odd groups another frame of their mark. */
ParameterPane::ParameterPane()
{
    FUN_00109a44(this, DAT_00395ff0, 0);
    FUN_00108e6c(DAT_003940f0, this);
    for (int i = 0; i < LAYER_COUNT; i++) {
        (layer[i] = FUN_00109304(this, DAT_00395258[i], 0))->SetPriority(-2);
    }
    for (int i = 0; i < ITEM_COUNT; i++) {
        ElementDef *def = &DAT_0039593c[i];
        FrameElement *found = FUN_00108124(layer[def->layer], def->name);
        item[i] = found;
        if (found != 0) {
            FUN_00105570(found, -256);
            def->frame = item[i]->frame;
        }
    }
    for (int i = 0; i < PICTURE_COUNT; i++) {
        picture[i] = item[DAT_00395f78[i]]->pane;
        picture[i]->SetPriority(-16);
    }
    for (int i = 0; i < GROUP_COUNT; i++) {
        int frame = (i % 2 != 0 ? 2 : 0) + DAT_0039593c[GROUP_ITEMS * i + GROUP_MARK].frame;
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

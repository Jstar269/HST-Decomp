/* HSTMATCH module=hstp_trans_main.prx start=0x001898ec end=0x00189b64 symbol=FUN_001898ec lang=c++ */
/* Reconstruction by an AI agent (lane p5, Claude Sonnet 5.6) from the disassembly, starting from earlier drafts (lane p3); corrected by an AI agent (Claude Code, claude-opus-5-6): the first and the last part are told by plain tests, and the colours are read first and passed in their order; exact match verified; names and types await human review. */

/* Sets up the preview of an item: its four parts are drawn with the item's colours, then the preview mode is
   entered. With `fast` set the preview starts in its final step, otherwise it is stepped four times at once. */

/* What a preview part is drawn with. */
struct PartSpec {
    int id;
    unsigned int color[4];
    int handle;

    void Set(int item, int itemHandle, int color0, int color1, int color2, int color3)
    {
        id = item;
        handle = itemHandle;
        color[0] = color0;
        color[1] = color1;
        color[2] = color2;
        color[3] = color3;
    }
};

struct ItemApi {
    char pad000[0x3ec];
    unsigned short *(*colors_of)(int item, int part);      /* 0x3ec */
    char pad3f0[0x548 - 0x3f0];
    int (*handle_of)(int item);                             /* 0x548 */
};

struct PreviewSlot {
    int unk00;
    int frame;
};

struct PreviewList {
    char pad[0x140];
};

struct PreviewSprites {
    char pad[0x140];
};

struct Stage {
    int unk00;
    int choice;                  /* 0x04 */
    PreviewSlot **slot;          /* 0x08 */
    char pad0c[0x50 - 0x0c];
    int mode;                    /* 0x50 */
    int pending;                 /* 0x54 */
    char pad58;
    unsigned char ready;         /* 0x59 */
    char pad5a[2];
    PreviewList list;            /* 0x5c */
    int listStep;                /* 0x19c */
    PreviewSprites sprites;      /* 0x1a0 */
    int spriteStep;              /* 0x2e0 */
};

extern "C" {
extern int DAT_002d250c[][4];
void FUN_0020c8c4(int fast);
void FUN_0020c9c4(PreviewList *list);
ItemApi *FUN_00177e98(void);
void FUN_0020cd54(PreviewSprites *sprites, int part, bool last, PartSpec *spec, int fast);
void FUN_0020ca14(PreviewList *list, int index, int part, bool first, PartSpec *spec, int shown, int flags);
void FUN_0020cf88(PreviewSprites *sprites);
void FUN_00188dc8(Stage *stage, int step);
void FUN_00188a90(Stage *stage, int step);
}

/* 0x7fff and 0x7ffe are not items: they have no handle. */
static inline int HandleOf(const ItemApi *api, int item)
{
    if (item != 0x7fff && item != 0x7ffe) {
        return api->handle_of(item);
    }
    return 0;
}

static inline const unsigned short *ColorsOf(int item, int part) { return FUN_00177e98()->colors_of(item, part); }

static inline void SetMode(Stage *stage, int next)
{
    if (stage->mode != next) {
        if ((stage->pending = next) != 0) {
            stage->mode = next;
            stage->pending = 0;
        }
    } else if (stage->pending != 0) {
        stage->pending = 0;
    }
}

extern "C" void FUN_001898ec(Stage *self, int choice, int item, int fast)
{
    FUN_0020c8c4(fast);
    self->choice = choice;
    FUN_0020c9c4(&self->list);
    PartSpec spec = { 0 };
    int handle = HandleOf(FUN_00177e98(), item);
    for (int i = 0; i < 4; i++) {
        bool first;
        if (i == 0)
            first = true;
        else
            first = false;
        bool last;
        if (i == 3)
            last = true;
        else
            last = false;
        int id = DAT_002d250c[choice][i];
        const unsigned short *color = ColorsOf(item, id);

        int color0 = color[0];
        int color1 = color[1];
        int color2 = color[2];
        int color3 = color[3];
        spec.Set(item, handle, color0, color1, color2, color3);
        FUN_0020cd54(&self->sprites, id, last, &spec, fast);
        FUN_0020ca14(&self->list, 0, id, first, &spec, 1, 0);
    }
    FUN_0020cf88(&self->sprites);
    if (fast != 0) {
        self->listStep = 3;
    } else {
        self->listStep = 0;
    }
    for (int i = 0; i < 4; i++) {
        self->slot[i]->frame = 0;
    }
    SetMode(self, 1);
    if (fast != 0) {
        self->spriteStep = 3;
    } else {
        self->spriteStep = 0;
    }
    if (fast == 0) {
        FUN_00188dc8(self, 1);
        FUN_00188a90(self, 1);
        FUN_00188dc8(self, 1);
        FUN_00188a90(self, 1);
        FUN_00188dc8(self, 1);
        FUN_00188a90(self, 1);
        FUN_00188dc8(self, 1);
        FUN_00188a90(self, 1);
    }
    self->ready = 1;
}

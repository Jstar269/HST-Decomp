/* HSTMATCH module=hstp_trans_main.prx start=0x0018cfb8 end=0x0018d5d0 symbol=FUN_0018cfb8 lang=c++ */
/* Reconstruction by an AI agent: port of dressup_update_001808c4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Per-frame update of the dress-up screen: steps the animations of the layout, keeps the character picture inside the
   screen, moves the five ability gauges towards their values, and updates the item lists and the blinking cursors. */
enum {
    ABILITY_COUNT = 5, ANIMATION_COUNT = 9, LIST_COUNT = 6, CURSOR_COUNT = 4, BLINK_FRAMES = 30,
    FRAME_COUNT_LIMIT = 0x60000000, ITEM_PICTURE = 143, ITEM_GAIN = 185, ITEM_FULL = 190, ITEM_PLAIN = 195,
    ITEM_CURRENT = 200
};

struct Quad {
    unsigned color;         /* 0x00 */
    short left, top, right, bottom; /* 0x04 */
    char pad0c[2];
    unsigned short type;    /* 0x0e */
};

struct Item {
    Quad *quad;             /* 0x00 */
    char pad04[0x14 - 4];
};

/* A shown value and the value it moves to. */
struct Gauge {
    float value;
    float target;
    void Step(float step)
    {
        if (value != target) {
            if (value > target) {
                value -= step;
                if (value <= target)
                    value = target;
            } else {
                value += step;
                if (value >= target)
                    value = target;
            }
        }
    }
};

struct Animation {
    char pad00[0x24];
    unsigned char active;   /* 0x24 */
    char pad25[0x8c - 0x25];
};

struct Widget {
    virtual void v0();
    virtual void v1();
    virtual void Update();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void SetClip(int on, short left, short top, short right, short bottom);
};

struct Layout {
    char pad00[0x60];
    float x;                /* 0x60 */
};

struct LayoutGroup {
    Widget *widget;         /* 0x00 */
    Layout *layout;         /* 0x04 */
};

struct ListView;
struct Model;

struct ListSlot {
    ListView *list;
    Item *items;
};

struct ListSlotNamed {
    ListView *list;
    int unk04;
    Item *items;
};

struct DressUp {
    char pad0000[4];
    Widget *background;     /* 0x0004 */
    Model *model;           /* 0x0008 */
    unsigned char ready;    /* 0x000c */
    char pad000d[3];
    Widget *panel;          /* 0x0010 */
    char pad0014[0x28 - 0x14];
    LayoutGroup group;      /* 0x0028 */
    char pad0030[0x44 - 0x30];
    Item items[215];        /* 0x0044 */
    char pad1110[0x1184 - 0x1110];
    int gaugeWidth;         /* 0x1184 */
    Gauge plain[ABILITY_COUNT]; /* 0x1188 */
    Gauge full[ABILITY_COUNT]; /* 0x11b0 */
    Gauge current[ABILITY_COUNT]; /* 0x11d8 */
    Gauge gain[ABILITY_COUNT]; /* 0x1200 */
    char pad1228[0x1238 - 0x1228];
    int pictureX;           /* 0x1238 */
    char pad123c[0x1254 - 0x123c];
    Animation animations[ANIMATION_COUNT]; /* 0x1254 */
    char pad1740[0x1f45 - 0x1740];
    unsigned char listsReady; /* 0x1f45 */
    char pad1f46[2];
    Widget *listLayout;     /* 0x1f48 */
    char pad1f4c[0x280c - 0x1f4c];
    Item cursors[CURSOR_COUNT]; /* 0x280c */
    char pad285c[0x2864 - 0x285c];
    Widget *names;          /* 0x2864 */
    char pad2868[0x2878 - 0x2868];
    ListSlot categories;    /* 0x2878 */
    ListSlot costumes;      /* 0x2880 */
    ListSlotNamed rackets;  /* 0x2888 */
    ListSlotNamed faces;    /* 0x2894 */
    ListSlot extras;        /* 0x28a0 */
    ListSlot colors;        /* 0x28a8 */
    char pad28b0[0x2a24 - 0x28b0];
    int costumeCount;       /* 0x2a24 */
    int frames;             /* 0x2a28 */
};

struct Settings {
    char pad00[0x74];
    float gaugeStep;        /* 0x74 */
};

#define ModelAnimate FUN_00059e58
#define ModelUpdate FUN_0005fec8
#define AnimationUpdate FUN_002269e8
#define PictureScroll FUN_00193664
#define GetSettings FUN_00177ea4
#define ListUpdate FUN_00196c40
#define CLIP_LEFT_MIN DAT_00387f94
#define CLIP_LEFT_MAX DAT_00387f98
#define CLIP_RIGHT_MIN DAT_00387f9c
#define CLIP_RIGHT_MAX DAT_00387fa0
#define BLINK_ALPHA DAT_002d28ac

extern "C" {
void ModelAnimate(Model *);
void ModelUpdate(Model *);
void AnimationUpdate(Animation *);
void PictureScroll(DressUp *);
Settings *GetSettings();
void ListUpdate(ListView *, Item *);
extern int CLIP_LEFT_MIN, CLIP_LEFT_MAX, CLIP_RIGHT_MIN, CLIP_RIGHT_MAX;
extern const unsigned char BLINK_ALPHA[BLINK_FRAMES];
}

inline int Clamp(int v, const int &lo, const int &hi) { return v < lo ? lo : (hi < v ? hi : v); }

inline void SetAlpha(Quad *quad, int alpha)
{
    if (quad != 0 && (quad->type & 3) == 0)
        quad->color = (quad->color & 0xffffff) | alpha;
}

extern "C" void FUN_0018cfb8(DressUp *self)
{
    if (self->background != 0)
        self->background->Update();
    Model *model = self->model;
    if (model != 0) {
        ModelAnimate(model);
        ModelUpdate(model);
    }
    if (self->ready) {
        AnimationUpdate(&self->animations[0]);
        AnimationUpdate(&self->animations[1]);
        AnimationUpdate(&self->animations[2]);
        AnimationUpdate(&self->animations[3]);
        AnimationUpdate(&self->animations[4]);
        if (self->animations[4].active) {
            LayoutGroup *group = &self->group;
            Quad *quad = self->items[ITEM_PICTURE].quad;
            int dx = (int)group->layout->x - self->pictureX;
            int left = Clamp(quad->left + dx, CLIP_LEFT_MIN, CLIP_LEFT_MAX);
            int right = Clamp(quad->right + dx, CLIP_RIGHT_MIN, CLIP_RIGHT_MAX);
            group->widget->SetClip(1, left, quad->top, right, quad->bottom);
        }
        AnimationUpdate(&self->animations[5]);
        AnimationUpdate(&self->animations[6]);
        AnimationUpdate(&self->animations[7]);
        AnimationUpdate(&self->animations[8]);
        PictureScroll(self);
        self->panel->Update();
        for (int i = 0; i < ABILITY_COUNT; i++) {
            Gauge &plain = self->plain[i];
            Gauge &full = self->full[i];
            Gauge &current = self->current[i];
            Gauge &gain = self->gain[i];
            plain.Step(GetSettings()->gaugeStep);
            full.Step(GetSettings()->gaugeStep);
            current.Step(GetSettings()->gaugeStep);
            gain.Step(GetSettings()->gaugeStep);
            Item &plainItem = self->items[ITEM_PLAIN + i];
            Item &fullItem = self->items[ITEM_FULL + i];
            Item &currentItem = self->items[ITEM_CURRENT + i];
            Item &gainItem = self->items[ITEM_GAIN + i];
            plainItem.quad->right = plainItem.quad->left + (int)(self->gaugeWidth * plain.value);
            fullItem.quad->right = fullItem.quad->left + (int)(self->gaugeWidth * full.value);
            currentItem.quad->right = currentItem.quad->left + (int)(self->gaugeWidth * current.value);
            gainItem.quad->right = gainItem.quad->left + (int)(self->gaugeWidth * gain.value);
        }
    }
    if (self->listsReady) {
        self->listLayout->Update();
        self->names->Update();
        ListUpdate(self->categories.list, self->categories.items);
        ListUpdate(self->costumes.list, self->costumes.items);
        ListUpdate(self->rackets.list, self->rackets.items);
        ListUpdate(self->faces.list, self->faces.items);
        ListUpdate(self->extras.list, self->extras.items);
        ListUpdate(self->colors.list, self->colors.items);
        self->frames++;
        if (self->frames > FRAME_COUNT_LIMIT)
            self->frames >>= 2;
        int alpha = BLINK_ALPHA[(unsigned)self->frames % BLINK_FRAMES] << 24;
        Item *cursor = self->cursors;
        for (int i = 0; i < CURSOR_COUNT; i++, cursor++)
            SetAlpha(cursor->quad, alpha);
        Item *item = self->costumes.items;
        for (int i = 0; i < self->costumeCount; i++, item++)
            SetAlpha(item->quad, alpha);
    }
}

/* HSTMATCH module=hstp_trans_main.prx start=0x0022fcdc end=0x002300c0 symbol=FUN_0022fcdc lang=c++ data=0x00398fc4 */
/* Reconstruction by an AI agent: port of event_item_mode_00220768.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct Vec4 {
    float x, y, z, w;
    Vec4() {}
};
struct Mat4 {
    Vec4 r[4];
    Mat4() {}
    Mat4 &operator=(const Mat4 &o) { for (int i = 0; i < 4; i++) r[i] = o.r[i]; return *this; }
};
struct Placed {
    Mat4 place;
    void Place(const Mat4 &m) { place = m; }
};

struct NodeBase {
    char pad00[0x30];
};
struct FadeNode : NodeBase, Placed {
    char pad70[8];
    float alpha;         /* 0x78 */
};

struct Picture {
    char pad00[0x24];
    int frame;           /* 0x24 */
    int first;           /* 0x28 */
};

struct Place { float x, y, z, w; };

/* Pane with the picture of an event item, driven by a timer and a mode (0: got it, 1: lost it). */
struct EventItemPane {
    char pad00[0x5c];
    int item;            /* 0x5c */
    int mode;            /* 0x60 */
    int timer;           /* 0x64 */
    float grow;          /* 0x68 */
    FadeNode *node;      /* 0x6c */
    Picture *picture;    /* 0x70 */
};

extern "C" {
extern const Mat4 DAT_002cc260;
extern int DAT_00398360;
extern int DAT_00398f78;
extern float DAT_00398f8c, DAT_00398fbc, DAT_00398fc0;
extern Place DAT_003f3540[];
extern float DAT_003f3560;
extern char DAT_003eaad8[];
void FUN_00108dac(EventItemPane *);
void FUN_001c0984(void *, const char *);
void FUN_002300f0(EventItemPane *);
}

static inline float Limit(const float &v, const float &lo, const float &hi) { return v < lo ? lo : v > hi ? hi : v; }
static inline void SetFrame(Picture *p, int n) { p->frame = n; p->first = n; }

/* Shows an item in one of the two modes, moving (with its sound) or at rest. */
extern "C" void FUN_0022fcdc(EventItemPane *self, int item, int mode, int moving)
{
    Mat4 unit = DAT_002cc260;
    self->mode = mode;
    switch (mode) {
    case 0:
        if (moving) {
            self->timer = 0;
            self->grow = 1.0f;
            Placed *placed = self->node;
            placed->Place(unit);
            self->node->place.r[3].x = DAT_003f3540[self->mode].x;
            self->node->place.r[3].y = DAT_003f3540[self->mode].y;
            self->node->alpha = Limit(DAT_003f3560, DAT_00398fbc, DAT_00398fc0);
            FUN_00108dac(self);
            FUN_001c0984(DAT_003eaad8, "eventitem_get");
        } else {
            self->timer = 100;
            self->grow = DAT_00398f8c;
            Placed *placed = self->node;
            placed->Place(unit);
            self->node->place.r[3].x = DAT_003f3540[self->mode].x;
            self->node->place.r[3].y = DAT_003f3540[self->mode].y;
            self->node->alpha = 1.0f;
            FUN_00108dac(self);
        }
        self->item = item;
        break;
    case 1:
        if (moving) {
            self->timer = 50;
            self->grow = 0.5f;
            FUN_001c0984(DAT_003eaad8, "eventitem_release");
        } else {
            self->timer = DAT_00398360;
            self->node->alpha = 0.0f;
            FUN_00108dac(self);
        }
        break;
    }
    FUN_002300f0(self);
    SetFrame(self->picture, DAT_00398f78 + self->item);
}

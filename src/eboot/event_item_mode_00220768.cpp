/* HSTMATCH module=EBOOT.BIN start=0x00220768 end=0x00220b4c symbol=FUN_00220768 lang=c++ data=0x002f0bf8 */
/* Reconstruction by an AI agent from the disassembly (pane of approach_state_update_00220ba8.cpp); exact match verified; names and types await human review. */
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
extern const Mat4 DAT_002bc410;
extern int DAT_002eff94;
extern int DAT_002f0bac;
extern float DAT_002f0bc0, DAT_002f0bf0, DAT_002f0bf4;
extern Place DAT_0034a210[];
extern float DAT_0034a230;
extern char DAT_0034179c[];
void FUN_00103480(EventItemPane *);
void FUN_001b28f0(void *, const char *);
void FUN_00220b7c(EventItemPane *);
}

static inline float Limit(const float &v, const float &lo, const float &hi) { return v < lo ? lo : v > hi ? hi : v; }
static inline void SetFrame(Picture *p, int n) { p->frame = n; p->first = n; }

/* Shows an item in one of the two modes, moving (with its sound) or at rest. */
extern "C" void FUN_00220768(EventItemPane *self, int item, int mode, int moving)
{
    Mat4 unit = DAT_002bc410;
    self->mode = mode;
    switch (mode) {
    case 0:
        if (moving) {
            self->timer = 0;
            self->grow = 1.0f;
            Placed *placed = self->node;
            placed->Place(unit);
            self->node->place.r[3].x = DAT_0034a210[self->mode].x;
            self->node->place.r[3].y = DAT_0034a210[self->mode].y;
            self->node->alpha = Limit(DAT_0034a230, DAT_002f0bf0, DAT_002f0bf4);
            FUN_00103480(self);
            FUN_001b28f0(DAT_0034179c, "eventitem_get");
        } else {
            self->timer = 100;
            self->grow = DAT_002f0bc0;
            Placed *placed = self->node;
            placed->Place(unit);
            self->node->place.r[3].x = DAT_0034a210[self->mode].x;
            self->node->place.r[3].y = DAT_0034a210[self->mode].y;
            self->node->alpha = 1.0f;
            FUN_00103480(self);
        }
        self->item = item;
        break;
    case 1:
        if (moving) {
            self->timer = 50;
            self->grow = 0.5f;
            FUN_001b28f0(DAT_0034179c, "eventitem_release");
        } else {
            self->timer = DAT_002eff94;
            self->node->alpha = 0.0f;
            FUN_00103480(self);
        }
        break;
    }
    FUN_00220b7c(self);
    SetFrame(self->picture, DAT_002f0bac + self->item);
}

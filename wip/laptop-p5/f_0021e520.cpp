/* HSTMATCH module=EBOOT.BIN start=0x0021e520 end=0x0021e90c symbol=FUN_0021e520 lang=c++ */
struct Sprite {
    unsigned int color;
    short x0;
    short y0;
    short x1;
    short y1;
};

struct Anim {
    virtual void a0();
    virtual void a1();
    virtual void Update();
};

struct Item {
    virtual void i0();
    virtual void Show(int);
};

struct Row {
    void *label;
    void *value;
    char pad[0x10];
};

struct Hud {
    char pad0[0x60];
    Row rows[3];
    char pad1[4];
    Item *items[3];
    Sprite *spr[9];
    int left[9];
    int right[9];
    int top[9];
    int bottom[9];
    char pad2[0x174 - 0x16c];
    Anim anim;
    char pad3[0x1c8 - 0x178];
    int sel;
    int rank;
    char pad4[0x1e8 - 0x1d0];
    int frame;
};

extern "C" {
extern const float DAT_002f087c;
extern const float DAT_002f0880;
extern const float DAT_002f0884;
extern const float DAT_002f0888;
extern const int DAT_002f088c[16];
extern const float DAT_002f08cc;
extern const float DAT_002f08d0;
void FUN_000ffb3c(void *, int);
}

inline unsigned int Rgba(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    return r | (g << 8 | (a << 24 | b << 16));
}

inline int Curve(int k)
{
    if (k < 16)
        return DAT_002f088c[k];
    return 128;
}

static inline float Lerp(float from, float by, float t) { return from + by * t; }
static inline float Scale(int k) { return k < 16 ? DAT_002f088c[k] / 128.0f : 1.0f; }
static inline unsigned Gray(unsigned char c, float a) { return Rgba(c, c, c, (int)a); }
static inline unsigned GrayF(int c, float a) { return Rgba(c, c, c, (int)a); }
static inline void SetAlpha(Sprite *s, float a) { s->color = (s->color & 0xffffff) | ((unsigned char)(unsigned)a << 24); }
static inline void Place(Hud *self, int i, float w, float h)
{
    self->spr[i]->x0 = (short)(self->left[i] - w);
    self->spr[i]->x1 = (short)(self->right[i] + w);
    self->spr[i]->y0 = (short)(self->top[i] - h);
    self->spr[i]->y1 = (short)(self->bottom[i] + h);
}
static inline void PlaceG(Hud *self, int i, float w, float h, float g)
{
    float dx = w * g / 2.0f;
    float dy = h * g / 2.0f;
    self->spr[i]->x0 = (short)(self->left[i] - dx);
    self->spr[i]->x1 = (short)(self->right[i] + dx);
    self->spr[i]->y0 = (short)(self->top[i] - dy);
    self->spr[i]->y1 = (short)(self->bottom[i] + dy);
}

extern "C" void FUN_0021e520(Hud *self)
{
    self->anim.Update();
    self->frame++;
    if (self->frame >= DAT_002f087c) {
        self->items[self->sel]->Show(1);
        FUN_000ffb3c(self->rows[self->sel].label, self->rank < 10);
        FUN_000ffb3c(self->rows[self->sel].value, 0);
    } else {
        int i = self->sel * 3;
        float t = self->frame;
        int k = (int)(t * DAT_002f08cc);
        int fade = (int)(t * DAT_002f08d0);
        {{c:float scale = k < 16 ? DAT_002f088c[k] / 128.0f : 1.0f;
        float grow = -DAT_002f0880 + DAT_002f0880 * scale;|~|float grow = Lerp(-DAT_002f0880, DAT_002f0880, k < 16 ? DAT_002f088c[k] / 128.0f : 1.0f);|~|float grow = DAT_002f0880 * (k < 16 ? DAT_002f088c[k] / 128.0f : 1.0f) - DAT_002f0880;|~|float grow = -DAT_002f0880 + DAT_002f0880 * Scale(k);}}
        {{a:int c0 = Curve(k);
        unsigned col = Rgba(c0, c0, c0, (int)(float)Curve(k));|~|int c0 = Curve(k);
        float a0 = Curve(k);
        unsigned col = Rgba(c0, c0, c0, (int)a0);|~|unsigned col = Gray(Curve(k), Curve(k));|~|unsigned col = GrayF(Curve(k), Curve(k));}}
        {{p:Place(self, i, 15.0f * grow / 2.0f, 19.0f * grow / 2.0f);
        self->spr[i]->color = col;
        float s = DAT_002f0884 * fade / DAT_002f087c;
        Place(self, i + 1, 15.0f * grow / 2.0f, 19.0f * grow / 2.0f);
        self->spr[i + 1]->color = col;
        Place(self, i + 2, 95.0f * s / 2.0f, 60.0f * s / 2.0f);|~|float w = 15.0f * grow / 2.0f;
        float h = 19.0f * grow / 2.0f;
        Place(self, i, w, h);
        self->spr[i]->color = col;
        Place(self, i + 1, w, h);
        self->spr[i + 1]->color = col;
        float s = DAT_002f0884 * fade / DAT_002f087c;
        w = 95.0f * s / 2.0f;
        h = 60.0f * s / 2.0f;
        Place(self, i + 2, w, h);|~|PlaceG(self, i, 15.0f, 19.0f, grow);
        self->spr[i]->color = col;
        PlaceG(self, i + 1, 15.0f, 19.0f, grow);
        self->spr[i + 1]->color = col;
        float s = DAT_002f0884 * fade / DAT_002f087c;
        PlaceG(self, i + 2, 95.0f, 60.0f, s);}}
        float alpha = DAT_002f0888 - DAT_002f0888 * fade / DAT_002f087c;
        SetAlpha(self->spr[i + 2], alpha);
    }
}

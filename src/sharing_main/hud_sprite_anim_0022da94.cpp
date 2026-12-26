/* HSTMATCH module=hstp_trans_main.prx start=0x0022da94 end=0x0022de80 symbol=FUN_0022da94 lang=c++ */
/* Reconstruction by an AI agent: port of hud_sprite_anim_0021e520.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One frame of the pop-up of a reward row: its first two sprites grow from the row's rectangle by a curve, the third one
   grows and fades out; after 12 frames the row's item and labels are shown. */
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
extern const float DAT_00398c48;
extern const float DAT_00398c4c;
extern const float DAT_00398c50;
extern const float DAT_00398c54;
extern const int DAT_00398c58[16];
extern const float DAT_00398c98;
extern const float DAT_00398c9c;
void FUN_00105470(void *, int);
}

inline unsigned int Rgba(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    return r | (g << 8 | (a << 24 | b << 16));
}

/* The curve over 16 frames, then its end value. */
inline int Curve(int k)
{
    if (k < 16)
        return DAT_00398c58[k];
    return 128;
}

extern "C" void FUN_0022da94(Hud *self)
{
    self->anim.Update();
    self->frame++;
    if (self->frame >= DAT_00398c48) {
        self->items[self->sel]->Show(1);
        FUN_00105470(self->rows[self->sel].label, self->rank < 10);
        FUN_00105470(self->rows[self->sel].value, 0);
    } else {
        int i = self->sel * 3;
        float t = self->frame;
        int k = (int)(t * DAT_00398c98);
        int fade = (int)(t * DAT_00398c9c);
        float scale = k < 16 ? DAT_00398c58[k] / 128.0f : 1.0f;
        float grow = -DAT_00398c4c + DAT_00398c4c * scale;
        int grey = Curve(k);
        int opacity = Curve(k);
        self->spr[i]->x0 = (short)(self->left[i] - grow * 15.0f / 2.0f);
        self->spr[i]->x1 = (short)(self->right[i] + grow * 15.0f / 2.0f);
        self->spr[i]->y0 = (short)(self->top[i] - grow * 19.0f / 2.0f);
        self->spr[i]->y1 = (short)(self->bottom[i] + grow * 19.0f / 2.0f);
        unsigned int col = Rgba(grey, grey, grey, (int)(float)opacity);
        self->spr[i]->color = col;
        self->spr[i + 1]->x0 = (short)(self->left[i + 1] - grow * 15.0f / 2.0f);
        self->spr[i + 1]->x1 = (short)(self->right[i + 1] + grow * 15.0f / 2.0f);
        self->spr[i + 1]->y0 = (short)(self->top[i + 1] - grow * 19.0f / 2.0f);
        self->spr[i + 1]->y1 = (short)(self->bottom[i + 1] + grow * 19.0f / 2.0f);
        self->spr[i + 1]->color = col;
        float s = DAT_00398c50 * fade / DAT_00398c48;
        float w = s * 95.0f / 2.0f;
        float h = s * 60.0f / 2.0f;
        self->spr[i + 2]->x0 = (short)(self->left[i + 2] - w);
        self->spr[i + 2]->x1 = (short)(self->right[i + 2] + w);
        self->spr[i + 2]->y0 = (short)(self->top[i + 2] - h);
        self->spr[i + 2]->y1 = (short)(self->bottom[i + 2] + h);
        float alpha = DAT_00398c54 - DAT_00398c54 * fade / DAT_00398c48;
        self->spr[i + 2]->color = (self->spr[i + 2]->color & 0xffffff) | ((unsigned char)(unsigned int)alpha << 24);
    }
}

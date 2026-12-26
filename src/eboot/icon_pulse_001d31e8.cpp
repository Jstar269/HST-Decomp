/* HSTMATCH module=EBOOT.BIN start=0x001d31e8 end=0x001d3564 symbol=FUN_001d31e8 lang=c++ */
/* Clone of src/sharing_main/icon_pulse_001e0fec.cpp (hstclone.py tag a1225hEh): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Per-frame update of the pulsing icon: fades it in, eases and pulses its scale, centres it on the anchor sprite and hides it by state. */
struct Rect {
    short x0;
    short y0;
    short x1;
    short y1;
    short Width() const { return x1 - x0; }
    short Height() const { return y1 - y0; }
    short MidX() const { return (x0 + x1) / 2; }
    short MidY() const { return (y0 + y1) / 2; }
};

struct Sprite {
    unsigned color;             /* 0x00, alpha in the top byte */
    Rect rect;                  /* 0x04 */
    char pad0c[0x24 - 0x0c];
    int frame;                  /* 0x24 */
    int base_frame;             /* 0x28 */
    void SetFrame(int n) { frame = base_frame + n; }
    void SetX(short x) { short dx = x - rect.x0; rect.x0 = x; rect.x1 += dx; }
    void SetY(short y) { short dy = y - rect.y0; rect.y0 = y; rect.y1 += dy; }
    short MidX() const { return (rect.x0 + rect.x1) / 2; }
    short MidY() const { return (rect.y0 + rect.y1) / 2; }
    void SetCenter(short cx, short cy)
    {
        SetX(cx - rect.Width() / 2);
        SetY(cy - rect.Height() / 2);
    }
    void Scale(float sx, float sy)
    {
        short cx = rect.MidX();
        rect.x0 = (short)((float)cx + sx * (float)(rect.x0 - cx));
        rect.x1 = (short)((float)cx + sx * (float)(rect.x1 - cx));
        short cy = rect.MidY();
        rect.y0 = (short)((float)cy + sy * (float)(rect.y0 - cy));
        rect.y1 = (short)((float)cy + sy * (float)(rect.y1 - cy));
    }
};

struct IconPanel {
    char pad000[0x54];
    int state;                  /* 0x54 */
    char pad058[0x60 - 0x58];
    int timer;                  /* 0x60 */
    char pad064[0x6c - 0x64];
    Sprite *anchor;             /* 0x6c */
    char pad070[0xd4 - 0x70];
    int icon_frame;             /* 0xd4 */
    char pad0d8[0x16c - 0xd8];
    Sprite *icon;               /* 0x16c */
    char pad170[0x176 - 0x170];
    short icon_offset_y;        /* 0x176 */
    float icon_scale;           /* 0x178 */
    char pad17c[0x520 - 0x17c];
    int unk520;                 /* 0x520 */
    bool unk524;                /* 0x524 */
};

extern "C" {
float FUN_0000bc34(float x);    /* cosf */
void FUN_000ffca4(Sprite *sprite);
void FUN_000ffb3c(Sprite *sprite, bool off);
}
extern const unsigned DAT_002eaca4;
extern const unsigned DAT_002eaca8;

static inline unsigned Clamp(unsigned v, unsigned lo, unsigned hi) { return v < lo ? lo : (hi < v ? hi : v); }

extern "C" void FUN_001d31e8(IconPanel *self)
{
    float pulse = 1.0f;
    if (self->timer >= 5) {
        float c = FUN_0000bc34(6.2831855f * (float)((self->timer - 5) % 20) / 20.0f);
        pulse += 0.075f * (0.5f * (1.0f - c));
    }

    Sprite *icon = self->icon;
    unsigned color = icon->color;
    unsigned alpha = ((color >> 24) & 0xff) + 112;
    alpha = Clamp(alpha, DAT_002eaca4, DAT_002eaca8);
    icon->color = (color & 0x00ffffff) | ((alpha & 0xff) << 24);
    if (self->state == 0) {
        self->icon_scale += 0.7f * (0.93f - self->icon_scale);
        self->icon_scale *= pulse;
    } else {
        self->icon_scale = 0.93f;
    }
    self->icon->SetFrame(self->icon_frame);
    FUN_000ffca4(self->icon);
    self->icon->Scale(self->icon_scale, self->icon_scale);
    self->icon->SetCenter(self->anchor->MidX(), self->anchor->MidY() + self->icon_offset_y);

    int visible = 0;
    if (self->state == 0 || (self->state == 5 && self->unk520 == 0) || (self->state == 3 && self->unk524))
        visible = 1;
    FUN_000ffb3c(self->icon, !visible);
}

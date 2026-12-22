/* HSTMATCH module=EBOOT.BIN start=0x001d31e8 end=0x001d3564 symbol=FUN_001d31e8 lang=c++ */
/* MATCH-PENDING: duplicated rectangle types and an unexplained half-factor local need review. */
struct Rect {
    unsigned color;
    short left, top, right, bottom;
    char unk0c[0x18];
    int value24;
    int value28;
    short Left() const { return left; }
    short Top() const { return top; }
    short Right() const { return right; }
    short Bottom() const { return bottom; }
    short Width() const { return right - left; }
    short Height() const { return bottom - top; }
    void SetLeft(short v) { short d = v - left; left = v; right += d; }
    void SetTop(short v) { short d = v - top; top = v; bottom += d; }
};
struct State {
    char unk00[0x54];
    int mode;
    char unk58[8];
    int timer;
    char unk64[8];
    Rect *reference;
    char unk70[0x64];
    int offset;
    char unkd8[0x94];
    Rect *rect;
    char unk170[6];
    short offsetY;
    float scale;
    char unk17c[0x3a4];
    int unk520;
    unsigned char unk524;
};
extern "C" {
extern unsigned DAT_002eaca4, DAT_002eaca8;
float FUN_0000bc34(float);
void FUN_000ffca4(Rect *);
void FUN_000ffb3c(Rect *, int);
}
// EXACT byte result. The separate half-factor local was introduced to change
// FP scheduling; wip/rect_clean_001d31e8.cpp without it is eight words off.
// Rect overlaps the object declared in vcall_set_range_000ffca4.cpp and other
// rectangle sources. Reconcile the common type before installation.
static inline void ScaleRect(Rect *rect, float scale)
{
    short x = (rect->Left() + rect->Right()) / 2;
    rect->left = (short)(x + scale * (rect->left - x));
    rect->right = (short)(x + scale * (rect->right - x));
    short y = (rect->Top() + rect->Bottom()) / 2;
    rect->top = (short)(y + scale * (rect->top - y));
    rect->bottom = (short)(y + scale * (rect->bottom - y));
}
extern "C" void FUN_001d31e8(State *self)
{
    float pulse = 1.0f;
    if (self->timer >= 5) {
        float phase = ((self->timer - 5) % 20) * 6.2831855f / 20.0f;
        float cosine = FUN_0000bc34(phase);
        float half = 0.5f;
        pulse += 0.075f * (half * (1.0f - cosine));
    }
    unsigned color = self->rect->color;
    unsigned value = (unsigned char)(color >> 24) + 0x70;
    unsigned lo = DAT_002eaca4;
    unsigned alpha = value < lo ? lo : (DAT_002eaca8 < value ? DAT_002eaca8 : value);
    unsigned char alphaByte = alpha;
    self->rect->color = (color & 0xffffff) | ((unsigned)alphaByte << 24);
    if (self->mode == 0) {
        self->scale += 0.7f * (0.93f - self->scale);
        self->scale *= pulse;
    } else {
        self->scale = 0.93f;
    }
    self->rect->value24 = self->rect->value28 + self->offset;
    FUN_000ffca4(self->rect);
    ScaleRect(self->rect, self->scale);
    Rect *ref = self->reference;
    short targetY = self->offsetY + (short)((ref->top + ref->bottom) / 2);
    short targetX = (ref->left + ref->right) / 2;
    Rect *rect = self->rect;
    short width = rect->Width();
    short left = targetX - width / 2;
    rect->SetLeft(left);
    short height = rect->Height();
    short top = targetY - height / 2;
    rect->SetTop(top);
    int visible = 0;
    if (self->mode == 0 || (self->mode == 5 && self->unk520 == 0) ||
        (self->mode == 3 && self->unk524 != 0))
        visible = 1;
    FUN_000ffb3c(self->rect, (visible != 0) ^ 1);
}
// near miss from lane terraflex-20261205 (unreviewed)

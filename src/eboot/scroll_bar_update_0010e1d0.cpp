/* HSTMATCH module=EBOOT.BIN start=0x0010e1d0 end=0x0010e3b8 symbol=FUN_0010e1d0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lanes fm8 and bg2); exact match verified; names and types await human review. */
/* Places the thumb of a scroll bar (its two ends and the stretched middle) and hides the arrow at either end. */
struct Cell {
    short unk00;
    short unk02;
    short unk04;
    short x0;               /* 0x06 */
    short unk08;
    short x1;               /* 0x0a */
    short Width() const { return x1 - x0; }
    void SetX(short v) { short d = v - x0; x0 = v; x1 += d; }
};
struct ScrollBar {
    virtual void v0();
    virtual void Show(int shown);
    char pad04[0x10 - 0x04];
    Cell **cells;           /* 0x10 */
    char pad14[0xd0 - 0x14];
    int start;              /* 0xd0 */
    int length;             /* 0xd4 */
    int total;              /* 0xd8 */
    int visible;            /* 0xdc */
    float position;         /* 0xe0 */
};
extern "C" void FUN_000ffb3c(Cell *cell, bool hidden);
static inline int Abs(int v) { return v < 0 ? -v : v; }
extern "C" void FUN_0010e1d0(ScrollBar *self)
{
    if (self->total <= 0 || self->visible <= 0)
        return;
    float ratio;
    float unit;
    if (self->total <= self->visible) {
        ratio = 1.0f;
        unit = 0.0f;
    } else {
        ratio = (float)self->visible / (float)self->total;
        unit = (float)self->length / (float)self->total;
        self->Show(0);
    }
    float left = (float)self->start + unit * self->position;
    int end = self->start + self->length;
    short right = left + (float)self->length * ratio;
    if (Abs(right - end) < 2)
        right = end;
    self->cells[2]->SetX(left - self->cells[2]->Width());
    self->cells[0]->SetX(right);
    self->cells[1]->x0 = left;
    self->cells[1]->x1 = right;
    FUN_000ffb3c(self->cells[4], self->position <= 0.0f);
    FUN_000ffb3c(self->cells[3], self->position >= (float)(self->total - self->visible));
}

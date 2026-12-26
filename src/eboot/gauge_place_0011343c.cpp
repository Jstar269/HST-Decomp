/* HSTMATCH module=EBOOT.BIN start=0x0011343c end=0x00113580 symbol=FUN_0011343c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane sn7); exact match verified; names and types await human review. */
/* Places a gauge: draws its bar at x, y with at least the smallest width, moves its end cell and starts the fill. */
#define END_CELL_OFFSET 19
#define FIRST_CELL 6

struct Cell {
    short unk00;
    short unk02;
    short x0, y0, x1, y1;       /* 0x04 */
    short Width() const { return x1 - x0; }
    void SetX(short v) { short d = v - x0; x0 = v; x1 += d; }
    void SetY(short v) { short d = v - y0; y0 = v; y1 += d; }
    void Move(short nx, short ny) { SetX(nx); SetY(ny); }
};
struct Table {
    char pad00[0x10];
    Cell **cells;               /* 0x10 */
};
struct Layout {
    Table *table;               /* 0x00 */
};
struct Gauge {
    Layout *layout;             /* 0x00 */
    int bar;                    /* 0x04 */
    int unk08;
    int index;                  /* 0x0c */
    int width;                  /* 0x10 */
    int unk14;
    int unk18;
};
extern "C" {
extern const int DAT_002d9364;
void FUN_00112674(Layout *layout, int x, int y, int width, int arg, unsigned colour, int index, int kind);
void FUN_00112e10(int bar, int index, int columns, int rows);
}
static inline int Max(int a, const int &b) { return a < b ? b : a; }
static inline Cell *GetCell(Layout *layout, int i) { return layout->table->cells[i]; }
static inline void MoveCell(Gauge *self, int i, short x, short y)
{
    Cell *cell = GetCell(self->layout, i);
    cell->Move(x + self->width - cell->Width() * 6, y + END_CELL_OFFSET);
}
extern "C" void FUN_0011343c(Gauge *self, int index, int x, int y, short width)
{
    self->index = index;
    int i = self->index;
    self->width = (short)Max(width, DAT_002d9364);
    FUN_00112674(self->layout, x, y, self->width, 0, 0x80808080, i, 3);
    int slot = i + FIRST_CELL;
    MoveCell(self, slot, x, y);
    FUN_00112e10(self->bar, slot, 3, 1);
    self->unk14 = 0;
    self->unk18 = 0;
}

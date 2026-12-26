/* HSTMATCH module=EBOOT.BIN start=0x00043ca0 end=0x00043f38 symbol=FUN_00043ca0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct Params {
  float a, b;
  unsigned short c;
  float d, e, f, g;
  signed char h;
  short i, j, k, l;
  Params() : a(0.0f), b(0.0f), c(0), d(1.0f), e(1.0f), f(0.0f), g(0.0f), h(0), i(0), j(0), k(-32), l(16) {}
};


struct Entry { Params style; const unsigned short *text; unsigned color; };
struct Cell { short a, b; int c; };
struct Index { short a, b; };
struct Obj {
    char pad[0x6c];
    unsigned short text[2048];
    unsigned short *cursor;
    Entry entries[2048];
    Entry *end;
    void *list;
    char pad19078[40];
    int count;
    Cell *cells;
    int unk190a8;
    Index *indices;
};
extern "C" {
extern char DAT_00311170[];
void FUN_00050d8c(void *, int);
void FUN_00051490(void *, int, int, int, int, int, int);
void FUN_00044550(Obj *, Params *, unsigned short, unsigned);
void FUN_0005185c(void *);
int FUN_001972d0();
int FUN_001972fc();
}
extern "C" int FUN_00043ca0(Obj *o)
{
    if (o->entries != o->end) {
        FUN_00050d8c(DAT_00311170, 0);
        FUN_00051490(o->list, 0, 0, 480, 272, 0, 0);
        for (int i = 0; i < o->end - o->entries; ++i) {
            Entry &entry = o->entries[i];
            Params style = entry.style;
            if (0.0f < style.b + 14.0f * style.e && style.b < 272.0f) {
                const unsigned short *text = entry.text;
                unsigned color = entry.color;
                unsigned short ch;
                while ((ch = *text++) != 0)
                    FUN_00044550(o, &style, ch, color);
            }
        }
        FUN_0005185c(o->list);
    }
    int result = FUN_001972d0();
    if (o->cells && o->indices) {
        o->cursor = o->text;
        o->end = o->entries;
        for (int i = 0; i < o->count; ++i) {
            o->cells[i].b = 0;
            o->indices[i].a = 0;
        }
        result = FUN_001972fc();
    }
    return result;
}

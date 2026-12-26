/* HSTMATCH module=hstp_trans_main.prx start=0x001802a0 end=0x00180484 symbol=FUN_001802a0 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
struct Shop { int kind; int count; };
struct List { int m0; int type; };
struct Cursor { int v[5]; void *result; };
struct Menu {
    char pad0[0x174]; void *draw; List *list; char pad1[0x1d4 - 0x17c]; Shop *shop;
    char pad2[0x548 - 0x1d8]; void *(*getName)(int id); char pad3[0x560 - 0x54c];
    int sel; int top; int shown;
};
extern "C" {
void FUN_00177f38(const char *fmt, const char *expr, const char *file, int line);
void FUN_00189c90(List *list, Cursor *c, int a, int b, int d, int e);
void FUN_0019078c(void *draw, int id, int a, int b, int x, int y);
extern const char DAT_00387a88[], DAT_00387c04[], DAT_00387ac4[];
extern int DAT_00387c24;
extern int DAT_00387c28;
extern int DAT_002d2430[][4];
}
#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00177f38(DAT_00387a88, txt, DAT_00387ac4, line); for (;;) {} } } while (0)
inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : (hi < v ? hi : v); }
extern "C" void FUN_001802a0(Menu *m, int delta, int id, int x, int y)
{
    HST_ASSERT(m->shop, DAT_00387c04, 5288);
    int max = m->shop->count < 4 ? 0 : m->shop->count - 4;
    if (delta < 0) {
        if (m->sel + delta < 0) {
            m->sel = 0;
            m->shown = m->top;
            m->shown = Clamp(m->shown, DAT_00387c24, max);
        } else {
            m->sel += delta;
        }
    } else {
        if (m->sel + delta > 3) {
            m->sel = 3;
            m->shown = m->top - 3;
            m->shown = Clamp(m->shown, DAT_00387c28, max);
        } else {
            m->sel += delta;
        }
    }
    Cursor c;
    c.result = m->getName(id);
    c.v[0] = 0x7fffffff;
    c.v[1] = 0x7fffffff;
    c.v[2] = 0x7fffffff;
    c.v[3] = 0x7fffffff;
    c.v[4] = 0x7fffffff;
    for (int i = 0; i < 4; i++)
        FUN_00189c90(m->list, &c, 0, 1, DAT_002d2430[m->list->type][i], 1);
    FUN_0019078c(m->draw, id, 0, 1, x, y);
}

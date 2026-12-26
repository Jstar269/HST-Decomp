/* HSTMATCH module=hstp_trans_main.prx start=0x001bc66c end=0x001bc7b0 symbol=FUN_001bc66c lang=c++ */
/* Clone of src/eboot/select_slot_highlight_001aef94.cpp (hstclone.py tag c071107): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (starting from a near-miss draft of lane dsn6), restructured by an AI agent: p+28 sub-record, Node items accessed through an inline unsigned operator[] (keeps the loop index un-strength-reduced); exact match verified; names and types await human review. */
extern int DAT_00389a68;
extern int DAT_00389a6c;
extern "C" void FUN_001b7400(int);
extern "C" int FUN_001aa91c(void);
extern "C" void FUN_00108f54(int, int);
extern "C" void FUN_001b9500(void *);
extern "C" int FUN_001b1fa8(int, int);
extern "C" void FUN_00105470(int, int);

static inline int Clamp(const int &v, const int &lo, const int &hi)
{
    return v < lo ? lo : (hi < v ? hi : v);
}

struct Node { char pad[16]; int **items; int count; int *&operator[](unsigned i) { return items[i]; } };
struct Sub { int x; Node *node; };
struct P { char pad[28]; Sub sub; };
struct Self { char pad0[4]; int f4; void *f8; void *fc; P *f10; };

extern "C" void FUN_001bc66c(struct Self *self)
{
    FUN_001b7400(self->f4);
    int *q = (int *)self->f8;
    FUN_001aa91c();
    FUN_00108f54(*q, 0);
    FUN_001b9500(q);
    FUN_00108f54(*(int *)self->fc, 1);
    P *p = self->f10;
    FUN_00108f54(*(int *)p, 0);
    int a = FUN_001aa91c();
    int b = FUN_001aa91c();
    int idx = FUN_001b1fa8(b, *(int *)(a + 0x2c4)) - 1;
    int sel = Clamp(idx, DAT_00389a68, DAT_00389a6c);
    Sub *sub = &p->sub;
    Node *node = sub->node;
    int i = 0;
    if (0 < node->count) {
        do {
            FUN_00105470((int)(*node)[i], i != sel);
            i++;
        } while (i < node->count);
    }
    *(*sub->node)[sel] = 0x80808080;
}

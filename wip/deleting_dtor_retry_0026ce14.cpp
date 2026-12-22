/* HSTMATCH module=EBOOT.BIN start=0x0026ce14 end=0x0026d224 symbol=FUN_0026ce14 lang=c++ */
struct Item { virtual ~Item(); };
struct DtorArgs {
    int unk00;
    void *data;
    int size;
};
extern "C" void FUN_0027a530(void *, int);
extern "C" void FUN_0027a5e0(void *, int);
struct Inner530 {
    char data[12];
    ~Inner530() { FUN_0027a530(this, 0); }
};
struct Middle530 {
    Inner530 inner;
};
struct Member530 { Middle530 middle; };
struct Inner5e0 {
    char data[12];
    ~Inner5e0() { FUN_0027a5e0(this, 0); }
};
struct Middle5e0 {
    Inner5e0 inner;
};
struct Member5e0 { Middle5e0 middle; };
struct Obj {
    void *vtable;
    char unk04[0x38];
    void *secondaryVtable;
    char unk40[0x90 - 0x40];
    Member530 member90;
    Member530 member9c;
    Member530 membera8;
    Member530 memberb4;
    Member530 memberc0;
    Member530 membercc;
    Member5e0 memberd8;
    DtorArgs cleanup;
    Item *itemf0;
    Item *itemf4;
    char unkf8[4];
    Item *itemfc;
    Item *item100;
    char unk104[0x190 - 0x104];
    char member190[0x790];
    char member920[0xec];
    Item *itema0c;
    char unka10[0x2c];
    Item *itema3c;
};
struct Row { float x, y, z, w; };
struct Mat4 { Row a, b, c, d; Mat4() {} };
struct ViewBase {
    char unk00[0x30];
};
struct View : ViewBase, Mat4 {
    void setPosition(float x, float y) { d.x = x; d.y = y; }
};
struct ViewHolder { View *view; };
struct Manager {
    char unk00[4];
    ViewHolder *holder;
    char unk08[0x74 - 8];
    float x;
    float y;
};
extern "C" {
extern char DAT_00309bdc, DAT_00309bf8;
extern int DAT_00331b84, DAT_003386c8, DAT_0034179c;
extern Manager *DAT_003415ac;
extern const Mat4 DAT_002bc410;
void FUN_00063478(int, float);
void FUN_001b2ee0(int *);
int FUN_0008d994(int);
void FUN_00103540(int, float);
void FUN_00293ae0(void *, int);
void FUN_0005ba00(void *, int);
void FUN_0027a2f4(void *, void *, void *, void *);
void FUN_0027a5e0(void *, int);
void FUN_0027a530(void *, int);
void FUN_00102ea4(void *, int);
void FUN_0001f0f0(void *, int);
void FUN_00000a00(void *);
}
extern "C" Obj *FUN_0026ce14(Obj *self, short flags)
{
    if (self != 0) {
        self->vtable = &DAT_00309bdc;
        self->secondaryVtable = &DAT_00309bf8;
        FUN_00063478(DAT_00331b84, 203000.0f);
        if (self->itemf0) { delete self->itemf0; self->itemf0 = 0; }
        if (self->itemfc) { delete self->itemfc; self->itemfc = 0; }
        if (self->itema0c) { delete self->itema0c; self->itema0c = 0; }
        if (self->item100) { delete self->item100; self->item100 = 0; }
        if (self->itemf4) { delete self->itemf4; self->itemf4 = 0; }
        Item *last = self->itema3c;
        if (last) { delete last; self->itema3c = 0; }
        FUN_001b2ee0(&DAT_0034179c);
        int obj = FUN_0008d994(DAT_003386c8);
        if (obj != 0)
            FUN_00103540(obj, 100000.0f);
        ViewHolder **holder = &DAT_003415ac->holder;
        View *view = (*holder)->view;
        Mat4 *matrix = view;
        *matrix = DAT_002bc410;
        (*holder)->view->d.x = 240.0f;
        DAT_003415ac->holder->view->d.y = 136.0f;
        DAT_003415ac->x = 1.0f;
        DAT_003415ac->y = 1.0f;
        FUN_00293ae0(self->member920, -1);
        FUN_0005ba00(self->member190, -1);
        void **data = &self->cleanup.data;
        int size = self->cleanup.size;
        void *out;
        FUN_0027a2f4(&out, &self->cleanup, &size, &data);
        self->memberd8.~Member5e0();
        self->membercc.~Member530();
        self->memberc0.~Member530();
        self->memberb4.~Member530();
        self->membera8.~Member530();
        self->member9c.~Member530();
        self->member90.~Member530();
        FUN_00102ea4(&self->secondaryVtable, 0);
        FUN_0001f0f0(self, 0);
        if (flags > 0)
            FUN_00000a00(self);
    }
    return self;
}
// NEAR 76/260, same instruction count. Typed delete/clear pairs match the
// retail cleanup sequence, and a non-POD Mat4 plus base conversion matches
// the batched matrix copy. Repeated view writes and the embedded cleanup
// object's null checks remain unresolved. Nested dtor wrappers and altered
// inline depth did not improve the score. Explicit vtable assignments and
// provisional shared types remain draft scaffolding, not installable.
// near miss from lane terraflex-20261205 (unreviewed)

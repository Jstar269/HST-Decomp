/* HSTMATCH module=hstp_trans_main.prx start=0x001e46a4 end=0x001e4834 symbol=FUN_001e46a4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (structure taken from the sibling constructor src/eboot/FUN_0026b590.cpp); corrected by an AI agent (Claude Code, claude-opus-5-6): the columns kept in arrays of a class type, indexed by unsigned long; exact match verified; names and types await human review. */
extern "C" {
extern char DAT_003b264c;
extern char DAT_003b2680;
extern char DAT_002d7334[];
extern char DAT_002d7340[];
extern char DAT_002d7348[];
extern char DAT_002d7354[];
extern char DAT_002d735c[];
}
#define COLUMN_COUNT 2

/* Fixed array of the library (its size type is unsigned long). */
template <class T, int N> struct Array {
    T elems[N];
    T &operator[](unsigned long i) { return elems[i]; }
};

struct Rect {
    char pad0[4];
    short left;   /* 0x04 */
    short top;    /* 0x06 */
    short right;  /* 0x08 */
    short bottom; /* 0x0a */
    char pad1[0x20 - 0xc];
    Rect *unk20;  /* 0x20 */
};
struct Node {
    void *vptr;
    char pad[0x50];
    unsigned char unk54;
    unsigned char unk55;
    Rect *rectRef;       /* 0x58 the unk20 rect of one looked up in part68 */
    int columnCount;   /* 0x5c */
    char pad60[4];
    void *part64;      /* 0x64 */
    void *part68;      /* 0x68 group the column rects are looked up in */
    Array<Rect *, COLUMN_COUNT> items;    /* 0x6c */
    Array<short, COLUMN_COUNT> centerX;   /* 0x74 */
    Array<short, COLUMN_COUNT> centerY;   /* 0x78 */
    Array<float, COLUMN_COUNT> scale;     /* 0x7c */
    int unk84;
};
struct VC {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void m();
};
extern "C" {
void FUN_0010873c(Node *);
void FUN_00109a44(Node *, char *, int);
void *FUN_00109304(Node *, char *, int);
Rect *FUN_00108124(void *, char *);
void FUN_000143b0(char *, char *, unsigned);
void FUN_001dff28(Rect *);
void FUN_001dfd08(Node *);
}
extern "C" Node *FUN_001e46a4(Node *self)
{
    char name[64];
    FUN_0010873c(self);
    self->vptr = &DAT_003b264c;
    self->unk54 = 0;
    self->unk55 = 0;
    self->rectRef = 0;
    self->vptr = &DAT_003b2680;
    self->unk84 = 0;
    FUN_00109a44(self, DAT_002d735c, 0);
    self->part64 = FUN_00109304(self, DAT_002d7354, 0);
    self->part68 = FUN_00109304(self, DAT_002d7348, 0);
    self->rectRef = FUN_00108124(self->part68, DAT_002d7340)->unk20;
    for (unsigned i = 0; i < COLUMN_COUNT; i++) {
        FUN_000143b0(name, DAT_002d7334, i);
        Rect *rect = FUN_00108124(self->part68, name);
        self->items[i] = rect;
        self->centerX[i] = (rect->left + rect->right) / 2;
        self->centerY[i] = (self->items[i]->top + self->items[i]->bottom) / 2;
        self->scale[i] = 1.0f;
    }
    self->unk55 = 0;
    self->columnCount = COLUMN_COUNT;
    FUN_001dff28(self->rectRef);
    self->unk55 = 0;
    FUN_001dfd08(self);
    ((VC *)self)->m();
    return self;
}

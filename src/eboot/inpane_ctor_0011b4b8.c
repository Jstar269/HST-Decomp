/* HSTMATCH module=EBOOT.BIN start=0x0011b4b8 end=0x0011b5c4 symbol=FUN_0011b4b8 lang=c99 */
/* Reconstruction by an AI agent: port of inpane_point_ctor_0011a95c.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
typedef struct ModelRes {
    char pad00[0x24];
    int unk24;
} ModelRes;

typedef struct Entry_0011b4b8 {
    int idx;
    char *name;
    int result;
} Entry_0011b4b8;

typedef struct Inpane_0011b4b8 {
    void *pane;
    void *parts[1];
    ModelRes *models[2];
} Inpane_0011b4b8;

extern char DAT_002d9c5c[];
extern char DAT_002c1308[];
extern char *const DAT_002da0f4;
extern char *DAT_002da0b8[];
extern Entry_0011b4b8 DAT_002da0cc[];
extern void FUN_000143b0(char *, char *, char *, char *);
extern void *FUN_00000bcc(int);
extern void *FUN_00102e38(void *);
extern void FUN_00104118(void *, char *, int);
extern void FUN_00103540(float, void *);
extern void FUN_001037c8(void *, int);
extern void *FUN_001039d8(void *, char *, int);
extern ModelRes *FUN_001026b8(void *, char *);

Inpane_0011b4b8 *FUN_0011b4b8(Inpane_0011b4b8 *self)
{
    char buf[256];
    void *mem;
    int i;
    char **names;

    FUN_000143b0(buf, DAT_002d9c5c, DAT_002c1308, DAT_002da0f4);
    mem = FUN_00000bcc(0x54);
    if (mem != 0) {
        mem = FUN_00102e38(mem);
    }
    self->pane = mem;
    FUN_00104118(mem, buf, 0);
    FUN_00103540(3099.0f, self->pane);
    FUN_001037c8(self->pane, -4096);
    i = 0;
    names = DAT_002da0b8;
    do {
        self->parts[i] = FUN_001039d8(self->pane, *names, 0);
        i++;
        names++;
    } while (i < 1);
    {
        int j;
        Entry_0011b4b8 *tab;
        j = 0;
        tab = DAT_002da0cc;
        do {
            ModelRes *r = FUN_001026b8(self->parts[tab->idx], tab->name);
            self->models[j] = r;
            j++;
            tab->result = r->unk24;
            tab++;
        } while (j < 2);
    }
    return self;
}

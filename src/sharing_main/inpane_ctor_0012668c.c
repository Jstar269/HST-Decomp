/* HSTMATCH module=hstp_trans_main.prx start=0x0012668c end=0x00126798 symbol=FUN_0012668c lang=c99 */
/* Clone of src/eboot/inpane_ctor_0011b4b8.c (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent: port of inpane_point_ctor_0011a95c.cpp from the same module, addresses and asserts taken from the disassembly (lane agy1224s25, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
typedef struct ModelRes {
    char pad00[0x24];
    int unk24;
} ModelRes;

typedef struct Entry_0012668c {
    int idx;
    char *name;
    int result;
} Entry_0012668c;

typedef struct Inpane_0012668c {
    void *pane;
    void *parts[1];
    ModelRes *models[2];
} Inpane_0012668c;

extern char DAT_00380c3c[];
extern char DAT_002d16e8[];
extern char *const DAT_003810d4;
extern char *DAT_00381098[];
extern Entry_0012668c DAT_003810ac[];
extern void FUN_000143b0(char *, char *, char *, char *);
extern void *FUN_00000bcc(int);
extern void *FUN_0010873c(void *);
extern void FUN_00109a44(void *, char *, int);
extern void FUN_00108e6c(float, void *);
extern void FUN_001090f4(void *, int);
extern void *FUN_00109304(void *, char *, int);
extern ModelRes *FUN_00108124(void *, char *);

Inpane_0012668c *FUN_0012668c(Inpane_0012668c *self)
{
    char buf[256];
    void *mem;
    int i;
    char **names;

    FUN_000143b0(buf, DAT_00380c3c, DAT_002d16e8, DAT_003810d4);
    mem = FUN_00000bcc(0x54);
    if (mem != 0) {
        mem = FUN_0010873c(mem);
    }
    self->pane = mem;
    FUN_00109a44(mem, buf, 0);
    FUN_00108e6c(3099.0f, self->pane);
    FUN_001090f4(self->pane, -4096);
    i = 0;
    names = DAT_00381098;
    do {
        self->parts[i] = FUN_00109304(self->pane, *names, 0);
        i++;
        names++;
    } while (i < 1);
    {
        int j;
        Entry_0012668c *tab;
        j = 0;
        tab = DAT_003810ac;
        do {
            ModelRes *r = FUN_00108124(self->parts[tab->idx], tab->name);
            self->models[j] = r;
            j++;
            tab->result = r->unk24;
            tab++;
        } while (j < 2);
    }
    return self;
}

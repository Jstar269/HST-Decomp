/* HSTMATCH module=hstp_trans_main.prx start=0x002b4b00 end=0x002b4d88 symbol=__ct__10C_002b4b00Fv lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s15, Claude Opus 5.6); exact match verified; names and types await human review. */
/* Ad hoc match history screen: loads the two layouts, looks up its panels and picks the background of the current court. */
struct Element {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void SetPriority(int priority);
    char pad04[0x10 - 4];
    Element **children;       /* 0x10 */
    int count;                /* 0x14 */
    Element *Child(unsigned i) const { return children[i]; }
    int Count() const { return count; }
    char pad18[0xd8 - 0x18];
    int unkd8;                /* 0xd8 */
    char paddc[0x114 - 0xdc];
    bool unk114;              /* 0x114 */
    void Reset() { unkd8 = 0; unk114 = true; }
};

struct Find {
    char pad00[0x20];
    Element *element;         /* 0x20 */
    int value;                /* 0x24 */
};

struct Binding {
    int panel;
    const char *name;
    int value;
};

class B_0010873c {
public:
    B_0010873c();
    virtual ~B_0010873c();
    char pad04[0x54 - 4];
};

class C_002b4b00 : public B_0010873c {
public:
    C_002b4b00();
    virtual ~C_002b4b00();
    B_0010873c *back;         /* 0x54 */
    Element *panels[6];       /* 0x58 */
    Find *finds[25];          /* 0x70 */
    Element *main;            /* 0xd4 */
    void *model;              /* 0xd8 */
    Element *courts;          /* 0xdc */
    bool unke0;               /* 0xe0 */
};

extern "C" {
extern const char DAT_003a9b30[];  /* "data/menu/ad_history/ad_history_00.lay" */
extern const char DAT_003a9b58[];  /* "data/menu/ad_history/ad_history_04.lay" */
extern const char DAT_003a9b80[];  /* "bg" */
extern const char DAT_003a9b84[];  /* "court_bg0" */
extern int DAT_003f3464;
extern const char *DAT_003a9900[];
extern Binding DAT_003a99fc[];
extern void *DAT_003f46a0;
extern void *DAT_003e1a08;
void FUN_00109a44(B_0010873c *, const char *, int);
void FUN_00108e6c(B_0010873c *, float);
Element *FUN_00109304(B_0010873c *, const char *, int);
Find *FUN_00108124(Element *, const char *);
void FUN_00105470(Element *, int);
void *FUN_0008f170(void *);
void FUN_00108f54(void *, int);
int FUN_0020d1e0(int, int, int);
void FUN_0011988c(void *, int, int);
void FUN_002b4f7c(C_002b4b00 *, int, int);
}

extern "C" B_0010873c *FUN_0010873c(void *);
extern "C" void *FUN_00000bcc(unsigned);
static inline B_0010873c *New() { void *p = FUN_00000bcc(sizeof(B_0010873c)); if (p) p = FUN_0010873c(p); return (B_0010873c *)p; }
static inline void Select(Element *list, int index)
{
    for (int i = 0; i < list->Count(); i++)
        FUN_00105470(list->Child(i), i != index);
}

C_002b4b00::C_002b4b00()
{
    FUN_00109a44(this, DAT_003a9b30, 0);
    FUN_00108e6c(this, 1000.0f);
    back = New();
    FUN_00109a44(back, DAT_003a9b58, 0);
    FUN_00108e6c(back, 1000.0f);
    FUN_00109304(back, DAT_003a9b80, 0)->SetPriority(-6144);
    courts = FUN_00108124(FUN_00109304(back, DAT_003a9b80, 0), DAT_003a9b84)->element;
    Select(courts, DAT_003f3464);
    for (int i = 0; i < 6; i++) {
        Element *panel = panels[i] = FUN_00109304(this, DAT_003a9900[i], 0);
        panel->SetPriority(-2048);
    }
    for (int i = 0; i < 25; i++) {
        Find *find = FUN_00108124(panels[DAT_003a99fc[i].panel], DAT_003a99fc[i].name);
        finds[i] = find;
        DAT_003a99fc[i].value = find->value;
    }
    main = finds[1]->element;
    main->Reset();
    main->SetPriority(-16);
    unke0 = false;
    model = 0;
    DAT_003f46a0 = 0;
    if (DAT_003e1a08) {
        model = FUN_0008f170(DAT_003e1a08);
        if (model) {
            DAT_003f46a0 = model;
            FUN_00108f54(DAT_003f46a0, 0);
            FUN_0011988c(DAT_003f46a0, FUN_0020d1e0(18, 49, 1), 0);
        }
    }
    FUN_002b4f7c(this, 0, 0);
}

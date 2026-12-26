/* HSTMATCH module=EBOOT.BIN start=0x002a5370 end=0x002a55f8 symbol=__ct__10C_002a5370Fv lang=c++ */
/* Clone of src/sharing_main/ad_history_ctor_002b4b00.cpp (hstclone.py tag a1225hEh): addresses substituted; exact match verified; names and types await human review. */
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

class B_00102e38 {
public:
    B_00102e38();
    virtual ~B_00102e38();
    char pad04[0x54 - 4];
};

class C_002a5370 : public B_00102e38 {
public:
    C_002a5370();
    virtual ~C_002a5370();
    B_00102e38 *back;         /* 0x54 */
    Element *panels[6];       /* 0x58 */
    Find *finds[25];          /* 0x70 */
    Element *main;            /* 0xd4 */
    void *model;              /* 0xd8 */
    Element *courts;          /* 0xdc */
    bool unke0;               /* 0xe0 */
};

extern "C" {
extern const char DAT_00300a94[];  /* "data/menu/ad_history/ad_history_00.lay" */
extern const char DAT_00300abc[];  /* "data/menu/ad_history/ad_history_04.lay" */
extern const char DAT_00300ae4[];  /* "bg" */
extern const char DAT_00300ae8[];  /* "court_bg0" */
extern int DAT_0034a12c;
extern const char *DAT_00300864[];
extern Binding DAT_00300960[];
extern void *DAT_0034b354;
extern void *DAT_003386c8;
void FUN_00104118(B_00102e38 *, const char *, int);
void FUN_00103540(B_00102e38 *, float);
Element *FUN_001039d8(B_00102e38 *, const char *, int);
Find *FUN_001026b8(Element *, const char *);
void FUN_000ffb3c(Element *, int);
void *FUN_0008d994(void *);
void FUN_00103628(void *, int);
int FUN_001fea10(int, int, int);
void FUN_00110a78(void *, int, int);
void FUN_002a57ec(C_002a5370 *, int, int);
}

extern "C" B_00102e38 *FUN_00102e38(void *);
extern "C" void *FUN_00000bcc(unsigned);
static inline B_00102e38 *New() { void *p = FUN_00000bcc(sizeof(B_00102e38)); if (p) p = FUN_00102e38(p); return (B_00102e38 *)p; }
static inline void Select(Element *list, int index)
{
    for (int i = 0; i < list->Count(); i++)
        FUN_000ffb3c(list->Child(i), i != index);
}

C_002a5370::C_002a5370()
{
    FUN_00104118(this, DAT_00300a94, 0);
    FUN_00103540(this, 1000.0f);
    back = New();
    FUN_00104118(back, DAT_00300abc, 0);
    FUN_00103540(back, 1000.0f);
    FUN_001039d8(back, DAT_00300ae4, 0)->SetPriority(-6144);
    courts = FUN_001026b8(FUN_001039d8(back, DAT_00300ae4, 0), DAT_00300ae8)->element;
    Select(courts, DAT_0034a12c);
    for (int i = 0; i < 6; i++) {
        Element *panel = panels[i] = FUN_001039d8(this, DAT_00300864[i], 0);
        panel->SetPriority(-2048);
    }
    for (int i = 0; i < 25; i++) {
        Find *find = FUN_001026b8(panels[DAT_00300960[i].panel], DAT_00300960[i].name);
        finds[i] = find;
        DAT_00300960[i].value = find->value;
    }
    main = finds[1]->element;
    main->Reset();
    main->SetPriority(-16);
    unke0 = false;
    model = 0;
    DAT_0034b354 = 0;
    if (DAT_003386c8) {
        model = FUN_0008d994(DAT_003386c8);
        if (model) {
            DAT_0034b354 = model;
            FUN_00103628(DAT_0034b354, 0);
            FUN_00110a78(DAT_0034b354, FUN_001fea10(18, 49, 1), 0);
        }
    }
    FUN_002a57ec(this, 0, 0);
}

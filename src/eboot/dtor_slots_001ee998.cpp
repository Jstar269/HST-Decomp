/* HSTMATCH module=EBOOT.BIN start=0x001ee998 end=0x001eed14 symbol=__dt__19MatchScene_001ee998Fv lang=c++ */
/* Ghidra pseudocode (hstgen.py tag fm10, wip draft) corrected by an AI agent; corrected by an AI agent (Claude Code, claude-opus-5-6): written as the destructor of a class with its two bases and its members, whose own destructors the compiler inlines; exact match verified; names and types await human review. */
/* Destructor of the match scene. After the body the members go in reverse order: the events, the three arrays, the
   three CSV tables, then the second and the first base. The vptr stores are written out like in csv_table_dtor_00065888.cpp. */
#pragma inline_depth(8)

#include "hst/slot_group.h"

struct Pane {
    char pad00[0x60];
    float x;                /* 0x60 */
    float y;                /* 0x64 */
};

struct PaneList {
    int unk00;
    Pane **panes;           /* 0x04 */
    char pad08[0x74 - 0x08];
    float scaleX;           /* 0x74 */
    float scaleY;           /* 0x78 */

    void ResetScale()
    {
        scaleX = 1.0f;
        scaleY = 1.0f;
    }
};

extern "C" {
extern char DAT_0030ebf4[];
extern char DAT_003094e0[];     /* vtable of the scene */
extern char DAT_003094fc[];     /* vtable of its second base */
extern char DAT_00309510[];     /* vtable of the second base by itself */
extern char DAT_003070bc[];     /* vtable of the CSV table */
extern unsigned char DAT_00341d93;
extern signed char DAT_00341d7d;
extern signed char DAT_00341d7e;
extern PaneList *DAT_003415ac;
void FUN_0001cb88(void *);
void FUN_001f2f08(void *);
void FUN_00219184(void *, int);
void FUN_00216bc4(void *, int);
void FUN_00194110(void);
void FUN_002ad74c(void);
}

/* The containers of the library are classes several levels deep, each level with a destructor of its own. */
struct C_00066338 { int w[4]; ~C_00066338(); };
struct TreeBase : C_00066338 {};
struct TreeHolder { TreeBase tree; };
struct TreeMap { TreeHolder impl; };
struct Map { TreeMap map; };

struct C_000649c0 {
    char *vptr;
    int rows[3];
    ~C_000649c0();
};

struct CsvTable : C_000649c0 {
    Map byKey;              /* 0x10 */
    Map byColumn;           /* 0x20 */
    ~CsvTable() { vptr = DAT_003070bc; }
};

struct C_00054554 { int w[3]; ~C_00054554(); };
struct EventStorage : C_00054554 {};
struct EventList { EventStorage list; };

struct Name_001ee87c { char text[0x14]; ~Name_001ee87c(); };
struct Marker_001ee8ec { char pad00[0xe4]; ~Marker_001ee8ec(); };

struct B_0001f0f0 {
    char *vptr;
    char pad04[0x3c - 4];
    ~B_0001f0f0();
};

struct StateBase {
    char *stateVptr;
    ~StateBase() { stateVptr = DAT_00309510; }
};

struct MatchScene_001ee998 : B_0001f0f0, StateBase {
    char pad0040[0x560 - 0x40];
    void *ring;                     /* 0x0560 */
    void *unk564;
    char pad0568[0x584 - 0x568];
    GroupChild *child;              /* 0x0584 */
    char pad0588[0x5f8 - 0x588];
    CsvTable rankParam;             /* 0x05f8 */
    char pad0628[0x1054 - 0x628];
    CsvTable ranked;                /* 0x1054 */
    char pad1084[0x10cc - 0x1084];
    CsvTable shopPoint;             /* 0x10cc */
    Marker_001ee8ec markers[2];     /* 0x10fc */
    char pad12c4[0x136c - 0x12c4];
    Name_001ee87c text[0x500];      /* 0x136c */
    Name_001ee87c name[0x80];       /* 0x776c */
    char pad816c[0x8178 - 0x816c];
    unsigned int unk8178;
    unsigned int unk817c;
    unsigned int unk8180;
    EventList events;               /* 0x8184 */

    bool BothSet() const
    {
        if (unk817c == 1 && unk8178 == 1)
            return true;
        return false;
    }
    ~MatchScene_001ee998();
};

MatchScene_001ee998::~MatchScene_001ee998()
{
    vptr = DAT_003094e0;
    stateVptr = DAT_003094fc;
    FUN_0001cb88(DAT_0030ebf4);
    FUN_001f2f08(this);
    if (child != 0) {
        delete child;
        child = 0;
    }
    if (unk564 != 0) {
        FUN_00219184(unk564, 1);
        unk564 = 0;
    }
    if (ring != 0) {
        FUN_00216bc4(ring, 1);
        ring = 0;
    }
    FUN_00194110();
    if (BothSet())
        DAT_00341d93 = 1;
    else
        DAT_00341d93 = 0;
    DAT_00341d7d = -1;
    DAT_00341d7e = -1;
    if (DAT_003415ac != 0) {
        DAT_003415ac->ResetScale();
        PaneList *list = DAT_003415ac;
        (*list->panes)->x = 240.0f;
        (*list->panes)->y = 136.0f;
    }
    FUN_002ad74c();
}

/* HSTMATCH module=hstp_trans_main.prx start=0x001fcd94 end=0x001fd110 symbol=__dt__19MatchScene_001fcd94Fv lang=c++ */
/* Clone of src/eboot/dtor_slots_001ee998.cpp (hstclone.py tag c071107): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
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
extern char DAT_003b7ebc[];
extern char DAT_003b27ac[];     /* vtable of the scene */
extern char DAT_003b27c8[];     /* vtable of its second base */
extern char DAT_003b27dc[];     /* vtable of the second base by itself */
extern char DAT_003b0388[];     /* vtable of the CSV table */
extern unsigned char DAT_003eb0cb;
extern signed char DAT_003eb0b5;
extern signed char DAT_003eb0b6;
extern PaneList *DAT_003ea8ec;
void FUN_0001c73c(void *);
void FUN_0020139c(void *);
void FUN_0022869c(void *, int);
void FUN_00225bc8(void *, int);
void FUN_001a0920(void);
void FUN_002bcf08(void);
}

/* The containers of the library are classes several levels deep, each level with a destructor of its own. */
struct C_0006778c { int w[4]; ~C_0006778c(); };
struct TreeBase : C_0006778c {};
struct TreeHolder { TreeBase tree; };
struct TreeMap { TreeHolder impl; };
struct Map { TreeMap map; };

struct C_00065884 {
    char *vptr;
    int rows[3];
    ~C_00065884();
};

struct CsvTable : C_00065884 {
    Map byKey;              /* 0x10 */
    Map byColumn;           /* 0x20 */
    ~CsvTable() { vptr = DAT_003b0388; }
};

struct C_000550a0 { int w[3]; ~C_000550a0(); };
struct EventStorage : C_000550a0 {};
struct EventList { EventStorage list; };

struct Name_001fcc78 { char text[0x14]; ~Name_001fcc78(); };
struct Marker_001fcce8 { char pad00[0xe4]; ~Marker_001fcce8(); };

struct B_0001ed28 {
    char *vptr;
    char pad04[0x3c - 4];
    ~B_0001ed28();
};

struct StateBase {
    char *stateVptr;
    ~StateBase() { stateVptr = DAT_003b27dc; }
};

struct MatchScene_001fcd94 : B_0001ed28, StateBase {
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
    Marker_001fcce8 markers[2];     /* 0x10fc */
    char pad12c4[0x136c - 0x12c4];
    Name_001fcc78 text[0x500];      /* 0x136c */
    Name_001fcc78 name[0x80];       /* 0x776c */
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
    ~MatchScene_001fcd94();
};

MatchScene_001fcd94::~MatchScene_001fcd94()
{
    vptr = DAT_003b27ac;
    stateVptr = DAT_003b27c8;
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0020139c(this);
    if (child != 0) {
        delete child;
        child = 0;
    }
    if (unk564 != 0) {
        FUN_0022869c(unk564, 1);
        unk564 = 0;
    }
    if (ring != 0) {
        FUN_00225bc8(ring, 1);
        ring = 0;
    }
    FUN_001a0920();
    if (BothSet())
        DAT_003eb0cb = 1;
    else
        DAT_003eb0cb = 0;
    DAT_003eb0b5 = -1;
    DAT_003eb0b6 = -1;
    if (DAT_003ea8ec != 0) {
        DAT_003ea8ec->ResetScale();
        PaneList *list = DAT_003ea8ec;
        (*list->panes)->x = 240.0f;
        (*list->panes)->y = 136.0f;
    }
    FUN_002bcf08();
}

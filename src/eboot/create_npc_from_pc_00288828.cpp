/* HSTMATCH module=EBOOT.BIN start=0x00288828 end=0x002889cc symbol=FUN_00288828 lang=c++ helpers=FUN_00286acc@0x00286acc-0x00286af8 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the character is a class with the script unit as a base, so the calls and the conversion need no offsets; the empty log stub FUN_00286acc is a same-file static helper placed by helpers=; exact match verified; names and types await human review. */
/* Makes the character of place `slot` unless there is one already, gives it the script of its place and starts it. */
#include "hst/game.h"

struct Npc;
struct ScriptUnit;
struct ScriptObject;

extern "C" {
extern QuestManager *DAT_0034a114;
extern char DAT_002feac8[];
extern char DAT_002feaa0[];
extern char DAT_002fea64[];
extern char DAT_002fe9c8[];
extern char DAT_002fea94[];
void *FUN_00000bcc(unsigned size);
char *FUN_00000a90(unsigned size);
Npc *FUN_001268d8(void *memory);
void FUN_001c6908(QuestManager *, int slot, ScriptUnit *);
void FUN_000143b0(char *out, const char *format, ...);
void FUN_0014c028(ScriptObject *, int flag);
ScriptObject *FUN_00155f34(int pack, const char *name);
int FUN_00014a40(const char *);
char *FUN_000149a8(char *to, const char *from);
int FUN_0014c274(ScriptObject *, const char *name);
void FUN_000943d0(Npc *, int);
void FUN_002869cc(ScriptUnit *, const char *name, int);
static void FUN_00286acc(...) { }
}

/* What runs the script of a character. */
struct ScriptUnit {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Start(int, int, int, int);
    ScriptObject *script;       /* 0x04 */
    char pad08[8];
    char *name;                 /* 0x10 */
    char pad14[0x30 - 0x14];

    void Release()
    {
        if (script != 0) {
            FUN_0014c028(script, 1);
            script = 0;
        }
    }
    void Run(const char *label) { FUN_002869cc(this, label, 0); }
};

struct NpcActor {
    char pad00[0xe0];
};

/* A character of the lobby made from one of the playable characters. */
struct Npc : NpcActor, ScriptUnit {
    int slot;                   /* 0x110 */
    int unk114;
    int unk118;
    int unk11c;
    char pad120[0x41c - 0x120];
};

extern "C" void FUN_00288828(int slot, int chara, int unk)
{
    char buf[256];

    if (DAT_0034a114->npc[slot] != 0) {
        FUN_00286acc(DAT_002feaa0, slot, chara);
        return;
    }
    FUN_00286acc(DAT_002feac8, slot, chara);
    Npc *npc = (Npc *)FUN_00000bcc(sizeof(Npc));
    if (npc != 0)
        npc = FUN_001268d8(npc);
    npc->slot = slot;
    npc->unk114 = unk;
    npc->unk118 = chara;
    npc->Start(2, chara, 0, 0);
    FUN_001c6908(DAT_0034a114, slot, npc);
    FUN_000143b0(buf, DAT_002fea64, DAT_0034a114->unkcc + 1, slot);
    npc->Release();
    npc->script = FUN_00155f34(DAT_0034a114->unk3c, buf);
    npc->name = FUN_00000a90(FUN_00014a40(buf) + 1);
    FUN_000149a8(npc->name, buf);
    if (npc->script != 0)
        npc->unk11c = FUN_0014c274(npc->script, DAT_002fe9c8);
    FUN_000943d0(npc, 5);
    npc->Run(DAT_002fea94);
}

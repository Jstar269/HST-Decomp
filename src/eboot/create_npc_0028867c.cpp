/* HSTMATCH module=EBOOT.BIN start=0x0028867c end=0x00288828 symbol=FUN_0028867c lang=c++ helpers=FUN_00286acc@0x00286acc-0x00286af8 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s8, Claude Opus 5.6); exact match verified; names and types await human review. */
struct ScriptData;
struct ScriptActor;

extern "C" void FUN_002869cc(ScriptActor *, const char *, int);

/* Script side of a lobby actor (second base, at +0xe0). */
struct ScriptActor {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void setup(int kind, int chara, int model, int arg);
    ScriptData *script;  /* 0xe4 */
    char pad08[8];
    char *scriptPath;    /* 0xf0 */
    char pad14[0x1c];
    int npcId;           /* 0x110 */
    int chara;           /* 0x114 */
    int model;           /* 0x118 */
    int patrolEntry;     /* 0x11c */

    void callEntry(const char *name, int arg) { FUN_002869cc(this, name, arg); }
};

struct ActorBody {
    virtual void b0();
    char pad04[0xdc];
};

struct Npc : ActorBody, ScriptActor {
    char pad120[0x420 - 0x120];
};

struct LobbyGame {
    char pad00[0x3c];
    int scriptPack;      /* 0x3c */
    char pad40[0x0c];
    ScriptActor **actors; /* 0x4c */
    char pad50[0x7c];
    int lobbyNo;         /* 0xcc */
};

extern "C" {
extern LobbyGame *DAT_0034a114;
extern char DAT_002fea1c[];
extern char DAT_002fea48[];
extern char DAT_002fea64[];
extern char DAT_002fe9c8[];
extern char DAT_002fea94[];
void *FUN_00000bcc(unsigned);
Npc *FUN_001268d8(void *);
void FUN_001c6908(LobbyGame *, int, ScriptActor *);
void FUN_000143b0(char *, const char *, ...);
void FUN_0014c028(ScriptData *, int);
ScriptData *FUN_00155f34(int, const char *);
int FUN_00014a40(const char *);
char *FUN_00000a90(unsigned);
void FUN_000149a8(char *, const char *);
int FUN_0014c274(ScriptData *, const char *);
void FUN_000943d0(Npc *, char);

static void FUN_00286acc(...)
{
}

/* Creates the lobby NPC `id` with its character and model numbers and loads its script. */
void FUN_0028867c(int id, int chara, int model)
{
    if (DAT_0034a114->actors[id] != 0) {
        FUN_00286acc(DAT_002fea1c, id, chara, model);
        return;
    }
    FUN_00286acc(DAT_002fea48, id, chara, model);

    Npc *npc = (Npc *)FUN_00000bcc(sizeof(Npc));
    if (npc != 0) {
        npc = FUN_001268d8(npc);
    }
    npc->npcId = id;
    npc->chara = chara;
    npc->model = model;
    npc->setup(1, chara, model, 0);
    FUN_001c6908(DAT_0034a114, id, npc);

    char path[256];
    FUN_000143b0(path, DAT_002fea64, DAT_0034a114->lobbyNo + 1, id);
    if (npc->script != 0) {
        FUN_0014c028(npc->script, 1);
        npc->script = 0;
    }
    npc->script = FUN_00155f34(DAT_0034a114->scriptPack, path);
    npc->scriptPath = FUN_00000a90(FUN_00014a40(path) + 1);
    FUN_000149a8(npc->scriptPath, path);
    if (npc->script != 0) {
        npc->patrolEntry = FUN_0014c274(npc->script, DAT_002fe9c8);
    }
    FUN_000943d0(npc, 5);
    npc->callEntry(DAT_002fea94, 0);
}
}

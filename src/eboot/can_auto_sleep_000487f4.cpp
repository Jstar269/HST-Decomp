/* HSTMATCH module=EBOOT.BIN start=0x000487f4 end=0x000489e0 symbol=FUN_000487f4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane fm11); exact match verified; names and types await human review. */
/* True when nothing runs that must not be interrupted: no task, news, loader or dialog is busy, the flow is on
   screen 776 and no fade is running. The name can_auto_sleep is a guess. */
#pragma inline_depth(8)
struct Task;
struct Loader {
    char pad000[1488];
    int busy;               /* 0x5d0 */
    bool IsIdle() const { return busy == 0; }
};
struct Flow {
    char pad00[128];
    int screen;             /* 0x80 */
    char pad84[4];
    signed char pad88 : 6;
    signed char fade : 2;   /* 0x88 */
};
extern "C" {
extern Flow *DAT_002cfc8c;
extern int DAT_00338ac4;
extern Task *DAT_003415d4;
extern bool DAT_00341771;
extern Task *DAT_0034a850;
extern Task *DAT_0034b328;
extern Loader *DAT_0034b350;
bool FUN_00190724(Task *task);
bool FUN_00296920(Task *task);
bool FUN_0029e0e0(Task *task);
}

extern "C" bool FUN_000487f4()
{
    return !(DAT_0034b328 && FUN_0029e0e0(DAT_0034b328))
        && (!DAT_0034a850 || FUN_00296920(DAT_0034a850))
        && (!DAT_0034b350 || DAT_0034b350->IsIdle())
        && DAT_00338ac4 == 0
        && !DAT_00341771
        && (!DAT_003415d4 || FUN_00190724(DAT_003415d4))
        && DAT_002cfc8c->screen == 776
        && !DAT_002cfc8c->fade;
}

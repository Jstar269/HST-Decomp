/* HSTMATCH module=hstp_trans_main.prx start=0x00048984 end=0x00048b70 symbol=FUN_00048984 lang=c++ */
/* Clone of src/eboot/can_auto_sleep_000487f4.cpp: addresses substituted; exact match verified; names and types await human review. */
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
extern Flow *DAT_003751d4;
extern int DAT_003e1e04;
extern Task *DAT_003ea914;
extern bool DAT_003eaab1;
extern Task *DAT_003f3b80;
extern Task *DAT_003f4668;
extern Loader *DAT_003f469c;
bool FUN_0019cf34(Task *task);
bool FUN_002a5bb0(Task *task);
bool FUN_002ad25c(Task *task);
}

extern "C" bool FUN_00048984()
{
    return !(DAT_003f4668 && FUN_002ad25c(DAT_003f4668))
        && (!DAT_003f3b80 || FUN_002a5bb0(DAT_003f3b80))
        && (!DAT_003f469c || DAT_003f469c->IsIdle())
        && DAT_003e1e04 == 0
        && !DAT_003eaab1
        && (!DAT_003ea914 || FUN_0019cf34(DAT_003ea914))
        && DAT_003751d4->screen == 776
        && !DAT_003751d4->fade;
}

/* HSTMATCH module=hstp_trans_main.prx start=0x002a2fe0 end=0x002a2ff0 symbol=FUN_002a2fe0 lang=c++ */
/* Reconstruction by an AI agent: port of thread_task_run_002919d4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/thread_task_run_002919d4.cpp. */
#pragma exceptions off
struct Runner;

/* A ThreadTask (hst/thread_task.h) as its thread sees it: the 12 bytes at 8 are the member function to run. */
struct ThreadStart {
    char pad00[4];
    Runner *runner;                 /* 0x04 */
    int (Runner::*entry)();         /* 0x08 */
};

/* First function of the threads that FUN_002a2efc and FUN_002a2ff0 create; its argument block is the task's address. */
extern "C" int FUN_002a2fe0(unsigned size, ThreadStart **argument)
{
    ThreadStart *task = *argument;
    return (task->runner->*task->entry)();
}

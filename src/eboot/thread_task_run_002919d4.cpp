/* HSTMATCH module=EBOOT.BIN start=0x002919d4 end=0x002919e4 symbol=FUN_002919d4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; matching idiom: #pragma exceptions off gives the plain jump at the end; names and types await human review. */
#pragma exceptions off
struct Runner;

/* A ThreadTask (hst/thread_task.h) as its thread sees it: the 12 bytes at 8 are the member function to run. */
struct ThreadStart {
    char pad00[4];
    Runner *runner;                 /* 0x04 */
    int (Runner::*entry)();         /* 0x08 */
};

/* First function of the threads that FUN_002918f0 and FUN_002919e4 create; its argument block is the task's address. */
extern "C" int FUN_002919d4(unsigned size, ThreadStart **argument)
{
    ThreadStart *task = *argument;
    return (task->runner->*task->entry)();
}

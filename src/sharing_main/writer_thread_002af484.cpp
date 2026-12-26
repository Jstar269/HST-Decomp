/* HSTMATCH module=hstp_trans_main.prx start=0x002af484 end=0x002af6b4 symbol=FUN_002af484 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s1, Sonnet 5.6); exact match verified; names and types await human review. */
struct Job_002af484 {
    char pad_00[8];
    char *data;
    int pending;
    int total;
    char pad_14[8];
    int offset;
    int result;
    unsigned char abort;
    unsigned char last;
};
extern "C" const char DAT_002dbe10[], DAT_002dbdc0[], DAT_002dbd74[], DAT_002dbd60[], DAT_002dbd54[], DAT_002dbd04[];
extern "C" const char DAT_002dbcf8[], DAT_002dbca8[], DAT_002dbc5c[], DAT_002dbc50[], DAT_002dbc44[], DAT_002dbbf4[];
extern "C" void FUN_002ad710(const char *, ...);
extern "C" int FUN_002a5ff0(unsigned);
extern "C" void FUN_002aea50(Job_002af484 *, int);
extern "C" int FUN_002a6418();
extern "C" int FUN_002a6288();
extern "C" int FUN_002a667c(const char *, long long, const void *, unsigned);
extern "C" void FUN_002c7628(int);
extern "C" int FUN_002c7750(int);
static inline void WriteBlocks(Job_002af484 *job)
{
    for (;;) {
        FUN_002aea50(job, 0x7fffffff);
        if (job->abort) {
            job->result = 0x80000006;
            if (job->offset > 0) {
                int r = FUN_002a6418();
                if (r < 0)
                    FUN_002ad710(DAT_002dbdc0, r);
            } else {
                int r = FUN_002a6288();
                if (r < 0)
                    FUN_002ad710(DAT_002dbd74, r);
            }
            return;
        }
        if (job->last) {
            FUN_002ad710(DAT_002dbd60);
            job->result = FUN_002a667c(DAT_002dbd54, job->offset, job->data, job->pending);
            if (job->result < 0) {
                int r = FUN_002a6418();
                if (r < 0)
                    FUN_002ad710(DAT_002dbd04, r);
                return;
            }
            job->offset = job->total;
            job->pending = 0;
            break;
        }
        if (job->pending < 0x40000) {
            FUN_002c7628(0x84d0);
            continue;
        }
        job->result = FUN_002a667c(DAT_002dbcf8, job->offset, job->data, 0x40000);
        if (job->result < 0) {
            int r = FUN_002a6418();
            if (r < 0)
                FUN_002ad710(DAT_002dbca8, r);
            return;
        }
        job->offset += 0x40000;
        job->pending = 0;
    }
    job->result = FUN_002a6288();
    if (job->result < 0)
        FUN_002ad710(DAT_002dbc5c, job->result);
}
extern "C" int FUN_002af484(unsigned size, Job_002af484 **args)
{
    Job_002af484 *job = *args;
    job->result = FUN_002a5ff0(size);
    if (job->result < 0) {
        FUN_002ad710(DAT_002dbe10, job->result);
    } else {
        WriteBlocks(job);
    }
    if (job->result >= 0)
        FUN_002ad710(DAT_002dbc50, job->result);
    else
        FUN_002ad710(DAT_002dbc44, job->result);
    int r = FUN_002c7750(0);
    if (r < 0)
        FUN_002ad710(DAT_002dbbf4, r);
    return 0;
}

/* HSTMATCH module=EBOOT.BIN start=0x002a0140 end=0x002a0370 symbol=FUN_002a0140 lang=c++ */
/* Reconstruction by an AI agent: port of writer_thread_002af484.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct WriterJob {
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
extern "C" const char DAT_002cbd70[], DAT_002cbd20[], DAT_002cbcd4[], DAT_002cbcc0[], DAT_002cbcb4[], DAT_002cbc64[];
extern "C" const char DAT_002cbc58[], DAT_002cbc08[], DAT_002cbbbc[], DAT_002cbbb0[], DAT_002cbba4[], DAT_002cbb54[];
extern "C" void FUN_0029e3cc(const char *, ...);
extern "C" int FUN_00296d60(unsigned);
extern "C" void FUN_0029f70c(WriterJob *, int);
extern "C" int FUN_00297188();
extern "C" int FUN_00296ff8();
extern "C" int FUN_002973ec(const char *, long long, const void *, unsigned);
extern "C" void FUN_002b7888(int);
extern "C" int FUN_002b79b0(int);
static inline void WriteBlocks(WriterJob *job)
{
    for (;;) {
        FUN_0029f70c(job, 0x7fffffff);
        if (job->abort) {
            job->result = 0x80000006;
            if (job->offset > 0) {
                int r = FUN_00297188();
                if (r < 0)
                    FUN_0029e3cc(DAT_002cbd20, r);
            } else {
                int r = FUN_00296ff8();
                if (r < 0)
                    FUN_0029e3cc(DAT_002cbcd4, r);
            }
            return;
        }
        if (job->last) {
            FUN_0029e3cc(DAT_002cbcc0);
            job->result = FUN_002973ec(DAT_002cbcb4, job->offset, job->data, job->pending);
            if (job->result < 0) {
                int r = FUN_00297188();
                if (r < 0)
                    FUN_0029e3cc(DAT_002cbc64, r);
                return;
            }
            job->offset = job->total;
            job->pending = 0;
            break;
        }
        if (job->pending < 0x40000) {
            FUN_002b7888(0x84d0);
            continue;
        }
        job->result = FUN_002973ec(DAT_002cbc58, job->offset, job->data, 0x40000);
        if (job->result < 0) {
            int r = FUN_00297188();
            if (r < 0)
                FUN_0029e3cc(DAT_002cbc08, r);
            return;
        }
        job->offset += 0x40000;
        job->pending = 0;
    }
    job->result = FUN_00296ff8();
    if (job->result < 0)
        FUN_0029e3cc(DAT_002cbbbc, job->result);
}
extern "C" int FUN_002a0140(unsigned size, WriterJob **args)
{
    WriterJob *job = *args;
    job->result = FUN_00296d60(size);
    if (job->result < 0) {
        FUN_0029e3cc(DAT_002cbd70, job->result);
    } else {
        WriteBlocks(job);
    }
    if (job->result >= 0)
        FUN_0029e3cc(DAT_002cbbb0, job->result);
    else
        FUN_0029e3cc(DAT_002cbba4, job->result);
    int r = FUN_002b79b0(0);
    if (r < 0)
        FUN_0029e3cc(DAT_002cbb54, r);
    return 0;
}

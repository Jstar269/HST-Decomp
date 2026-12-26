/* HSTMATCH module=EBOOT.BIN start=0x00295298 end=0x002954c8 symbol=FUN_00295298 lang=c++ */
/* Reconstruction by an AI agent: port of writer_thread_002af484.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
struct WriterJob {
    char pad_00[4];
    char *data;
    int pending;
    int total;
    char pad_14[8];
    int offset;
    int result;
    unsigned char abort;
    unsigned char last;
};
extern "C" const char DAT_002cb0a8[], DAT_002cb058[], DAT_002cb00c[], DAT_002caff8[], DAT_002cafec[], DAT_002caf9c[];
extern "C" const char DAT_002caf90[], DAT_002caf40[], DAT_002caef4[], DAT_002caee8[], DAT_002caedc[], DAT_002cae8c[];
extern "C" void FUN_00294684(const char *, ...);
extern "C" int FUN_00296d60(unsigned);
extern "C" void FUN_002954c8(WriterJob *, int);
extern "C" int FUN_00297188();
extern "C" int FUN_00296ff8();
extern "C" int FUN_002973ec(const char *, long long, const void *, unsigned);
extern "C" void FUN_002b7888(int);
extern "C" int FUN_002b79b0(int);
static inline void WriteBlocks(WriterJob *job)
{
    for (;;) {
        FUN_002954c8(job, 0x7fffffff);
        if (job->abort) {
            job->result = 0x80000006;
            if (job->offset > 0) {
                int r = FUN_00297188();
                if (r < 0)
                    FUN_00294684(DAT_002cb058, r);
            } else {
                int r = FUN_00296ff8();
                if (r < 0)
                    FUN_00294684(DAT_002cb00c, r);
            }
            return;
        }
        if (job->last) {
            FUN_00294684(DAT_002caff8);
            job->result = FUN_002973ec(DAT_002cafec, job->offset, job->data, job->pending);
            if (job->result < 0) {
                int r = FUN_00297188();
                if (r < 0)
                    FUN_00294684(DAT_002caf9c, r);
                return;
            }
            job->offset = job->total;
            job->pending = 0;
            break;
        }
        if (job->pending < 0x80000) {
            FUN_002b7888(0x84d0);
            continue;
        }
        job->result = FUN_002973ec(DAT_002caf90, job->offset, job->data, 0x80000);
        if (job->result < 0) {
            int r = FUN_00297188();
            if (r < 0)
                FUN_00294684(DAT_002caf40, r);
            return;
        }
        job->offset += 0x80000;
        job->pending = 0;
    }
    job->result = FUN_00296ff8();
    if (job->result < 0)
        FUN_00294684(DAT_002caef4, job->result);
}
extern "C" int FUN_00295298(unsigned size, WriterJob **args)
{
    WriterJob *job = *args;
    job->result = FUN_00296d60(size);
    if (job->result < 0) {
        FUN_00294684(DAT_002cb0a8, job->result);
    } else {
        WriteBlocks(job);
    }
    if (job->result >= 0)
        FUN_00294684(DAT_002caee8, job->result);
    else
        FUN_00294684(DAT_002caedc, job->result);
    int r = FUN_002b79b0(0);
    if (r < 0)
        FUN_00294684(DAT_002cae8c, r);
    return 0;
}

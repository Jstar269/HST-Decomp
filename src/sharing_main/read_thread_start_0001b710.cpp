/* HSTMATCH module=hstp_trans_main.prx start=0x0001b710 end=0x0001b928 symbol=FUN_0001b710 lang=c++ */
/* Clone of src/eboot/read_thread_start_0001bc6c.cpp: addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): kept volatile only where another thread writes, and named the writer; exact match verified; names and types await human review. */
/* Starts the disc read thread one step above the caller's priority; stops for good with a message when the system
   refuses. */
extern "C" {
extern volatile char DAT_003b7ea4; /* stop request; volatile: the read thread FUN_0001b5a8 polls it, another thread sets it (FUN_0001bc34) */
extern volatile int DAT_003b7ea0; /* id of the read thread; volatile: that thread (FUN_0001b6e0) clears it when it ends */
extern const char DAT_00374fd0[]; /* "ReadThread %s %d" */
extern const char DAT_00374fc4[]; /* "Binder.cpp" */
extern const char DAT_00374fe4[]; /* "unknown thid\n" */
extern const char DAT_00374ff4[]; /* "illegal thid\n" */
extern const char DAT_00375004[]; /* "illegal context\n" */
extern const char DAT_00375018[]; /* "not dormant\n" */
extern const char DAT_00375028[]; /* "unknown error %s %d\n" */
extern const char DAT_00375040[]; /* "no memory\n" */
extern const char DAT_0037504c[]; /* "illegal attr\n" */
extern const char DAT_0037505c[]; /* "illegal stack size\n" */
extern const char DAT_00375070[]; /* "illegal priority\n" */
extern const char DAT_00375084[]; /* "illegal entry\n" */
extern const char DAT_00375094[]; /* "spad inuse\n" */
int FUN_000143b0(char *to, const char *format, ...); /* sprintf */
void FUN_0001b6b4(const char *format, ...); /* empty debug print */
int FUN_0001b6e0(unsigned size, void *data); /* the read thread */
int FUN_002c76c0(const char *name, int (*entry)(unsigned, void *), int priority, int stack, unsigned attributes, void *option);
int FUN_002c7730(); /* priority of the calling thread */
int FUN_002c7678(int thread, unsigned size, void *data);
}

extern "C" void FUN_0001b710()
{
    char name[64];
    DAT_003b7ea4 = 0;
    FUN_000143b0(name, DAT_00374fd0, DAT_00374fc4, 213);
    DAT_003b7ea0 = FUN_002c76c0(name, FUN_0001b6e0, FUN_002c7730() - 1, 0x4000, 0, 0);
    if (DAT_003b7ea0 > 0) {
        int result = FUN_002c7678(DAT_003b7ea0, 0, 0);
        if (result != 0) {
            switch (result) {
            case 0x80020198:
                FUN_0001b6b4(DAT_00374fe4);
                break;
            case 0x80020197:
                FUN_0001b6b4(DAT_00374ff4);
                break;
            case 0x80020064:
                FUN_0001b6b4(DAT_00375004);
                break;
            case 0x800201a4:
                FUN_0001b6b4(DAT_00375018);
                break;
            default:
                FUN_0001b6b4(DAT_00375028, DAT_00374fc4, 240);
                break;
            }
            while (true) {
            }
        }
    } else {
        switch (DAT_003b7ea0) {
        case 0x80020190:
            FUN_0001b6b4(DAT_00375040);
            break;
        case 0x80020191:
            FUN_0001b6b4(DAT_0037504c);
            break;
        case 0x80020194:
            FUN_0001b6b4(DAT_0037505c);
            break;
        case 0x80020064:
            FUN_0001b6b4(DAT_00375004);
            break;
        case 0x80020193:
            FUN_0001b6b4(DAT_00375070);
            break;
        case 0x80020192:
            FUN_0001b6b4(DAT_00375084);
            break;
        case 0x800201b9:
            FUN_0001b6b4(DAT_00375094);
            break;
        default:
            FUN_0001b6b4(DAT_00375028, DAT_00374fc4, 272);
            break;
        }
        while (true) {
        }
    }
}

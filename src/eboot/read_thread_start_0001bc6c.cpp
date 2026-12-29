/* HSTMATCH module=EBOOT.BIN start=0x0001bc6c end=0x0001be84 symbol=FUN_0001bc6c lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6); corrected by an AI agent (Claude Code, claude-opus-5-6): kept volatile only where another thread writes, and named the writer; exact match verified; names and types await human review. */
/* Starts the disc read thread one step above the caller's priority; stops for good with a message when the system
   refuses. */
extern "C" {
extern volatile char DAT_0030ebd8; /* stop request; volatile: the read thread FUN_0001b944 polls it, another thread sets it (FUN_0001c104) */
extern volatile int DAT_0030ebd4; /* id of the read thread; volatile: that thread (FUN_0001bc3c) clears it when it ends */
extern const char DAT_002cfb28[]; /* "ReadThread %s %d" */
extern const char DAT_002cfb3c[]; /* "Binder.cpp" */
extern const char DAT_002cfb48[]; /* "unknown thid\n" */
extern const char DAT_002cfb58[]; /* "illegal thid\n" */
extern const char DAT_002cfb68[]; /* "illegal context\n" */
extern const char DAT_002cfb7c[]; /* "not dormant\n" */
extern const char DAT_002cfb8c[]; /* "unknown error %s %d\n" */
extern const char DAT_002cfba4[]; /* "no memory\n" */
extern const char DAT_002cfbb0[]; /* "illegal attr\n" */
extern const char DAT_002cfbc0[]; /* "illegal stack size\n" */
extern const char DAT_002cfbd4[]; /* "illegal priority\n" */
extern const char DAT_002cfbe8[]; /* "illegal entry\n" */
extern const char DAT_002cfbf8[]; /* "spad inuse\n" */
int FUN_000143b0(char *to, const char *format, ...); /* sprintf */
void FUN_0001b918(const char *format, ...); /* empty debug print */
int FUN_0001bc3c(unsigned size, void *data); /* the read thread */
int FUN_002b7920(const char *name, int (*entry)(unsigned, void *), int priority, int stack, unsigned attributes, void *option);
int FUN_002b7990(); /* priority of the calling thread */
int FUN_002b78d8(int thread, unsigned size, void *data);
}

extern "C" void FUN_0001bc6c()
{
    char name[64];
    DAT_0030ebd8 = 0;
    FUN_000143b0(name, DAT_002cfb28, DAT_002cfb3c, 213);
    DAT_0030ebd4 = FUN_002b7920(name, FUN_0001bc3c, FUN_002b7990() - 1, 0x4000, 0, 0);
    if (DAT_0030ebd4 > 0) {
        int result = FUN_002b78d8(DAT_0030ebd4, 0, 0);
        if (result != 0) {
            switch (result) {
            case 0x80020198:
                FUN_0001b918(DAT_002cfb48);
                break;
            case 0x80020197:
                FUN_0001b918(DAT_002cfb58);
                break;
            case 0x80020064:
                FUN_0001b918(DAT_002cfb68);
                break;
            case 0x800201a4:
                FUN_0001b918(DAT_002cfb7c);
                break;
            default:
                FUN_0001b918(DAT_002cfb8c, DAT_002cfb3c, 240);
                break;
            }
            while (true) {
            }
        }
    } else {
        switch (DAT_0030ebd4) {
        case 0x80020190:
            FUN_0001b918(DAT_002cfba4);
            break;
        case 0x80020191:
            FUN_0001b918(DAT_002cfbb0);
            break;
        case 0x80020194:
            FUN_0001b918(DAT_002cfbc0);
            break;
        case 0x80020064:
            FUN_0001b918(DAT_002cfb68);
            break;
        case 0x80020193:
            FUN_0001b918(DAT_002cfbd4);
            break;
        case 0x80020192:
            FUN_0001b918(DAT_002cfbe8);
            break;
        case 0x800201b9:
            FUN_0001b918(DAT_002cfbf8);
            break;
        default:
            FUN_0001b918(DAT_002cfb8c, DAT_002cfb3c, 272);
            break;
        }
        while (true) {
        }
    }
}

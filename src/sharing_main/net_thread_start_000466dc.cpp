/* HSTMATCH module=hstp_trans_main.prx start=0x000466dc end=0x000468f4 symbol=FUN_000466dc lang=c++ */
/* Reconstruction by an AI agent: port of net_thread_start_000465dc.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#define KERR_NO_MEMORY ((int)0x80020190)
#define KERR_ILLEGAL_ATTR ((int)0x80020191)
#define KERR_ILLEGAL_STACK_SIZE ((int)0x80020194)
#define KERR_ILLEGAL_CONTEXT ((int)0x80020064)
#define KERR_ILLEGAL_PRIORITY ((int)0x80020193)
#define KERR_ILLEGAL_ENTRY ((int)0x80020192)
#define KERR_SPAD_INUSE ((int)0x800201b9)
#define KERR_UNKNOWN_THID ((int)0x80020198)
#define KERR_ILLEGAL_THID ((int)0x80020197)
#define KERR_NOT_DORMANT ((int)0x800201a4)
#define MAIN_THREAD_PRIORITY 38
#define MAIN_THREAD_STACK_SIZE 0x40000
#define MAIN_THREAD_ATTR 0x4000

extern "C" {
extern int DAT_003ba320;
extern char **DAT_003ba324;
extern int DAT_003ba2cc;
extern char DAT_003f4670[];
extern char DAT_003f4684[];
extern const char DAT_00375a00[];
extern const char DAT_00375a18[];
extern const char DAT_00375a20[];
extern const char DAT_00375a2c[];
extern const char DAT_00375a3c[];
extern const char DAT_00375a50[];
extern const char DAT_00375a64[];
extern const char DAT_00375a78[];
extern const char DAT_00375a88[];
extern const char DAT_00375a94[];
extern const char DAT_00375aa4[];
extern const char DAT_00375ab4[];
extern const char DAT_00375ac4[];
void FUN_000029f0(void);
void FUN_000029e8(void);
char *FUN_000149a8(char *, const char *);
void *FUN_00011090(void *, const void *, int);
void FUN_00046664(const char *, ...);
int FUN_0004699c(int, void *);
int FUN_002c76c0(const char *, int (*)(int, void *), int, int, int, void *);
int FUN_002c7678(int, int, void *);
void FUN_002c7740(void);
}

/* Starts the main thread from the initial thread, copying server connection arguments when provided, creating and starting the thread, then sleeping; prints the reason when creation or start fails. */
extern "C" int FUN_000466dc(int argc, char **argv)
{
    FUN_000029f0();
    DAT_003ba320 = argc;
    DAT_003ba324 = argv;
    if (argc >= 3) {
        FUN_000149a8(DAT_003f4670, argv[1]);
        FUN_00046664(DAT_00375a00, DAT_003f4670);
        FUN_00011090(DAT_003f4684, argv[2], 8);
    }
    int id = FUN_002c76c0(DAT_00375a18, FUN_0004699c, MAIN_THREAD_PRIORITY, MAIN_THREAD_STACK_SIZE, MAIN_THREAD_ATTR, 0);
    DAT_003ba2cc = id;
    if (id == KERR_NO_MEMORY)
        FUN_00046664(DAT_00375a20);
    else if (id == KERR_ILLEGAL_ATTR)
        FUN_00046664(DAT_00375a2c);
    else if (id == KERR_ILLEGAL_STACK_SIZE)
        FUN_00046664(DAT_00375a3c);
    else if (id == KERR_ILLEGAL_CONTEXT)
        FUN_00046664(DAT_00375a50);
    else if (id == KERR_ILLEGAL_PRIORITY)
        FUN_00046664(DAT_00375a64);
    else if (id == KERR_ILLEGAL_ENTRY)
        FUN_00046664(DAT_00375a78);
    else if (id == KERR_SPAD_INUSE)
        FUN_00046664(DAT_00375a88);
    else {
        int s = FUN_002c7678(id, 0, 0);
        if (s == KERR_UNKNOWN_THID)
            FUN_00046664(DAT_00375a94);
        else if (s == KERR_ILLEGAL_THID)
            FUN_00046664(DAT_00375aa4);
        else if (s == KERR_ILLEGAL_CONTEXT)
            FUN_00046664(DAT_00375a50);
        else if (s == KERR_NOT_DORMANT)
            FUN_00046664(DAT_00375ab4);
        else {
            FUN_00046664(DAT_00375ac4);
            FUN_002c7740();
        }
    }
    FUN_000029e8();
    return 0;
}

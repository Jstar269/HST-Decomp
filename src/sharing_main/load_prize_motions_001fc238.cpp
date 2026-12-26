/* HSTMATCH module=hstp_trans_main.prx start=0x001fc238 end=0x001fc4c0 symbol=FUN_001fc238 lang=c++ */
/* Clone of src/eboot/load_prize_motions_001ede70.cpp (hstclone.py tag c1222k0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct VC;
struct Rec { void *a, *b; VC *c; };
struct X { Rec arr[20]; };
struct Context { char pad[0xa8]; void *mgr; };
extern "C" {
    extern char DAT_003eaad8[], DAT_003b7ebc[], DAT_00396680[], DAT_003966a4[], DAT_003966ac[], DAT_003966b4[], DAT_003966d0[];
    extern const char *const DAT_002d929c[];
    extern Context *DAT_003e19f0;
    void FUN_001fc4c0(X *);
    unsigned char FUN_001c192c(void *);
    void FUN_0001c5f4(void *, const char *, ...);
    int FUN_000143b0(char *, const char *, ...);
    void *FUN_00000bcc(unsigned);
    void *FUN_000569a4(void *, char *, int);
    void *FUN_0005e454(void *, char *, int, const char *, int, int, int, int);
    VC *FUN_00049194(void *, int);
    void FUN_000492ac(void *, int, char *);
    void FUN_001c3400(void *, int, int, int);
    void FUN_0001c73c(void *);
}
inline void loadCamera(Rec &r, char *path, const char *format, int id)
{
    FUN_000143b0(path, format, id, id, DAT_003966d0);
    void *mem = FUN_00000bcc(496);
    VC *camera = static_cast<VC *>(mem);
    if (camera)
        camera = FUN_00049194(camera, 1);
    r.c = camera;
    FUN_000492ac(r.c, 0, path);
}
extern "C" void FUN_001fc238(X *p, int slot, int id, int mode)
{
    FUN_001fc4c0(p);
    int flag = FUN_001c192c(DAT_003eaad8);
    FUN_0001c5f4(DAT_003b7ebc, DAT_00396680, id);
    void *mgr = DAT_003e19f0->mgr;
    char path[256];
    for (int i = 0; i < 10; ++i) {
        FUN_000143b0(path, DAT_002d929c[i], id, id, DAT_003966a4);
        void *mem = FUN_00000bcc(16);
        if (mem)
            mem = FUN_000569a4(mem, path, 0);
        Rec &r = p->arr[i];
        r.a = mem;
        FUN_000143b0(path, DAT_002d929c[i], id, id, DAT_003966ac);
        mem = FUN_00000bcc(20);
        if (mem)
            mem = FUN_0005e454(mem, path, mode, DAT_003966b4, 0, 0, 0, 0);
        r.b = mem;
        loadCamera(r, path, DAT_002d929c[i], id);
    }
    FUN_001c3400(mgr, slot, id, flag);
    FUN_0001c73c(DAT_003b7ebc);
    FUN_0001c5f4(DAT_003b7ebc, DAT_00396680, 99);
    for (int i = 0; i < 10; ++i) {
        switch (i) {
            case 2:
            case 3:
            case 4:
                loadCamera(p->arr[i + 10], path, DAT_002d929c[i], 99);
                break;
        }
    }
    FUN_0001c73c(DAT_003b7ebc);
}

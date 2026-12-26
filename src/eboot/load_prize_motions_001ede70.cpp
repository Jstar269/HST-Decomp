/* HSTMATCH module=EBOOT.BIN start=0x001ede70 end=0x001ee0f8 symbol=FUN_001ede70 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
struct VC;
struct Rec { void *a, *b; VC *c; };
struct X { Rec arr[20]; };
struct Context { char pad[0xa8]; void *mgr; };
extern "C" {
    extern char DAT_0034179c[], DAT_0030ebf4[], DAT_002ee6f4[], DAT_002ee718[], DAT_002ee720[], DAT_002ee728[], DAT_002ee744[];
    extern const char *const DAT_002c8e04[];
    extern Context *DAT_003386b0;
    void FUN_001ee0f8(X *);
    unsigned char FUN_001b3544(void *);
    void FUN_0001ca58(void *, const char *, ...);
    int FUN_000143b0(char *, const char *, ...);
    void *FUN_00000bcc(unsigned);
    void *FUN_00055df8(void *, char *, int);
    void *FUN_0005d638(void *, char *, int, const char *, int, int, int, int);
    VC *FUN_000492e4(void *, int);
    void FUN_000493fc(void *, int, char *);
    void FUN_001b574c(void *, int, int, int);
    void FUN_0001cb88(void *);
}
inline void loadCamera(Rec &r, char *path, const char *format, int id)
{
    FUN_000143b0(path, format, id, id, DAT_002ee744);
    void *mem = FUN_00000bcc(496);
    VC *camera = static_cast<VC *>(mem);
    if (camera)
        camera = FUN_000492e4(camera, 1);
    r.c = camera;
    FUN_000493fc(r.c, 0, path);
}
extern "C" void FUN_001ede70(X *p, int slot, int id, int mode)
{
    FUN_001ee0f8(p);
    int flag = FUN_001b3544(DAT_0034179c);
    FUN_0001ca58(DAT_0030ebf4, DAT_002ee6f4, id);
    void *mgr = DAT_003386b0->mgr;
    char path[256];
    for (int i = 0; i < 10; ++i) {
        FUN_000143b0(path, DAT_002c8e04[i], id, id, DAT_002ee718);
        void *mem = FUN_00000bcc(16);
        if (mem)
            mem = FUN_00055df8(mem, path, 0);
        Rec &r = p->arr[i];
        r.a = mem;
        FUN_000143b0(path, DAT_002c8e04[i], id, id, DAT_002ee720);
        mem = FUN_00000bcc(20);
        if (mem)
            mem = FUN_0005d638(mem, path, mode, DAT_002ee728, 0, 0, 0, 0);
        r.b = mem;
        loadCamera(r, path, DAT_002c8e04[i], id);
    }
    FUN_001b574c(mgr, slot, id, flag);
    FUN_0001cb88(DAT_0030ebf4);
    FUN_0001ca58(DAT_0030ebf4, DAT_002ee6f4, 99);
    for (int i = 0; i < 10; ++i) {
        switch (i) {
            case 2:
            case 3:
            case 4:
                loadCamera(p->arr[i + 10], path, DAT_002c8e04[i], 99);
                break;
        }
    }
    FUN_0001cb88(DAT_0030ebf4);
}

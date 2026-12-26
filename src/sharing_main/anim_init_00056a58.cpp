/* HSTMATCH module=hstp_trans_main.prx start=0x00056a58 end=0x00056c80 symbol=FUN_00056a58 lang=c++ */
/* Reconstruction by an AI agent: port of anim_init_00055eac.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: goto to the shared error path. */
extern "C" {
extern char DAT_00376b40[];
extern char DAT_00376b4c[];
extern char DAT_003ba4b0[];
extern const char DAT_00376b50[];
extern const char DAT_00376b7c[];
void FUN_00056c80(const char *, ...);
}

struct Frame
{
    char data[0x40];
};

struct Clip
{
    int handle;
    int count;
    float span;
    Frame *frames;
};

extern "C" void FUN_00056cb4(Clip *self);
extern "C" void *FUN_00056cac(void *element, int arg);
extern "C" int FUN_0004cd8c(void *src, int a1, int a2, int a3);
extern "C" void FUN_00048fb8();
extern "C" int FUN_0002ff94(int handle);
extern "C" void FUN_00049020();
extern "C" void FUN_0004f864(char *msg, int code, char *file, int line, char *fn);
extern "C" int FUN_000301d4(int handle);
extern "C" float FUN_00030ffc(int handle);
extern "C" void *FUN_00000a90(int size);
extern "C" Frame *FUN_000008d8(void *mem, void *(*init)(void *, int), int a2, int size, int count);
extern "C" void FUN_00030970(float time, int handle, void *buf, int flags);
extern "C" void FUN_00031158(void *buf, Frame *dst, short *idx);

extern "C" int FUN_00056a58(Clip *self, void *src, int play)
{
    short idx[514];
    unsigned char buf[24588];
    int i;
    int j;
    int n;
    void *mem;
    float f;

    FUN_00056cb4(self);
    self->handle = FUN_0004cd8c(src, 0, 0x10, 1);
    if (self->handle != 0) {
        FUN_00048fb8();
        i = FUN_0002ff94(self->handle);
        FUN_00049020();
        if (i != 0) {
            FUN_0004f864(DAT_003ba4b0, i, DAT_00376b40, 0x40, DAT_00376b4c);
            goto fail;
        }
        {
            self->count = FUN_000301d4(self->handle);
            f = FUN_00030ffc(self->handle);
            self->span = f * 30.0f;
            self->span = (float)(int)(self->span + 0.5f);
            if (play != 0) {
                n = self->count * ((int)self->span + 1);
                mem = FUN_00000a90(n * 0x40 + 0x10);
                self->frames = FUN_000008d8(mem, FUN_00056cac, 0, 0x40, n);
                if (!(self->handle != 0 && self->count <= 512)) {
                    FUN_00056c80(DAT_00376b50, DAT_00376b7c, DAT_00376b40, 81);
                    for (;;) {}
                }
                idx[0] = (short)self->count;
                for (j = 0; j < self->count; j++)
                    idx[j + 1] = (short)j;
                for (i = 0; i <= (int)self->span; i++) {
                    FUN_00030970((float)i * 0.033333335f, self->handle, buf, 0x222);
                    FUN_00031158(buf, &self->frames[i * self->count], idx);
                }
            }
        }
        return 1;
    }
    fail:
    FUN_00056cb4(self);
    return 0;
}

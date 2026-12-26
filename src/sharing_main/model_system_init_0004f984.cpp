/* HSTMATCH module=hstp_trans_main.prx start=0x0004f984 end=0x0004fbfc symbol=FUN_0004f984 lang=c++ */
/* Clone of src/eboot/model_system_init_0004f130.cpp: addresses substituted, assertions of this module added by an AI agent; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane dsn2); exact match verified; names and types await human review. */
/* Sets up the 3D library: checks the structure sizes, starts the renderer, allocates the display lists inside one
   16 MB segment and puts one free block over the video memory. */
#pragma inline_depth(8)
struct Block;
extern "C" Block *DAT_003d4574; /* first block of the heap in video memory */
extern "C" int FUN_0004efe0(const char *format, ...);
extern "C" {
extern const char DAT_0037638c[], DAT_003763c8[]; /* the message and the file of an assertion */
extern const char DAT_00376460[];
}
#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_0004efe0(DAT_0037638c, text, DAT_003763c8, line); for (;;) {} }

struct Block {
    Block *previous; /* 0x00 */
    Block *next;     /* 0x04 */
    bool free;       /* 0x08 */
    unsigned start;  /* 0x0c */
    unsigned end;    /* 0x10 */
    Block(unsigned from, unsigned to) : previous(0), next(0)
    {
        if (previous) {
            previous->next = this;
            previous->end = from;
        } else {
            DAT_003d4574 = this;
        }
        if (next) {
            next->previous = this;
            next->start = to;
        }
        free = true;
        start = from;
        end = to;
    }
};
struct ModelSystem {
    char pad0[0x200];
    void *list; /* 0x200 */
    char pad204[0x1a0a8 - 0x204];
    struct {
        char pad0[8];
        unsigned capacity; /* 0x1a0b0 */
    } models; /* 0x1a0a8 */
};
struct Sizes {
    int size[1];
};
extern "C" {
extern Sizes DAT_00376388;         /* sizes of the structures this code was built for */
extern const char DAT_003763c8[];  /* "i3d.cpp" */
extern const char DAT_0037670c[];
extern const char DAT_003767e4[];  /* "I3dRenderInit failed.\n" */
extern const char DAT_003767fc[];
extern char DAT_003ba4b0[];
extern unsigned DAT_003d4578;      /* its start */
extern unsigned DAT_003d457c;      /* its end */
extern int DAT_003d4580;           /* its alignment */
void *FUN_00000bcc(unsigned size); /* operator new */
void *FUN_00010184(unsigned alignment, unsigned size); /* memalign */
void FUN_000104e0(void *memory);   /* free */
void FUN_00022fc8(int slot, void (*release)(void *));
void FUN_00025cbc(const char *format, ...);
int FUN_00039840(int index);
int FUN_00039860();
int FUN_00039e14(ModelSystem *self, void *list, unsigned size, int buffers);
void FUN_0004f404(void *memory);
int FUN_0004efe0(const char *format, ...); /* empty debug print */
void FUN_0004f864(char *log, int code, const char *file, int line, const char *text);
void FUN_000516ec(void *self, unsigned count);
unsigned FUN_002c77c8(); /* size of the video memory */
unsigned FUN_002c77f0(); /* its address */
}
inline void *operator new(unsigned size) { return FUN_00000bcc(size); }

extern "C" void FUN_0004f984(ModelSystem *self, unsigned list_size, unsigned reserved)
{
    Sizes sizes = DAT_00376388;
    for (unsigned i = 0; i < 1; i++) {
        if (sizes.size[i] != FUN_00039840(i)) {
            FUN_00025cbc(DAT_0037670c);
            while (true) {
            }
        }
    }
    if (FUN_00039860() != 0)
        FUN_0004f864(DAT_003ba4b0, FUN_0004efe0(DAT_003767e4), DAT_003763c8, 1091, DAT_003767fc);
    self->list = FUN_00010184(16, list_size);
    void *list = self->list;
    if (((unsigned)list & 0xff000000) != (((unsigned)list + list_size) & 0xff000000)) {
        self->list = FUN_00010184(16, list_size);
        FUN_000104e0(list);
    }
    int code = FUN_00039e14(self, self->list, list_size, 2);
    if (code != 0)
        FUN_0004f864(DAT_003ba4b0, code, DAT_003763c8, 1110, DAT_003767fc);
    if (self->models.capacity < 256)
        FUN_000516ec(&self->models, 256);
    ASSERT(DAT_003d4574 == 0, DAT_00376460, 656);
    DAT_003d4574 = 0;
    DAT_003d4578 = FUN_002c77f0() + reserved;
    DAT_003d457c = DAT_003d4578 + (FUN_002c77c8() - reserved);
    DAT_003d4580 = 64;
    FUN_00022fc8(0, FUN_0004f404);
    new Block(DAT_003d4578, DAT_003d457c);
}

/* HSTMATCH module=EBOOT.BIN start=0x0004f130 end=0x0004f374 symbol=FUN_0004f130 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane dsn2); exact match verified; names and types await human review. */
/* Sets up the 3D library: checks the structure sizes, starts the renderer, allocates the display lists inside one
   16 MB segment and puts one free block over the video memory. */
#pragma inline_depth(8)
struct Block;
extern "C" Block *DAT_0032b234; /* first block of the heap in video memory */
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
            DAT_0032b234 = this;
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
extern Sizes DAT_002d0a68;         /* sizes of the structures this code was built for */
extern const char DAT_002d0a6c[];  /* "i3d.cpp" */
extern const char DAT_002d0c50[];
extern const char DAT_002d0d28[];  /* "I3dRenderInit failed.\n" */
extern const char DAT_002d0d40[];
extern char DAT_00311170[];
extern unsigned DAT_0032b238;      /* its start */
extern unsigned DAT_0032b23c;      /* its end */
extern int DAT_0032b240;           /* its alignment */
void *FUN_00000bcc(unsigned size); /* operator new */
void *FUN_00010184(unsigned alignment, unsigned size); /* memalign */
void FUN_000104e0(void *memory);   /* free */
void FUN_00022fa0(int slot, void (*release)(void *));
void FUN_00025c94(const char *format, ...);
int FUN_00039818(int index);
int FUN_00039838();
int FUN_00039dec(ModelSystem *self, void *list, unsigned size, int buffers);
void FUN_0004ecbc(void *memory);
int FUN_0004ea98(const char *format, ...); /* empty debug print */
void FUN_0004f010(char *log, int code, const char *file, int line, const char *text);
void FUN_00050dd8(void *self, unsigned count);
unsigned FUN_002b7a28(); /* size of the video memory */
unsigned FUN_002b7a50(); /* its address */
}
inline void *operator new(unsigned size) { return FUN_00000bcc(size); }

extern "C" void FUN_0004f130(ModelSystem *self, unsigned list_size, unsigned reserved)
{
    Sizes sizes = DAT_002d0a68;
    for (unsigned i = 0; i < 1; i++) {
        if (sizes.size[i] != FUN_00039818(i)) {
            FUN_00025c94(DAT_002d0c50);
            while (true) {
            }
        }
    }
    if (FUN_00039838() != 0)
        FUN_0004f010(DAT_00311170, FUN_0004ea98(DAT_002d0d28), DAT_002d0a6c, 1091, DAT_002d0d40);
    self->list = FUN_00010184(16, list_size);
    void *list = self->list;
    if (((unsigned)list & 0xff000000) != (((unsigned)list + list_size) & 0xff000000)) {
        self->list = FUN_00010184(16, list_size);
        FUN_000104e0(list);
    }
    int code = FUN_00039dec(self, self->list, list_size, 2);
    if (code != 0)
        FUN_0004f010(DAT_00311170, code, DAT_002d0a6c, 1110, DAT_002d0d40);
    if (self->models.capacity < 256)
        FUN_00050dd8(&self->models, 256);
    DAT_0032b234 = 0;
    DAT_0032b238 = FUN_002b7a50() + reserved;
    DAT_0032b23c = DAT_0032b238 + (FUN_002b7a28() - reserved);
    DAT_0032b240 = 64;
    FUN_00022fa0(0, FUN_0004ecbc);
    new Block(DAT_0032b238, DAT_0032b23c);
}

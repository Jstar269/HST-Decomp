/* HSTMATCH module=hstp_trans_main.prx start=0x0004cd8c end=0x0004cee8 symbol=FUN_0004cd8c lang=c++ */
/* Clone of src/eboot/load_file_0004cad0.cpp: addresses substituted, assertions of this module added by an AI agent; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lane dsn8); exact match verified; names and types await human review. */
/* Loads a whole file into a new block. A texture file (.i3r) gets a second block when the first one crosses a 16
   MB border. Returns 0 on any error. */
#pragma inline_depth(8)
typedef unsigned char u8;
extern "C" {
extern const char DAT_00376200[]; /* ".i3r" */
u8 *FUN_00010184(int alignment, unsigned size); /* aligned allocation */
void FUN_000104e0(void *block); /* free */
void FUN_0004cd60(const char *format, ...); /* debug print, empty in this build */
extern const char DAT_00376208[]; /* message for a file that cannot be read */
const char *FUN_00014d64(const char *text, const char *part); /* strstr */
int FUN_0004cfac(const char *name, int mode, int flags); /* open */
void FUN_0004d2c4(int file); /* close */
int FUN_0004d31c(int file, void *to, int size); /* read */
int FUN_0004d3fc(int file); /* size */
}
static inline bool GetSize(int file, int &size)
{
    size = FUN_0004d3fc(file);
    return size >= 0;
}
static inline bool SamePage(const u8 *a, const u8 *b)
{
    return ((unsigned)a & 0xff000000) == ((unsigned)b & 0xff000000);
}
static inline u8 *Allocate(const char *name, int alignment, int size)
{
    unsigned rounded = (size + (alignment - 1)) & -alignment;
    u8 *buffer = FUN_00010184(alignment, rounded);
    if (FUN_00014d64(name, DAT_00376200) && !SamePage(buffer, buffer + size)) {
        u8 *old = buffer;
        buffer = FUN_00010184(alignment, rounded);
        FUN_000104e0(old);
    }
    return buffer;
}

extern "C" void *FUN_0004cd8c(const char *name, int *size_out, int alignment, int flags)
{
    u8 *buffer = 0;
    int file;
    int size = 0;
    file = FUN_0004cfac(name, 1, flags);
    if (file < 0 || !GetSize(file, size) || (buffer = Allocate(name, alignment, size)) == 0
        || FUN_0004d31c(file, buffer, size) != size) {
        FUN_0004cd60(DAT_00376208, name);
        FUN_000104e0(buffer);
        buffer = 0;
    }
    if (file >= 0)
        FUN_0004d2c4(file);
    if (size_out)
        *size_out = size;
    return buffer;
}

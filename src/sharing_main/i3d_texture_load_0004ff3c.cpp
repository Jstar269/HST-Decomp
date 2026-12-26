/* HSTMATCH module=hstp_trans_main.prx start=0x0004ff3c end=0x0005043c symbol=FUN_0004ff3c lang=c++ */
/* Reconstruction by an AI agent: port of i3d_texture_load_0004f6b4.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* i3d.cpp (per the Sharing twin's assert strings): get a texture by name. One that is loaded gets another reference;
   otherwise a TIM2 file, from memory or from <dir><name>.gim, goes into a free slot. Returns the slot, -1 when the
   file cannot be read. */
typedef unsigned char u8;
typedef unsigned short u16;

struct Tim2File {
    char fileId[4];
    u8 formatVersion;
    u8 formatId;
    u16 pictures;                       /* 0x06 */
};

struct Tim2Picture {
    unsigned totalSize;                 /* 0x00 */
    /* ... */
};

struct Picture {
    char pad0[0x8f];
    u8 unk8f;                           /* 0x8f */
    u8 unk90;                           /* 0x90 */
    u8 unk91;                           /* 0x91 */
    char pad92[0x98 - 0x92];
    float unk98;                        /* 0x98 */
    char pad9c[0xa0 - 0x9c];
};

enum { TEXTURE_MAX = 576 };

struct TexArray {
    char pad0[0x1fc];
    bool checkMode;                     /* 0x1fc tell about textures that are not in fast mode */
    char pad1fd[0x204 - 0x1fd];
    struct Entry {
        char *name;
        Picture *picture;
        int unk8;
        int unkc;
    } entries[TEXTURE_MAX];
    Picture pictures[TEXTURE_MAX];
    char names[TEXTURE_MAX][6];
    short refCnt[TEXTURE_MAX];
    int count;
    u8 unk1a008;
    bool unk1a009;                      /* pictures loaded with `flag` get their unk8f set */
};

extern "C" {
extern void *(*DAT_003ba49c)(unsigned);     /* the allocator of the picture data */
extern int DAT_003d4580;                    /* the tag of new memory blocks */
extern const char DAT_00376894[];           /* "%s%s.gim" */
extern const char DAT_003768a0[];           /* "%s%s.tm2" */
extern const char DAT_003768ac[];           /* "file \"%s\", line %d\n" */
extern const char DAT_003763c8[];           /* "i3d.cpp" */
extern const char DAT_003768cc[];           /* "I3dPicture__Construct %d\n" */
extern const char DAT_00376908[];           /* "/attr/" */
extern const char DAT_00376910[];           /* "'%s'\n is not fast mode." */
extern const char DAT_003768e8[];           /* "I3dPicture__SetupFromTim2 %d\n" */
void FUN_00048fb8();                        /* lock */
void FUN_00049020();                        /* unlock */
int FUN_00014934(const char *, const char *);                       /* strcmp */
int FUN_000143b0(char *, const char *, ...);                        /* sprintf */
unsigned FUN_00014a40(const char *);                                /* strlen */
char *FUN_000149a8(char *, const char *);                           /* strcpy */
void FUN_0004efe0(const char *, ...);                               /* printf */
void *FUN_0004cd8c(const char *path, int *size, int align, int);    /* read a file */
int FUN_00060adc(const void *);                                 /* a TIM2 file? */
Tim2Picture *FUN_00060bc0(void *, int);                         /* a picture of the file */
int FUN_00033bf8(Picture *);                                        /* I3dPicture__Construct */
int FUN_00033a24(Picture *, void *, int size, int);             /* I3dPicture__SetupFromTim2 */
void *FUN_0004f00c(void *file, int mxl, int *size);                  /* mipmap registers for trilinear filtering */
int FUN_00050a84(TexArray *, int texId);                            /* pixel order, 0 = normal */
char *FUN_00014d64(const char *, const char *);                     /* strstr */
void FUN_001104b0(const char *message, int);
void FUN_00022fc8(void *(*alloc)(unsigned), void (*release)(void *));
void *FUN_0004f3f8(unsigned);
void FUN_0004f404(void *);
void FUN_000104e0(void *);                                          /* free */
void *FUN_00000a90(unsigned);                                       /* new[] */
}

extern "C" {
extern const char DAT_0037638c[]; /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003763c8[]; /* source file name */
extern const char DAT_00376878[]; /* "texArray.refCnt[texID] > 0" */
extern const char DAT_003768c0[]; /* "fileSize" */
void FUN_0004efe0(const char *format, ...);
}
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_0004efe0(DAT_0037638c, text, DAT_003763c8, line); for (;;) {} } } while (0)
#define HST_FATAL(line) do { FUN_0004efe0(DAT_003768ac, DAT_003763c8, line); for (;;) {} } while (0)

static inline int GetTim2Size(void *file)
{
    int size = 0;
    if (FUN_00060adc(file) == 1) {
        size += 16;
        for (int i = 0; i < ((Tim2File *)file)->pictures; i++)
            size += FUN_00060bc0(file, i)->totalSize;
    }
    return size;
}

extern "C" int FUN_0004ff3c(TexArray *self, const char *name, const char *dir, int mxl, void *image, bool temporary,
                            int tag, bool flag)
{
    FUN_00048fb8();
    int texId;
    int count = self->count;
    bool found = false;
    for (texId = 0; texId < TEXTURE_MAX && count > 0; texId++) {
        if (self->refCnt[texId] != 0) {
            count--;
            if (FUN_00014934(self->entries[texId].name, name) == 0) {
                self->refCnt[texId]++;
                HST_ASSERT(self->refCnt[texId] > 0, DAT_00376878, 1281);
                found = true;
                break;
            }
        }
    }
    FUN_00049020();
    char path[256];
    char tm2Path[256];
    FUN_000143b0(path, DAT_00376894, dir, name);
    FUN_000143b0(tm2Path, DAT_003768a0, dir, name);
    if (found)
        return texId;

    FUN_00048fb8();
    for (texId = 0; texId < TEXTURE_MAX; texId++) {
        if (self->refCnt[texId] == 0)
            break;
    }
    if (texId == TEXTURE_MAX)
        HST_FATAL(1331);
    Picture *picture = &self->pictures[texId];
    TexArray::Entry *entry = &self->entries[texId];
    bool fromMemory = false;
    FUN_00049020();
    int fileSize = 0;
    if (image != 0)
        fromMemory = true;
    else
        image = FUN_0004cd8c(path, &fileSize, 16, 1);
    if (image == 0)
        return -1;

    FUN_00048fb8();
    if (fromMemory) {
        image = FUN_0004f00c(image, mxl, &fileSize);
        fileSize = GetTim2Size(image);
        HST_ASSERT(fileSize, DAT_003768c0, 1374);
    }
    int error = FUN_00033bf8(picture);
    if (error != 0)
        FUN_0004efe0(DAT_003768cc, error);
    if (temporary)
        FUN_00022fc8(FUN_0004f3f8, FUN_0004f404);
    else
        FUN_00022fc8(DAT_003ba49c, FUN_0004f404);
    DAT_003d4580 = tag;
    error = FUN_00033a24(picture, image, fileSize, 0);
    DAT_003d4580 = 64;
    if (image != 0)
        FUN_000104e0(image);
    picture->unk98 = -1.0f;
    picture->unk91 = 1;
    picture->unk90 = 7;
    if (self->unk1a009 && flag)
        picture->unk8f = 1;
    if (error != 0) {
        FUN_0004efe0(DAT_003768e8, error);
        picture = 0;
    }
    char *copy = (char *)FUN_00000a90(FUN_00014a40(name) + 1);
    FUN_000149a8(copy, name);
    entry->name = copy;
    entry->picture = picture;
    entry->unk8 = 0;
    entry->unkc = 0;
    self->refCnt[texId]++;
    HST_ASSERT(self->refCnt[texId] > 0, DAT_00376878, 1436);
    self->count++;
    if (self->checkMode && !fromMemory && self->refCnt[texId] == 1 && FUN_00050a84(self, texId) == 0
        && FUN_00014d64(path, DAT_00376908) == 0) {
        char message[256];
        FUN_000143b0(message, DAT_00376910, path);
        FUN_001104b0(message, 0);
    }
    FUN_00049020();
    return texId;
}

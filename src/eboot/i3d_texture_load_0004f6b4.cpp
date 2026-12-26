/* HSTMATCH module=EBOOT.BIN start=0x0004f6b4 end=0x0004fb88 symbol=FUN_0004f6b4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
    char pad4[0x1c - 4];
    /* 0x1c: the upper half of GsTex0 */
    unsigned pad1c : 4;
    unsigned tcc : 1;                   /* the texture has alpha */
    unsigned tfx : 2;                   /* texture function, 0 = modulate */
    unsigned rest1c : 25;
    /* 0x20: GsTex1 */
    unsigned lcm : 1;                   /* 0 = the level of detail depends on the distance */
    unsigned pad20 : 1;
    unsigned mxl : 3;
    unsigned mmag : 1;                  /* 1 = linear */
    unsigned mmin : 3;                  /* 5 = linear, linear between the levels */
    unsigned mtba : 1;
    unsigned pad20_10 : 9;
    unsigned l : 2;
    unsigned rest20 : 11;
    unsigned k : 12;                    /* level of detail offset, 4 fraction bits */
    unsigned rest24 : 20;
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
extern void *(*DAT_0031115c)(unsigned);     /* the allocator of the picture data */
extern int DAT_0032b240;                    /* the tag of new memory blocks */
extern const char DAT_002d0dbc[];           /* "%s%s.gim" */
extern const char DAT_002d0dc8[];           /* "%s%s.tm2" */
extern const char DAT_002d0dd4[];           /* "file \"%s\", line %d\n" */
extern const char DAT_002d0a6c[];           /* "i3d.cpp" */
extern const char DAT_002d0de8[];           /* "I3dPicture__Construct %d\n" */
extern const char DAT_002d0e04[];           /* "I3dPicture__SetupFromTim2 %d\n" */
void FUN_00049194();                        /* lock */
void FUN_000491cc();                        /* unlock */
int FUN_00014934(const char *, const char *);                       /* strcmp */
int FUN_000143b0(char *, const char *, ...);                        /* sprintf */
unsigned FUN_00014a40(const char *);                                /* strlen */
char *FUN_000149a8(char *, const char *);                           /* strcpy */
void FUN_0004ea98(const char *, ...);                               /* printf */
void *FUN_0004cad0(const char *path, int *size, int align, int);    /* read a file */
int FUN_0005fcec(const void *);                                 /* a TIM2 file? */
Tim2Picture *FUN_0005fdd0(void *, int);                         /* a picture of the file */
int FUN_00033bd0(Picture *);                                        /* I3dPicture__Construct */
int FUN_000339fc(Picture *, void *, int size, int);             /* I3dPicture__SetupFromTim2 */
void FUN_00022fa0(void *(*alloc)(unsigned), void (*release)(void *));
void *FUN_0004ecb0(unsigned);
void FUN_0004ecbc(void *);
void FUN_000104e0(void *);                                          /* free */
void *FUN_00000a90(unsigned);                                       /* new[] */
}

/* Release build: assertions compile to nothing (the Sharing build keeps them, see the twin). */
#define HST_ASSERT(cond, text, line) ((void)0)
#define HST_FATAL(line) do { FUN_0004ea98(DAT_002d0dd4, DAT_002d0a6c, line); for (;;) {} } while (0)

/* Mipmap registers of the picture for trilinear filtering. */
static inline void *SetMipmap(void *src, int mxl, int *size)
{
    HST_ASSERT(mxl >= 0, "mxl >= 0", 447);
    if (FUN_0005fcec(src) == 1 && ((Tim2File *)src)->pictures != 0) {
        HST_ASSERT(((Tim2File *)src)->pictures == 1, "src->Pictures == 1", 453);
        Tim2Picture *picture = FUN_0005fdd0(src, 0);
        picture->tcc = 1;
        picture->tfx = 0;
        picture->mmag = 1;
        picture->mmin = 5;
        picture->l = 0;
        picture->k = 0xfc0;
        picture->lcm = 0;
        picture->mtba = 0;
    }
    return src;
}

static inline int GetTim2Size(void *file)
{
    int size = 0;
    if (FUN_0005fcec(file) == 1) {
        size += 16;
        for (int i = 0; i < ((Tim2File *)file)->pictures; i++)
            size += FUN_0005fdd0(file, i)->totalSize;
    }
    return size;
}

extern "C" int FUN_0004f6b4(TexArray *self, const char *name, const char *dir, int mxl, void *image, bool temporary,
                            int tag, bool flag)
{
    FUN_00049194();
    int texId;
    int count = self->count;
    bool found = false;
    for (texId = 0; texId < TEXTURE_MAX && count > 0; texId++) {
        if (self->refCnt[texId] != 0) {
            count--;
            if (FUN_00014934(self->entries[texId].name, name) == 0) {
                self->refCnt[texId]++;
                HST_ASSERT(self->refCnt[texId] > 0, "texArray.refCnt[texID] > 0", 1281);
                found = true;
                break;
            }
        }
    }
    FUN_000491cc();
    char path[256];
    char tm2Path[256];
    FUN_000143b0(path, DAT_002d0dbc, dir, name);
    FUN_000143b0(tm2Path, DAT_002d0dc8, dir, name);
    if (found)
        return texId;

    FUN_00049194();
    for (texId = 0; texId < TEXTURE_MAX; texId++) {
        if (self->refCnt[texId] == 0)
            break;
    }
    if (texId == TEXTURE_MAX)
        HST_FATAL(1331);
    Picture *picture = &self->pictures[texId];
    TexArray::Entry *entry = &self->entries[texId];
    bool fromMemory = false;
    FUN_000491cc();
    int fileSize = 0;
    if (image != 0)
        fromMemory = true;
    else
        image = FUN_0004cad0(path, &fileSize, 16, 1);
    if (image == 0)
        return -1;

    FUN_00049194();
    if (fromMemory) {
        image = SetMipmap(image, mxl, &fileSize);
        fileSize = GetTim2Size(image);
        HST_ASSERT(fileSize, "fileSize", 1374);
    }
    int error = FUN_00033bd0(picture);
    if (error != 0)
        FUN_0004ea98(DAT_002d0de8, error);
    if (temporary)
        FUN_00022fa0(FUN_0004ecb0, FUN_0004ecbc);
    else
        FUN_00022fa0(DAT_0031115c, FUN_0004ecbc);
    DAT_0032b240 = tag;
    error = FUN_000339fc(picture, image, fileSize, 0);
    DAT_0032b240 = 64;
    if (image != 0)
        FUN_000104e0(image);
    picture->unk98 = -1.0f;
    picture->unk91 = 1;
    picture->unk90 = 7;
    if (self->unk1a009 && flag)
        picture->unk8f = 1;
    if (error != 0) {
        FUN_0004ea98(DAT_002d0e04, error);
        picture = 0;
    }
    char *copy = (char *)FUN_00000a90(FUN_00014a40(name) + 1);
    FUN_000149a8(copy, name);
    entry->name = copy;
    entry->picture = picture;
    entry->unk8 = 0;
    entry->unkc = 0;
    self->refCnt[texId]++;
    HST_ASSERT(self->refCnt[texId] > 0, "texArray.refCnt[texID] > 0", 1436);
    self->count++;
    FUN_000491cc();
    return texId;
}

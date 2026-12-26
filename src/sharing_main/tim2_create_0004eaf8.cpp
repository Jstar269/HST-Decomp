/* HSTMATCH module=hstp_trans_main.prx start=0x0004eaf8 end=0x0004efe0 symbol=FUN_0004eaf8 lang=c++ */
/* Clone of src/eboot/tim2_create_0004e780.cpp: addresses substituted, assertions of this module added by an AI agent; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Allocates an empty TIM2 file for one picture of the given format and size, fills in its headers and gives the
   places of the image and of the colour table. */
typedef unsigned long long u64;

enum { TIM2_NONE = 0, TIM2_RGB16 = 1, TIM2_RGB24 = 2, TIM2_RGB32 = 3, TIM2_IDTEX4 = 4, TIM2_IDTEX8 = 5 };
enum { PSMCT32 = 0, PSMCT16 = 2, PSMT4 = 20 };

struct Tim2FileHeader {
    unsigned char id[4];
    unsigned char revision;
    unsigned char format;
    unsigned short pictures;
    char reserved[8];
};

struct Tim2PictureHeader {
    unsigned totalSize;
    unsigned clutSize;
    unsigned imageSize;
    unsigned short headerSize;
    unsigned short clutColors;
    unsigned char pictureFormat;
    unsigned char mipmaps;
    unsigned char clutType;
    unsigned char imageType;
    unsigned short width;
    unsigned short height;
    u64 tex0;
    u64 tex1;
    unsigned regs;
    unsigned texClut;
};

extern "C" {
Tim2FileHeader *FUN_00010184(int align, unsigned size);
void *FUN_000114c0(void *, int, unsigned);                  /* memset */
void *FUN_00011090(void *, const void *, unsigned);         /* memcpy */
Tim2PictureHeader *FUN_00060bc0(Tim2FileHeader *, int picture);
unsigned char *FUN_00060cac(Tim2PictureHeader *, int mipmap);
unsigned char *FUN_00060da0(Tim2PictureHeader *);
}

extern "C" {
void FUN_0004efe0(const char *, ...);
extern const char DAT_0037638c[], DAT_003763c8[];  /* the message and the file of an assertion */
extern const char DAT_003763b8[], DAT_003763d0[], DAT_003763e0[], DAT_003763f0[], DAT_00376400[], DAT_00376408[],
    DAT_0037642c[];  /* the conditions */
}

#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_0004efe0(DAT_0037638c, text, DAT_003763c8, line); for (;;) {} }

static inline int Log2(int v)
{
    int i;
    for (i = 31; i > 0; i--) {
        if (v & (1 << i))
            break;
    }
    if ((1 << i) < v)
        i++;
    return i;
}

extern "C" Tim2FileHeader *FUN_0004eaf8(unsigned char **image, unsigned char **clut, int imageType, int clutType,
                                        int width, int height)
{
    Tim2PictureHeader header;
    int size = sizeof(Tim2FileHeader);
    header.headerSize = sizeof(Tim2PictureHeader);
    int colors;
    int psm;
    int cpsm = PSMCT32;
    ASSERT(height % 8 == 0, DAT_003763b8, 181);
    switch (imageType) {
    case TIM2_IDTEX4:
        ASSERT(width % 32 == 0, DAT_003763d0, 185);
        header.imageSize = width * height / 2;
        colors = 32;
        psm = PSMT4;
        break;
    case TIM2_RGB16:
        ASSERT(width % 8 == 0, DAT_003763e0, 191);
        colors = 0;
        psm = PSMCT16;
        header.imageSize = width * height * 2;
        break;
    case TIM2_RGB32:
        ASSERT(width % 4 == 0, DAT_003763f0, 197);
        header.imageSize = width * height * 4;
        colors = 0;
        psm = PSMCT32;
        break;
    default:
        ASSERT(0, DAT_00376400, 203);
        break;
    }
    header.imageSize = (header.imageSize + 15) & ~15;
    switch (clutType) {
    case TIM2_RGB32:
        header.clutSize = colors * 4;
        cpsm = PSMCT32;
        break;
    case TIM2_NONE:
        header.clutSize = 0;
        cpsm = PSMCT32;
        break;
    default:
        ASSERT(0, DAT_00376400, 219);
        break;
    }
    header.clutType = clutType | 0x40;
    header.mipmaps = 1;
    header.clutColors = colors;
    header.pictureFormat = 0;
    header.imageType = imageType;
    header.width = width;
    header.height = height;
    int bufferWidth = (width + 63) / 64;
    if ((bufferWidth & 1) && (imageType == TIM2_IDTEX4 || imageType == TIM2_IDTEX8))
        bufferWidth++;
    header.tex0 = ((u64)bufferWidth << 14) | ((u64)psm << 20) | ((u64)Log2(width) << 26) | ((u64)Log2(height) << 30)
        | ((u64)cpsm << 51) | (1ULL << 55);
    header.tex1 = 0x60;
    header.totalSize = header.clutSize + (header.headerSize + header.imageSize);
    header.regs = 0;
    header.texClut = 0;
    ASSERT(header.totalSize % 16 == 0, DAT_00376408, 250);
    size += header.totalSize;
    ASSERT(size % 16 == 0, DAT_0037642c, 254);
    Tim2FileHeader *file = FUN_00010184(16, size);
    file->id[0] = 'T';
    file->id[1] = 'I';
    file->id[2] = 'M';
    file->id[3] = '2';
    file->revision = 4;
    file->format = 0;
    file->pictures = 1;
    FUN_000114c0(file->reserved, 0, sizeof(file->reserved));
    Tim2PictureHeader *picture = FUN_00060bc0(file, 0);
    FUN_00011090(picture, &header, sizeof(header));
    *image = FUN_00060cac(picture, 0);
    *clut = FUN_00060da0(picture);
    return file;
}

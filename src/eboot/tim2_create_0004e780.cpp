/* HSTMATCH module=EBOOT.BIN start=0x0004e780 end=0x0004ea98 symbol=FUN_0004e780 lang=c++ */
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
Tim2PictureHeader *FUN_0005fdd0(Tim2FileHeader *, int picture);
unsigned char *FUN_0005febc(Tim2PictureHeader *, int mipmap);
unsigned char *FUN_0005ffb0(Tim2PictureHeader *);
}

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

extern "C" Tim2FileHeader *FUN_0004e780(unsigned char **image, unsigned char **clut, int imageType, int clutType,
                                        int width, int height)
{
    Tim2PictureHeader header;
    int size = sizeof(Tim2FileHeader);
    header.headerSize = sizeof(Tim2PictureHeader);
    int colors = 0;
    int psm = PSMCT32;
    int cpsm = PSMCT32;
    switch (imageType) {
    case TIM2_IDTEX4:
        header.imageSize = width * height / 2;
        colors = 32;
        psm = PSMT4;
        break;
    case TIM2_RGB16:
        psm = PSMCT16;
        header.imageSize = width * height * 2;
        break;
    case TIM2_RGB32:
        header.imageSize = width * height * 4;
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
    size += header.totalSize;
    Tim2FileHeader *file = FUN_00010184(16, size);
    file->id[0] = 'T';
    file->id[1] = 'I';
    file->id[2] = 'M';
    file->id[3] = '2';
    file->revision = 4;
    file->format = 0;
    file->pictures = 1;
    FUN_000114c0(file->reserved, 0, sizeof(file->reserved));
    Tim2PictureHeader *picture = FUN_0005fdd0(file, 0);
    FUN_00011090(picture, &header, sizeof(header));
    *image = FUN_0005febc(picture, 0);
    *clut = FUN_0005ffb0(picture);
    return file;
}

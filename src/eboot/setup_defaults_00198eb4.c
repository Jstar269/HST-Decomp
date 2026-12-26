/* HSTMATCH module=EBOOT.BIN start=0x00198eb4 end=0x00199104 symbol=FUN_00198eb4 lang=c99 rodata=0x002c2a80 */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s7, Claude Opus 5.6); exact match verified; names and types await human review. */
#include "hst/vec.h"

/* A default vector, copied word by word from the settings and as floats to the block. */
typedef union VectorWords {
    Float4 vec;
    int words[4];
} VectorWords;

/* Block of three vectors followed by four ints. */
typedef struct DefaultBlock {
    Float4 a;               /* 0x00 */
    Float4 b;               /* 0x10 */
    Float4 c;               /* 0x20 */
    int i[4];               /* 0x30 */
} DefaultBlock;

/* Setup object that receives the defaults. */
typedef struct SetupInfo {
    char pad00[0x3c];
    DefaultBlock defaults;  /* 0x3c */
    int unk7c;
} SetupInfo;

extern int DAT_002e17f8, DAT_002e17fc, DAT_002e1800, DAT_002e1804;
extern int DAT_002e1808, DAT_002e180c, DAT_002e1810, DAT_002e1814;
extern int DAT_002e1818, DAT_002e181c, DAT_002e1820, DAT_002e1824;
extern int DAT_002e1828, DAT_002e1830, DAT_002e1838;
extern VectorWords DAT_002e185c;
extern VectorWords DAT_002e186c;
extern VectorWords DAT_002e187c;
extern int DAT_002e188c, DAT_002e1890, DAT_002e1894, DAT_002e1898;
extern int DAT_003417a4;    /* global mode */
extern void FUN_00199280(void *);

/* Prepares the defaults for the global mode and copies them to the setup object. */
void FUN_00198eb4(SetupInfo *info)
{
    FUN_00199280(&DAT_002e17f8);
    DAT_002e1828 = 0;
    DAT_002e1838 = 15;
    switch (DAT_003417a4) {
    default:
    case 0:
    case 1:
    case 6:
    case 7:
    case 8:
    case 10:
        DAT_002e1830 = 2;
        break;
    case 2:
        DAT_002e1830 = 3;
        break;
    case 4:
        DAT_002e1830 = 5;
        break;
    case 5:
        DAT_002e1830 = 6;
        break;
    case 3:
        DAT_002e1830 = 4;
        break;
    case 9:
        DAT_002e1830 = 10;
        break;
    }
    DAT_002e185c.words[0] = DAT_002e17f8;
    DAT_002e185c.words[1] = DAT_002e17fc;
    DAT_002e185c.words[2] = DAT_002e1800;
    DAT_002e185c.words[3] = DAT_002e1804;
    DAT_002e186c.words[0] = DAT_002e1808;
    DAT_002e186c.words[1] = DAT_002e180c;
    DAT_002e186c.words[2] = DAT_002e1810;
    DAT_002e186c.words[3] = DAT_002e1814;
    DAT_002e187c.words[0] = DAT_002e1818;
    DAT_002e187c.words[1] = DAT_002e181c;
    DAT_002e187c.words[2] = DAT_002e1820;
    DAT_002e187c.words[3] = DAT_002e1824;
    info->defaults.a = DAT_002e185c.vec;
    info->defaults.b = DAT_002e186c.vec;
    info->defaults.c = DAT_002e187c.vec;
    info->defaults.i[0] = DAT_002e188c;
    info->defaults.i[1] = DAT_002e1890;
    info->defaults.i[2] = DAT_002e1894;
    info->defaults.i[3] = DAT_002e1898;
    info->unk7c = 0;
}

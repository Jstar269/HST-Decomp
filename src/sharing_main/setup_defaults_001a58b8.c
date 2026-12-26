/* HSTMATCH module=hstp_trans_main.prx start=0x001a58b8 end=0x001a5b08 symbol=FUN_001a58b8 lang=c99 rodata=0x002d2f80 */
/* Clone of src/eboot/setup_defaults_00198eb4.c (hstclone.py tag a1225hhE): addresses substituted; exact match verified; names and types await human review. */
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

extern int DAT_00388fa8, DAT_00388fac, DAT_00388fb0, DAT_00388fb4;
extern int DAT_00388fb8, DAT_00388fbc, DAT_00388fc0, DAT_00388fc4;
extern int DAT_00388fc8, DAT_00388fcc, DAT_00388fd0, DAT_00388fd4;
extern int DAT_00388fd8, DAT_00388fe0, DAT_00388fe8;
extern VectorWords DAT_0038900c;
extern VectorWords DAT_0038901c;
extern VectorWords DAT_0038902c;
extern int DAT_0038903c, DAT_00389040, DAT_00389044, DAT_00389048;
extern int DAT_003eaae0;    /* global mode */
extern void FUN_001a5d44(void *);

/* Prepares the defaults for the global mode and copies them to the setup object. */
void FUN_001a58b8(SetupInfo *info)
{
    FUN_001a5d44(&DAT_00388fa8);
    DAT_00388fd8 = 0;
    DAT_00388fe8 = 15;
    switch (DAT_003eaae0) {
    default:
    case 0:
    case 1:
    case 6:
    case 7:
    case 8:
    case 10:
        DAT_00388fe0 = 2;
        break;
    case 2:
        DAT_00388fe0 = 3;
        break;
    case 4:
        DAT_00388fe0 = 5;
        break;
    case 5:
        DAT_00388fe0 = 6;
        break;
    case 3:
        DAT_00388fe0 = 4;
        break;
    case 9:
        DAT_00388fe0 = 10;
        break;
    }
    DAT_0038900c.words[0] = DAT_00388fa8;
    DAT_0038900c.words[1] = DAT_00388fac;
    DAT_0038900c.words[2] = DAT_00388fb0;
    DAT_0038900c.words[3] = DAT_00388fb4;
    DAT_0038901c.words[0] = DAT_00388fb8;
    DAT_0038901c.words[1] = DAT_00388fbc;
    DAT_0038901c.words[2] = DAT_00388fc0;
    DAT_0038901c.words[3] = DAT_00388fc4;
    DAT_0038902c.words[0] = DAT_00388fc8;
    DAT_0038902c.words[1] = DAT_00388fcc;
    DAT_0038902c.words[2] = DAT_00388fd0;
    DAT_0038902c.words[3] = DAT_00388fd4;
    info->defaults.a = DAT_0038900c.vec;
    info->defaults.b = DAT_0038901c.vec;
    info->defaults.c = DAT_0038902c.vec;
    info->defaults.i[0] = DAT_0038903c;
    info->defaults.i[1] = DAT_00389040;
    info->defaults.i[2] = DAT_00389044;
    info->defaults.i[3] = DAT_00389048;
    info->unk7c = 0;
}

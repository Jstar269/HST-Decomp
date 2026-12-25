/* Player record of the save data (0xe9e0 bytes): play states of characters, items, courses and titles, then the statistics.
   Its assignment copies member by member, so the member list and the member types are those of the copy at 0x1f6bec.
   src/eboot/ctor_001be450.cpp holds the constructor and hst/item_table.h a C view of the first part. */
#ifndef HST_SAVE_RECORD_H
#define HST_SAVE_RECORD_H

/* Play state of a two-byte entry. */
struct SavePair {
    unsigned char state;
    unsigned char unk1;
};

struct SaveRecord {
    int unk0000;
    int slots[210];                     /* 0x0004 15 entries of 0x38 bytes */
    SavePair pairs[640];                /* 0x034c */
    unsigned char flags1[640];          /* 0x084c */
    unsigned char flags2[640];          /* 0x0acc */
    unsigned char flags3[640];          /* 0x0d4c */
    unsigned char flags5[21];           /* 0x0fcc */
    unsigned char flags6[8];            /* 0x0fe1 */
    unsigned char flags7[10];           /* 0x0fe9 */
    unsigned char flags8[10];           /* 0x0ff3 */
    unsigned char flags9[15];           /* 0x0ffd */
    unsigned char flags10[10];          /* 0x100c */
    unsigned char flags11[10];          /* 0x1016 */
    int unk1020;
    unsigned char unk1024;
    unsigned char unk1025[15];
    unsigned short unk1034, unk1036, unk1038;
    short unk103a;
    unsigned char unk103c;
    unsigned short unk103e;
    short unk1040, unk1042, unk1044, unk1046, unk1048;
    unsigned char unk104a[8];
    signed char unk1052;
    int unk1054;
    int records[200];                   /* 0x1058 */
    int stats[2099];                    /* 0x1378 */
    unsigned char unk3444[60];
    int unk3480[11544];
    unsigned char tail[256];            /* 0xe8e0 */

    SaveRecord();

    /* Every lookup answers 0 for a number out of range. */
    unsigned char *Flag1(int i)
    {
        if (i >= 0 && i < 640)
            return &flags1[i];
        return 0;
    }
    unsigned char *Flag2(int i)
    {
        if (i >= 0 && i < 640)
            return &flags2[i];
        return 0;
    }
    unsigned char *Flag3(int i)
    {
        if (i >= 0 && i < 640)
            return &flags3[i];
        return 0;
    }
    unsigned char *Pair(int i)
    {
        if (i >= 0 && i < 640)
            return &pairs[i].state;
        return 0;
    }
    unsigned char *Flag5(int i)
    {
        if (i >= 0 && i < 21)
            return &flags5[i];
        return 0;
    }
    unsigned char *Flag6(int i)
    {
        if (i >= 0 && i < 8)
            return &flags6[i];
        return 0;
    }
    unsigned char *Flag7(int i)
    {
        if (i >= 0 && i < 10)
            return &flags7[i];
        return 0;
    }
    unsigned char *Flag8(int i)
    {
        if (i >= 0 && i < 10)
            return &flags8[i];
        return 0;
    }
    unsigned char *Flag9(int i)
    {
        if (i >= 0 && i < 15)
            return &flags9[i];
        return 0;
    }
    unsigned char *Flag10(int i)
    {
        if (i >= 0 && i < 10)
            return &flags10[i];
        return 0;
    }
    unsigned char *Flag11(int i)
    {
        if (i >= 0 && i < 10)
            return &flags11[i];
        return 0;
    }
};

/* States 4 and 5 mean that the player owns the entry. */
#define SAVE_STATE_OWNED 4U
#define SAVE_IS_OWNED(state) ((state) - SAVE_STATE_OWNED <= 1)

#endif

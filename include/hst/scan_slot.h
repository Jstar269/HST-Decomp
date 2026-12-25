/* The 225-entry slot table at DAT_0033b584 (stride 0x58) and the host object whose result field the slot search fills. */
#ifndef HST_SCAN_SLOT_H
#define HST_SCAN_SLOT_H

typedef struct ScanSlot {
  float f00[4];             /* 0x00 position and focus values of the camera data base, columns 1 to 4 */
  float f10[3];              /* 0x10 */
  float f1c;                 /* 0x1c */
  float f20[5];              /* 0x20 last five columns */
  int f34;                   /* 0x34 */
  unsigned int arg[2];       /* 0x38 number that belongs to each condition */
  int count;                 /* 0x40 entry is usable when positive; rows that share the id are counted on the first */
  short id;                  /* 0x44 */
  short next[2];             /* 0x46 */
  signed char target[3];     /* 0x4a */
  unsigned char mode4d;      /* 0x4d */
  signed char interp;        /* 0x4e */
  unsigned char mode4f;      /* 0x4f */
  signed char type;          /* 0x50 searched for 3, or 2 when the host flag is set */
  signed char condition[2];  /* 0x51 */
  signed char b53;           /* 0x53 */
  signed char b54;           /* 0x54 */
  signed char b55;           /* 0x55 */
  signed char target56[2];   /* 0x56 */
} ScanSlot;

typedef struct ScanHost {
  char pad00[0x58];
  int result;          /* 0x58 result of the last accepted slot */
  char pad5c[0x79 - 0x5c];
  unsigned char flag;  /* 0x79 cleared when 0xde208 on DAT_00338b44 returns nonzero */
} ScanHost;

#endif

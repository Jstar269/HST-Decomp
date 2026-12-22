/* The 225-entry slot table at DAT_0033b584 (stride 0x58) and the host object whose result field the slot search fills. */
#ifndef HST_SCAN_SLOT_H
#define HST_SCAN_SLOT_H

typedef struct ScanSlot {
  char pad00[0x40];
  int count;         /* 0x40 entry is usable when positive */
  char pad44[0x50 - 0x44];
  signed char type;  /* 0x50 searched for 3, or 2 when the host flag is set */
  char pad51[0x58 - 0x51];
} ScanSlot;

typedef struct ScanHost {
  char pad00[0x58];
  int result;          /* 0x58 result of the last accepted slot */
  char pad5c[0x79 - 0x5c];
  unsigned char flag;  /* 0x79 cleared when 0xde208 on DAT_00338b44 returns nonzero */
} ScanHost;

#endif

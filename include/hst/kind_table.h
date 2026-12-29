/* Table of 30 records that DAT_0034b5d4 (EBOOT) points at: a position that rises from record to record, a kind and a value. C++ only. */
#ifndef HST_KIND_TABLE_H
#define HST_KIND_TABLE_H

#define KIND_TABLE_COUNT 30

struct KindRecord {
  int kind : 4;               /* 0x00 */
  int pos : 28;
  float value;                /* 0x04 */
};

struct KindTable {
  KindRecord rec[KIND_TABLE_COUNT];

  KindRecord *Get(int i) {
    if (0 <= i && i < KIND_TABLE_COUNT) return &rec[i];
    return 0;
  }
};

#endif

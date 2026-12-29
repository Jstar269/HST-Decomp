/* HSTMATCH module=hstp_trans_main.prx start=0x001c96a0 end=0x001c972c symbol=FUN_001c96a0 lang=c99 rodata=0x002d679c */
/* Clone of src/eboot/short_at_001bb8b8.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/record_info.h"

extern RecordInfo *FUN_0019fc84(int);

/* Returns halfword number `field` (0 to 5) of the info record for id, or 0 when there is none. */
int FUN_001c96a0(int field, int id)
{
  RecordInfo *info = FUN_0019fc84(id);
  if (info != 0) {
    switch (field) {
    case 0: return info->vals[0];
    case 1: return info->vals[1];
    case 2: return info->vals[2];
    case 3: return info->vals[3];
    case 4: return info->vals[4];
    case 5: return info->vals[5];
    }
  }
  return 0;
}

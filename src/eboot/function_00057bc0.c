/* HSTMATCH module=EBOOT.BIN start=0x00057bc0 end=0x00057c60 symbol=FUN_00057bc0 lang=c99 */
/* Clone of src/sharing_main/function_00058814.c (hstclone.py tag u6cr5e) corrected by an AI agent (Codex, gpt-6.3-astra): select a 0x34-byte track and use its index and float members; exact match verified; names and types await human review. */
typedef struct Track {
    char pad00[0x20];
    int index;
    int value;
    float unk28;
    float unk2c;
    float unk30;
} Track;

typedef struct Tracks {
    char pad00[0xe0];
    int *values;
    int count;
    char pade8[0x8];
    Track tracks[];
} Tracks;

void FUN_00057bc0(float param_1,float param_2,float param_3,Tracks *param_4,int param_5,int param_6 )
{
  Track *record;
  float *pfVar2;
  float local_4;
  float local_8;

  record = &param_4->tracks[param_5];
  local_8 = param_1;
  local_4 = param_2;
  if (record->index != param_6) {
    record->index = param_6;
    if (param_6 >= 0) {
      if (param_6 < param_4->count) {
        record->value = param_4->values[param_6];
      } else {
        record->value = 0;
      }
    }
    else {
      record->value = 0;
    }
    record->unk28 = local_8;
    if (local_4 < local_8) {
      pfVar2 = &local_8;
    }
    else {
      pfVar2 = &local_4;
    }
    record->unk2c = *pfVar2;
    record->unk30 = param_3;
  }
}

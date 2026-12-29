/* HSTMATCH module=hstp_trans_main.prx start=0x000f126c end=0x000f1354 symbol=FUN_000f126c lang=c99 */
/* Clone of src/eboot/FUN_000ebd14.c (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Ghidra pseudocode (hstgen.py tag q4, float variant) corrected by an AI agent: the int field and the 1.0f constants typed; readability pass; exact match verified; names and types await human review. */
extern float DAT_002cc260;
extern float DAT_002cc264;
extern float DAT_002cc268;
extern float DAT_002cc26c;
extern float DAT_002cc270;
extern float DAT_002cc274;
extern float DAT_002cc278;
extern float DAT_002cc27c;
extern float DAT_002cc280;
extern float DAT_002cc284;
extern float DAT_002cc288;
extern float DAT_002cc28c;
extern float DAT_002cc290;
extern float DAT_002cc294;
extern float DAT_002cc298;
extern float DAT_002cc29c;

/* Initialises a record: sixteen floats copied from constants, then a short run of defaults. */
typedef struct ConstRec {
  float init[16]; /* 0x00 copied from the constant table */
  float unk40;    /* 0x40 */
  int unk44;      /* 0x44 */
  float unk48;    /* 0x48 */
  float unk4c;    /* 0x4c */
  float unk50;    /* 0x50 */
  float unk54;    /* 0x54 */
} ConstRec;

ConstRec * FUN_000f126c(ConstRec *rec)
{
  rec->init[0] = DAT_002cc260;
  rec->init[1] = DAT_002cc264;
  rec->init[2] = DAT_002cc268;
  rec->init[3] = DAT_002cc26c;
  rec->init[4] = DAT_002cc270;
  rec->init[5] = DAT_002cc274;
  rec->init[6] = DAT_002cc278;
  rec->init[7] = DAT_002cc27c;
  rec->init[8] = DAT_002cc280;
  rec->init[9] = DAT_002cc284;
  rec->init[10] = DAT_002cc288;
  rec->init[11] = DAT_002cc28c;
  rec->init[12] = DAT_002cc290;
  rec->init[13] = DAT_002cc294;
  rec->init[14] = DAT_002cc298;
  rec->init[15] = DAT_002cc29c;
  rec->unk40 = 0;
  rec->unk44 = 6;
  rec->unk48 = 1.0f;
  rec->unk4c = 0;
  rec->unk50 = 0;
  rec->unk54 = 1.0f;
  return rec;
}

/* HSTMATCH module=hstp_trans_main.prx start=0x001ccf20 end=0x001cd380 symbol=FUN_001ccf20 lang=c99 */
/* Clone of src/eboot/copy_flags_001bf1cc.c (hstclone.py tag c1222e0): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
typedef unsigned char Byte;
typedef struct Entry {
    Byte flag;
    Byte pad[3];
    float value;
    Byte rest[48];
} Entry;
typedef struct Pair { Byte flag, other; } Pair;
typedef struct State {
    int id;
    Entry entries[15];
    Pair pairs[640];
    Byte first[640];
    Byte second[640];
    Byte third[640];
} State;

void FUN_001ccf20(State *dst, const int *id, const Entry *entries, int entryCount,
                  const Pair *pairs, int pairCount, const Byte *first, int firstCount,
                  const Byte *second, int secondCount, const Byte *third, int thirdCount)
{
    dst->id = *id;
    for (int i = 0; i < entryCount; ++i) {
        dst->entries[i].flag = entries[i].flag;
        dst->entries[i].value = entries[i].value;
    }
    for (int i = 0; i < pairCount; ++i) dst->pairs[i].flag = pairs[i].flag;
    for (int i = 0; i < firstCount; ++i) dst->first[i] = first[i];
    for (int i = 0; i < secondCount; ++i) dst->second[i] = second[i];
    for (int i = 0; i < thirdCount; ++i) dst->third[i] = third[i];
}

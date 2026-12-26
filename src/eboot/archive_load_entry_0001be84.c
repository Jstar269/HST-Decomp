/* HSTMATCH module=EBOOT.BIN start=0x0001be84 end=0x0001bf64 symbol=FUN_0001be84 lang=c99 */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) from the earlier draft wip/load_entry_0001be84.c, rewritten against the disassembly; exact match verified; names and types await human review. */

/* One entry of the archive index. */
typedef struct ArchiveEntry {
    int unk00;
    int offset;              /* 0x04 */
    int unk08;
    int size;                /* 0x0c */
} ArchiveEntry;


extern int DAT_002cfae4;
extern int DAT_0030ebd0;
extern int DAT_0030ebcc;
extern int DAT_0030ebdc;
extern int DAT_0030ebe0;
extern void *DAT_0030ebe4;
extern char DAT_002cfc04[];
extern ArchiveEntry *FUN_0001b788(int index, int id);
extern void *FUN_00010184(int align, unsigned int size);
extern void FUN_0001bc6c(void);
extern void FUN_0001b918(const char *message, ...);

/* Loads entry `id` of the archive into `dest`, or into a new buffer when `dest` is 0, and returns the buffer
   (0 when there is no such entry or no memory). Only valid in mode 3; any other mode reports and stops. */
void *FUN_0001be84(int id, void *dest)
{
    if (DAT_002cfae4 == 3) {
        DAT_0030ebd0 = 0;
        void *result = 0;
        ArchiveEntry *entry = FUN_0001b788(DAT_0030ebcc, id);
        if (entry != 0) {
            unsigned int size = (entry->size + 15) & ~15;
            result = dest;
            if (result == 0) {
                result = FUN_00010184(0x40, size << 11);
            }
            if (result != 0) {
                DAT_0030ebdc = entry->offset;
                DAT_0030ebe0 = size;
                DAT_0030ebe4 = result;
                FUN_0001bc6c();
            }
        }
        return result;
    }
    FUN_0001b918(DAT_002cfc04, DAT_002cfae4);
    for (;;) {
    }
}

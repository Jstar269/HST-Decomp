/* HSTMATCH module=hstp_trans_main.prx start=0x0018753c end=0x00187724 symbol=FUN_0018753c lang=c99 */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the record that is filled is a union of whole numbers, floats and text in place of byte offsets; exact match verified; names and types await human review. */
/* LoadMenuParamCsv: generic name/type/min/max/value menu parameter files; see docs/DATA-TABLES.md. Each row after the
   first gives one member of the record: its type (f, i or s), the range a number has to be in, and the value. */

enum { COLUMN_NAME, COLUMN_TYPE, COLUMN_MIN, COLUMN_MAX, COLUMN_VALUE };

#define TEXT_SIZE 0x20  /* bytes copied of a text */

/* A record of menu parameters, by the type of its members. */
typedef union MenuParams {
    int number[1];
    float real[1];
    char bytes[4];
} MenuParams;

extern char DAT_00387ccc;

extern void FUN_00066260(void *csv, const char *path, int, int, const char *separator);
extern int FUN_00065fa4(void *csv);
extern char *FUN_000661a8(void *csv, int row, int column);
extern float FUN_000660f0(void *csv, int row, int column);
extern int FUN_00066038(void *csv, int row, int column);
extern void FUN_00014b74(char *to, const char *from, unsigned int size);

void FUN_0018753c(MenuParams *out, void *csv, const char *path)
{
    FUN_00066260(csv, path, 0, 0, &DAT_00387ccc);
    int count = FUN_00065fa4(csv);

    int offset = 0;     /* of the next member, in bytes */
    for (int i = 1; i < count; i++) {
        FUN_000661a8(csv, i, COLUMN_NAME);
        char type = *FUN_000661a8(csv, i, COLUMN_TYPE);

        if (type == 'f') {
            float val = FUN_000660f0(csv, i, COLUMN_VALUE);
            float min = FUN_000660f0(csv, i, COLUMN_MIN);
            float max = FUN_000660f0(csv, i, COLUMN_MAX);
            if (min <= val && val <= max) {
                out->real[offset >> 2] = val;
                offset += 4;
            }
        } else if (type == 'i') {
            int val = FUN_00066038(csv, i, COLUMN_VALUE);
            int min = FUN_00066038(csv, i, COLUMN_MIN);
            int max = FUN_00066038(csv, i, COLUMN_MAX);
            if (min <= val && val <= max) {
                out->number[offset >> 2] = val;
                offset += 4;
            }
        } else if (type == 's') {
            const char *text = FUN_000661a8(csv, i, COLUMN_VALUE);
            FUN_00014b74(&out->bytes[offset], text, TEXT_SIZE);
            offset += 8;
        }
    }
}

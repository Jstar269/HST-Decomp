/* HSTMATCH module=hstp_trans_main.prx start=0x0023881c end=0x00238948 symbol=FUN_0023881c lang=c99 */
/* Clone of src/eboot/tree_load_strings_002292a8.c (hstclone.py tag u6fr1s): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): terminate the file buffer at its last byte; exact match verified; names and types await human review. */
#include "hst/types.h"
#include "hst/tree_map.h"

extern void FUN_000009e4(u32);
extern u32 FUN_00000a90(int);
extern void FUN_000104e0(void *);
extern void *FUN_000149a8(u32, void *);
extern int FUN_00014a40(void *);
extern void *FUN_0004cd8c(int, int *, int, int);
extern void FUN_00238948(TreeMap *);
extern void FUN_00238ddc(void *, TreeMap *, void *);
extern void FUN_00238f10(void *, TreeMap *, void *);

/* One name-table entry: the heap string and its position in the file. */
struct Pair {
    u32 key;
    int val;
};

/* Reloads the name tree from a file: a count, then offsets of NUL-terminated strings. Returns 1 on success. */
int FUN_0023881c(TreeMap *map, int file)
{
    int file_size;
    u32 name;
    TreeNode *found;
    u8 insert_out[8];
    struct Pair entry;

    FUN_00238948(map);
    u8 *data = FUN_0004cd8c(file, &file_size, 16, 1);
    if (data == 0 || file_size <= 0) {
        return 0;
    }
    data[file_size - 1] = 0;

    int *offsets = (int *)data;
    int count = *offsets++;
    int i = 0;

    if (count > 0) {
        do {
            int offset = *offsets++;
            void *str = (char *)data + offset;
            int slen = FUN_00014a40(str);
            name = FUN_00000a90(slen + 1);
            FUN_000149a8(name, str);

            FUN_00238ddc(&found, map, &name);
            if (found != (TreeNode *)&map->root) {
                FUN_000009e4(name);
            } else {
                entry.key = name;
                entry.val = i;
                FUN_00238f10(insert_out, map, &entry);
            }
            i++;
        } while (i < count);
    }

    FUN_000104e0(data);
    return 1;
}

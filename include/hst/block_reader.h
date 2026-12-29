/* Data blocks of the 3D library and the reader objects that hand out their slots. Names provisional. */
#ifndef HST_BLOCK_READER_H
#define HST_BLOCK_READER_H

/* One slot of a data block: a pointer that is relocated when the block is loaded, null when the slot is empty. */
typedef struct BlockSlot {
    void *ptr;            /* 0x00 */
    int unk04;
    int unk08;
    int unk0c;
} BlockSlot;              /* 0x10 bytes */

typedef struct DataBlock {
    BlockSlot slot[17];
} DataBlock;

typedef struct BlockReader {
    char pad00[8];
    DataBlock *block;     /* 0x08 */
} BlockReader;

#endif

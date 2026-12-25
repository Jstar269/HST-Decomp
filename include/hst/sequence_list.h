/* The game's current sequence and the ten before it (singleton at 0x34a678 of EBOOT.BIN). */
#ifndef HST_SEQUENCE_LIST_H
#define HST_SEQUENCE_LIST_H

enum { SEQ_HISTORY = 10, SEQ_NONE = 89 };

struct SequenceList {
    int cur;                            /* 0x00 */
    int past[SEQ_HISTORY];              /* 0x04 the last one first */
    unsigned char locked;               /* 0x2c changes are only logged */
};

#endif

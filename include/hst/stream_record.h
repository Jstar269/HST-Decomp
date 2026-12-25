/* Record read from a stream and turned into an action object. */
#ifndef HST_STREAM_RECORD_H
#define HST_STREAM_RECORD_H

/* Record read from a stream: five header values, then two flag bytes derived from the mode value. */
struct StreamRecord {
    const void *vtable; /* 0x00 */
    unsigned char unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    int unk14;          /* signed value read from the stream, made positive; 0 and 1 are swapped */
    unsigned int unk18;
    unsigned char unk1c, unk1d; /* flags set from the mode value */
};

#endif

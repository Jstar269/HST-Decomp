/* Index of the installed game data (BDL, see docs/BDL-INDEX-FORMAT.md): header, entries and the keys that code them. */
#ifndef HST_GAME_DATA_H
#define HST_GAME_DATA_H

#define INDEX_KEY_COUNT 0x19740819
#define INDEX_ADD_COUNT 0x83b9ec81
#define INDEX_KEY_NAMES 0x76540321
#define INDEX_KEY_NAME 0x6fae3293
#define INDEX_KEY_SIZE 0x22330033
#define INDEX_KEY_SLOT 0x7232aabb
#define INDEX_KEY_CODED 0x4912431f      /* low byte in the header: the files are plain */
#define INDEX_KEY_CHECKED 0x9a1fe32a    /* low byte in the header: the files have no checksum */

enum { MODE_OPTIONAL = 0, MODE_REQUIRED = 1 };
enum { DIALOG_PLAIN = 0, DIALOG_YESNO = 1, DIALOG_OK = 2 };

struct IndexHeader {
    unsigned char magic[2]; /* 0x00 "FB" */
    unsigned char coded;    /* 0x02 */
    unsigned char checked;  /* 0x03 */
    int count;              /* 0x04 coded */
    int unk8;
    int unkc;
    int nameBytes;          /* 0x10 coded */
};

struct IndexFile {
    IndexHeader header;
    char names[1];          /* header.nameBytes bytes; the entries follow */
};

struct IndexEntry {
    unsigned hash;          /* 0x00 hash of the lower-case name */
    int name;               /* 0x04 coded, afterwards the address of the name */
    int slot;               /* 0x08 coded: place in the tables of sizes and offsets */
    int size;               /* 0x0c coded */
    unsigned crc;           /* 0x10 */
};

#endif

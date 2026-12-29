/* Archive file: its table of entries, the packed name records, the entry that was found last and the one that is read. */
#ifndef HST_ARCHIVE_H
#define HST_ARCHIVE_H

typedef struct ArchiveEntry {
    unsigned int size;
    unsigned int packedSize;        /* names: 0 when the table is not packed; files: bits 0-27 place in words from the
                                       start of the archive, bits 28-31 kind of the file */
} ArchiveEntry;

typedef struct ArchiveData {
    int unk00;
    int count;
    ArchiveEntry entries[1];        /* one for each file, then one for the table of names */
} ArchiveData;

typedef struct Archive {
    ArchiveData *data;              /* 0x00 */
    int count;                      /* 0x04 */
    const unsigned int *cursor;     /* 0x08 read position, 0 when no file is open */
    int index;                      /* 0x0c entry that was found last, -1 before the first search */
    unsigned char *name;            /* 0x10 its name record */
    unsigned int fileSize;          /* 0x14 size of the open file */
    char pad18[0x20 - 0x18];
    unsigned int fileKind;          /* 0x20 kind of the open file */
    unsigned char names[1];         /* 0x24 records: length, hash, characters */
} Archive;

#endif

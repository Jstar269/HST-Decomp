/* HSTMATCH module=hstp_trans_main.prx start=0x0005dd7c end=0x0005deac symbol=FUN_0005dd7c lang=c++ */
/* Twin of src/eboot/keyed_record_read_0005cfb4.cpp with the Sharing module's addresses (lane p1, Claude Sonnet 5.6); push_back takes an unused by-value empty tag, as the library vector does; exact match verified; names and types await human review. */
/* Hand-written reconstruction (lane p1, Claude Sonnet 5.6) from the disassembly, from the earlier drafts in wip/read_container_0005cfb4.cpp (lanes u1r5-3, rt1 and hst-camera-near), restructured; push_back takes an unused by-value empty tag, as the library vector does; exact match verified; names and types await human review. */

/* Empty tag that the standard library's vector passes by value to its out-of-line growth function. */
struct GrowTag {};

/* Growable array of pointers into the loaded file. */
struct BlobList {
    char **data;             /* 0x00 */
    unsigned int count;      /* 0x04 */
    unsigned int capacity;   /* 0x08 */
    void push_back(char *const &blob, GrowTag);
};

struct KeyedRecord;

extern "C" {
/* Appends one element after making the array larger. */
void FUN_0005e81c(BlobList *list, char *const *blob, GrowTag);
/* Reads a length-prefixed blob: returns its bytes and moves the cursor past them. */
char *FUN_0005deac(KeyedRecord *record, char **cursor);
}

inline void BlobList::push_back(char *const &blob, GrowTag)
{
    if (count < capacity) {
        unsigned int n = count + 1;
        count = n;
        data[n - 1] = blob;
    } else {
        FUN_0005e81c(this, &blob, GrowTag());
    }
}

/* One record of a data file: a name, a list of blobs with one id each and two tables with one word per
   key. The first table holds floats that look like times in seconds (30 times the last one is taken as the
   record's length in frames by the code that reads the file). It points into the data it was read from. */
struct KeyedRecord {
    unsigned char ownsData;  /* 0x00 the destructor frees the buffers when set */
    char *name;              /* 0x04 */
    BlobList blobs;          /* 0x08 */
    int keyCount;            /* 0x14 */
    float *keyTimes;         /* 0x18 */
    int *unk1c;              /* 0x1c one word per key */
    int *resourceIds;        /* 0x20 one per blob, -1 while nothing is loaded */
};

/* Fills the record from the data at cursor and returns the position after it. */
extern "C" char *FUN_0005dd7c(KeyedRecord *self, char *cursor)
{
    self->ownsData = 0;
    self->name = FUN_0005deac(self, &cursor);

    int blobCount = *reinterpret_cast<int *>(cursor);
    cursor += sizeof(int);
    self->resourceIds = new int[blobCount];

    for (int i = 0; i < blobCount; i++) {
        char *blob = FUN_0005deac(self, &cursor);
        self->blobs.push_back(blob, GrowTag());
        self->resourceIds[i] = -1;
    }

    self->keyCount = *reinterpret_cast<int *>(cursor);
    cursor += sizeof(int);
    self->keyTimes = reinterpret_cast<float *>(cursor);
    cursor += self->keyCount * sizeof(float);
    self->unk1c = reinterpret_cast<int *>(cursor);
    cursor += self->keyCount * sizeof(int);
    return cursor;
}

/* HSTMATCH module=hstp_trans_main.prx start=0x00056de8 end=0x00056ecc symbol=__dt__11OwnedBufferFv lang=c++ */
/* Reconstruction by an AI agent, corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real destructor, with the release of a pointer as a macro; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the data of the buffer is tested for null twice, in front of SAFE_FREE and in it. */

extern "C" void FUN_000104e0(void *);   /* free */

/* Releases memory and forgets it. The first use stands inside a second test of its pointer, as the
   owners of these objects (0x00057648, 0x00057730, 0x000574c4) write it with
   delete. */
#define SAFE_FREE(p) \
    if ((p) != 0) {  \
        FUN_000104e0(p); \
        (p) = 0;     \
    }

struct Entry {
    int unk0;
    Entry();
};

struct Buffer {
    void *data;
    int unk04;
    int unk08;
    Entry *entries;     /* 0x0c */

    ~Buffer()
    {
        if (data != 0)
            SAFE_FREE(data)
        if (entries != 0) {
            delete[] entries;
            entries = 0;
        }
        data = 0;
        unk04 = 0;
        unk08 = 0;
        entries = 0;
    }
};

struct OwnedBuffer {
    Buffer *buffer;
    void *unk04;
    bool owned;         /* 0x08 the buffer is deleted with this object */

    ~OwnedBuffer();
};

OwnedBuffer::~OwnedBuffer()
{
    if (owned) {
        if (buffer != 0) {
            delete buffer;
            buffer = 0;
        }
    }
    SAFE_FREE(unk04)
}

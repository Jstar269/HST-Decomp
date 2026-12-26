/* HSTMATCH module=hstp_trans_main.prx start=0x000008d8 end=0x000009e4 symbol=__construct_new_array lang=c++ */
/* Twin of src/eboot/construct_new_array_000008d8.cpp with the Sharing module's addresses; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (lane p4, Claude Sonnet 5.6) from the disassembly, after an earlier draft (lane dsn2) and the exact src/eboot/construct_elements_000007f4.cpp; exact match verified; names and types await human review. */

/* The C++ runtime's helper behind new T[n] with a constructor: writes the words in front of the array and
   constructs the elements. */

typedef void (*Callback)(void *, int);

/* The words in front of an array made by new[]. */
struct ArrayHeader {
    unsigned stride;
    unsigned count;
    Callback destroy;
    unsigned unk0c;
};

/* Destroys what was constructed, in reverse order, when a constructor throws. */
struct ArrayGuard {
    char *base;
    unsigned stride, count;
    Callback destroy;
    unsigned constructed;

    ArrayGuard(char *p, unsigned size, unsigned n, Callback dtor)
        : base(p), stride(size), count(n), destroy(dtor), constructed(0) {}
    ~ArrayGuard()
    {
        if (constructed < count && destroy) {
            char *p = base + stride * constructed;
            while (constructed) {
                p -= stride;
                destroy(p, -1);
                --constructed;
            }
        }
    }
};

/* Returns the first element, or the block itself when it is null. */
extern "C" char *__construct_new_array(void *block, Callback ctor, Callback dtor, unsigned size, unsigned count)
{
    char *array = (char *)block;

    if (block != 0) {
        ArrayHeader *header = (ArrayHeader *)array;

        header->stride = size;
        header->count = count;
        header->destroy = dtor;
        array += sizeof(ArrayHeader);
        if (ctor != 0) {
            ArrayGuard guard(array, size, count, dtor);
            char *p = array;

            for (; guard.constructed < count; ++guard.constructed, p += size)
                ctor(p, 1);
        }
    }
    return array;
}

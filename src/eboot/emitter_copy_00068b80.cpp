/* HSTMATCH module=EBOOT.BIN start=0x00068b80 end=0x00068c30 symbol=FUN_00068b80 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, layout from copy_construct_0006cdb4.c; exact match verified; names and types await human review. */
struct input_tag {};
struct forward_tag : input_tag {};

struct Elem { char data[40]; };

struct Vector {
    Elem *data;
    unsigned size;
    unsigned capacity;

    const Elem *begin() const { return data; }
    const Elem *end() const { return data + size; }
};

struct Map {
    unsigned size;
    void *root;
    unsigned char compare;
    void *header;
};

struct Record {
    int unk00;
    int unk04;
    Vector elems;           /* 0x08 */
    Map map;                /* 0x14 */
    float unk24;
    unsigned char unk28;
};

extern "C" {
void FUN_0006af20(Vector *, const Elem *first, const Elem *last, forward_tag);      /* append a range */
Map *FUN_0006b9c8(Map *, const unsigned char *compare, const Map *allocator);       /* empty map */
void FUN_0006b6f8(Map *, const Map *);                                              /* copy the nodes */
}

inline void CopyConstruct(Vector *self, const Vector &other)
{
    self->data = 0;
    self->size = 0;
    self->capacity = 0;
    FUN_0006af20(self, other.begin(), other.end(), forward_tag());
}

inline void CopyConstruct(Map *self, const Map &other)
{
    FUN_0006b9c8(self, &other.compare, &other);
    FUN_0006b6f8(self, &other);
}

/* Copy constructor. */
extern "C" Record *FUN_00068b80(Record *self, const Record &other)
{
    self->unk00 = other.unk00;
    self->unk04 = other.unk04;
    Vector *elems = &self->elems;
    CopyConstruct(elems, other.elems);
    Map *map = &self->map;
    CopyConstruct(map, other.map);
    self->unk24 = other.unk24;
    self->unk28 = other.unk28;
    return self;
}

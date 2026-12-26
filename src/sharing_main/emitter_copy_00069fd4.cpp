/* HSTMATCH module=hstp_trans_main.prx start=0x00069fd4 end=0x0006a084 symbol=FUN_00069fd4 lang=c++ */
/* Reconstruction by an AI agent: port of emitter_copy_00068b80.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
void FUN_0006c508(Vector *, const Elem *first, const Elem *last, forward_tag);      /* append a range */
Map *FUN_0006cfb0(Map *, const unsigned char *compare, const Map *allocator);       /* empty map */
void FUN_0006cce0(Map *, const Map *);                                              /* copy the nodes */
}

inline void CopyConstruct(Vector *self, const Vector &other)
{
    self->data = 0;
    self->size = 0;
    self->capacity = 0;
    FUN_0006c508(self, other.begin(), other.end(), forward_tag());
}

inline void CopyConstruct(Map *self, const Map &other)
{
    FUN_0006cfb0(self, &other.compare, &other);
    FUN_0006cce0(self, &other);
}

/* Copy constructor. */
extern "C" Record *FUN_00069fd4(Record *self, const Record &other)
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

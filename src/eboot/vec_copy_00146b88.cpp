/* HSTMATCH module=EBOOT.BIN start=0x00146b88 end=0x00146c4c symbol=FUN_00146b88 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the vector and the library functions distance and copy as templates in place of divided byte differences; exact match verified; names and types await human review. */
/* Copy constructor of a vector of pointers. */
struct Tag {};
struct Object;

extern "C" void *FUN_000111c0(void *to, const void *from, unsigned bytes);

template <class T> struct Vector {
    T *data;
    int size;
    unsigned capacity;
};

extern "C" void FUN_0014a86c(Vector<Object *> *, unsigned n, Tag);

template <class T> static inline int Distance(const T *first, const T *last)
{
    return last - first;
}

template <class T> static inline void Copy(T *to, T *first, T *last)
{
    FUN_000111c0(to, first, (last - first) * sizeof(T));
}

extern "C" Vector<Object *> *FUN_00146b88(Vector<Object *> *self, const Vector<Object *> *other)
{
    self->data = 0;
    self->size = 0;
    self->capacity = 0;
    Object **first = other->data;
    Object **last = first + other->size;
    int n = Distance(first, last);
    if (n != 0) {
        FUN_0014a86c(self, n, Tag());
        Copy(self->data + self->size, first, last);
        self->size += n;
    }
    return self;
}

/* HSTMATCH module=hstp_trans_main.prx start=0x001098a0 end=0x00109a44 symbol=FUN_001098a0 lang=c++ */
/* Clone of src/eboot/texture_slots_rebuild_00103f74.cpp (hstclone.py tag r28b): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane ds1018ar1-0); exact match verified; names and types await human review. */
/* Gives every sprite the index of its texture in the batch's list, adding textures that are not listed yet. */
#pragma inline_depth(8)
struct Tag {};
template <class T> struct Vec;
extern "C" void FUN_000c77fc(Vec<int> *self, const int *value, Tag tag);

template <class T> struct It {
    T *p;
    It(T *q) : p(q) {}
    T &operator*() const { return *p; }
    It &operator++() { ++p; return *this; }
    int operator-(const It &o) const { return p - o.p; }
};
template <class T> inline bool operator==(const It<T> &a, const It<T> &b) { return a.p == b.p; }
template <class T> inline bool operator!=(const It<T> &a, const It<T> &b) { return !(a == b); }

template <class T> struct Vec {
    T *items;
    unsigned size;
    unsigned capacity;
    It<T> begin() const { return It<T>(items); }
    It<T> end() { return It<T>(items + size); }
    int Size() const { return size; }
    T &operator[](unsigned i) { return items[i]; }
    T &back() { return items[size - 1]; }
    void clear() { int n = size; size -= n; }
    void Append(const T &x, Tag tag)
    {
        if (size < capacity) {
            ++size;
            back() = x;
        } else {
            FUN_000c77fc(this, &x, Tag());
        }
    }
    void push_back(const T &x) { Append(x, Tag()); }
};
template <class I> inline bool Differ(const I &a, const I &b) { return a.p != b.p; }
template <class T, class U> inline bool Same(const T &a, const U &b) { return a == b; }
template <class I, class T> inline I Find(I first, I last, T value)
{
    while (Differ(first, last) && !Same(value, *first))
        ++first;
    return first;
}
struct Sprite {
    int unk00;
    int texture;            /* 0x04 */
    char pad08[0x4c - 0x08];
    int slot;               /* 0x4c */
    unsigned Texture() const
    {
        if (texture == -1)
            return 0;
        return texture;
    }
};
struct Group {
    int unk00;
    Sprite **sprites;       /* 0x04 */
    int count;              /* 0x08 */
    Sprite *At(unsigned i) const { return sprites[i]; }
};
struct Batch {
    int unk00;
    Vec<Group *> groups;    /* 0x04 */
    char pad10[0x40 - 0x10];
    Vec<int> textures;      /* 0x40 */
};

extern "C" void FUN_001098a0(Batch *self)
{
    self->textures.clear();
    for (It<Group *> it = self->groups.begin(); it != self->groups.end(); ++it) {
        Group *group = *it;
        for (int i = 0; i < group->count; i++) {
            Sprite *sprite = group->At(i);
            unsigned texture = sprite->Texture();
            It<int> found = Find(self->textures.begin(), self->textures.end(), texture);
            if (found == self->textures.end()) {
                sprite->slot = self->textures.Size();
                self->textures.push_back(texture);
            } else {
                sprite->slot = found - self->textures.begin();
            }
        }
    }
}

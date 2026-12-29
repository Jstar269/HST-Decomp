/* HSTMATCH module=hstp_trans_main.prx start=0x00108290 end=0x00108310 symbol=FUN_00108290 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): a plain for loop with the iterator of the sprite vector; exact match verified; names and types await human review. */
/* A sprite of the set; its name follows the first 0x59 bytes. */
struct SetSprite {
    char pad00[0x54];
    int handle;                 /* 0x54 */
    unsigned char unk58;
    char name[1];               /* 0x59 */
};

struct SpriteIter {
    SetSprite **p;
    SpriteIter(SetSprite **q) : p(q) {}
    SetSprite *operator*() const { return *p; }
    SpriteIter &operator++() { ++p; return *this; }
};
inline bool operator==(const SpriteIter &a, const SpriteIter &b) { return a.p == b.p; }
inline bool operator!=(const SpriteIter &a, const SpriteIter &b) { return !(a == b); }

struct SpriteVec {
    SetSprite **data;
    unsigned size;
    SpriteIter begin() const { return SpriteIter(data); }
    SpriteIter end() { return SpriteIter(data + size); }
};

struct SpriteSet {
    int pad0;
    SpriteVec sprites;          /* 0x04 */
};

extern "C" void FUN_00105224(char *, int);

/* Enters every sprite of the set, by name, in the table of handles. */
extern "C" void FUN_00108290(SpriteSet *self)
{
    for (SpriteIter it = self->sprites.begin(); it != self->sprites.end(); ++it)
        FUN_00105224((*it)->name, (*it)->handle);
}

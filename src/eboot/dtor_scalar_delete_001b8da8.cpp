/* HSTMATCH module=EBOOT.BIN start=0x001b8da8 end=0x001b8e6c symbol=__dt__17Listener_001b8da8Fv lang=c++ */
/* Ghidra pseudocode (hstgen.py tag a3); corrected by an AI agent (Claude Code, claude-opus-5-6): written as the destructor of a class with a base and a list member; exact match verified; names and types await human review. */
#pragma inline_depth(8)

struct ListNode {
    ListNode *prev;
    ListNode *next;
};

struct ListIter {
    ListNode *node;
    ListIter(ListNode *n) : node(n) {}
};

struct ListImpl;
extern "C" {
extern char DAT_003092c0[];     /* vtable */
extern char DAT_0034179c[];
void FUN_001b23c0(char *sound, int mode);
void FUN_001b3640(char *sound);
ListIter FUN_001b94f8(ListImpl *list, const ListIter &first, const ListIter &last);
}

/* The list of the library: the destructor of the innermost class erases every node. */
struct ListImpl {
    int size;
    ListNode end_;              /* 0x04 */

    ListIter begin() { return ListIter(end_.next); }
    ListIter end() { return ListIter(&end_); }
    ~ListImpl() { FUN_001b94f8(this, begin(), end()); }
};
struct ListStorage : ListImpl {};
struct List { ListStorage storage; };

struct SoundList {
    List list;
    ~SoundList() { FUN_001b23c0(DAT_0034179c, 0); }
};

struct B_0001f0f0 {
    char *vptr;
    char pad04[0x3c - 4];
    ~B_0001f0f0();
};

struct Listener_001b8da8 : B_0001f0f0 {
    SoundList sounds;           /* 0x3c */
    ~Listener_001b8da8();
};

Listener_001b8da8::~Listener_001b8da8()
{
    vptr = DAT_003092c0;
    FUN_001b3640(DAT_0034179c);
}

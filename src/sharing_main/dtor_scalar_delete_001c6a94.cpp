/* HSTMATCH module=hstp_trans_main.prx start=0x001c6a94 end=0x001c6b58 symbol=__dt__17Listener_001c6a94Fv lang=c++ */
/* Clone of src/eboot/dtor_scalar_delete_001b8da8.cpp (hstclone.py tag c47): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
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
extern char DAT_003b258c[];     /* vtable */
extern char DAT_003eaad8[];
void FUN_001c0454(char *sound, int mode);
void FUN_001c1a28(char *sound);
ListIter FUN_001c71e4(ListImpl *list, const ListIter &first, const ListIter &last);
}

/* The list of the library: the destructor of the innermost class erases every node. */
struct ListImpl {
    int size;
    ListNode end_;              /* 0x04 */

    ListIter begin() { return ListIter(end_.next); }
    ListIter end() { return ListIter(&end_); }
    ~ListImpl() { FUN_001c71e4(this, begin(), end()); }
};
struct ListStorage : ListImpl {};
struct List { ListStorage storage; };

struct SoundList {
    List list;
    ~SoundList() { FUN_001c0454(DAT_003eaad8, 0); }
};

struct B_0001ed28 {
    char *vptr;
    char pad04[0x3c - 4];
    ~B_0001ed28();
};

struct Listener_001c6a94 : B_0001ed28 {
    SoundList sounds;           /* 0x3c */
    ~Listener_001c6a94();
};

Listener_001c6a94::~Listener_001c6a94()
{
    vptr = DAT_003b258c;
    FUN_001c1a28(DAT_003eaad8);
}

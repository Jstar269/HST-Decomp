/* HSTMATCH module=hstp_trans_main.prx start=0x001c6940 end=0x001c69e4 symbol=__dt__13SoundRequestsFv lang=c++ */
/* Ghidra pseudocode (hstgen.py tag q2) corrected by an AI agent (Claude Code, claude-opus-5-6): written as the destructor of a class over the sound list of 0x001b8da8; exact match verified; names and types await human review. */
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
extern char DAT_003eaad8[];
void FUN_001c0454(char *sound, int mode);
void FUN_001c6a18(void *self);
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

/* The sound list with a state; its constructor is 0x001b8bfc. */
struct SoundRequests : SoundList {
    char unk0c;
    int unk10;
    ~SoundRequests();
};

SoundRequests::~SoundRequests()
{
    FUN_001c6a18(this);
}

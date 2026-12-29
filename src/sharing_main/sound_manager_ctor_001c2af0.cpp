/* HSTMATCH module=hstp_trans_main.prx start=0x001c2af0 end=0x001c2cb8 symbol=__ct__12SoundManagerFv lang=c++ */
/* Reconstruction by an AI agent (lane p4, Claude Sonnet 5.6) from an earlier draft (lane sn2), corrected against the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): a record is set up by its own Init(), and the entry list has a constructor of its own; exact match verified; names and types await human review. */

/* the list's inline operations are expanded into the constructor */
#pragma inline_depth(8)

/* The game's common base object; its constructor is at 0x0001ec44. */
struct DrawNode {
    DrawNode();
    virtual ~DrawNode();
    char unk04[0x38];
};

struct ListLink {
    ListLink *prev;          /* 0x00 */
    ListLink *next;          /* 0x04 */
};

/* A position in a list. It has a copy constructor, so it is passed by address. */
struct ListIterator {
    ListLink *link;
    ListIterator(ListLink *at) : link(at) {}
    ListIterator(const ListIterator &from) : link(from.link) {}
};

/* Doubly linked list with its own end link. */
struct LinkList {
    int count;               /* 0x00 */
    ListLink last;           /* 0x04 the end link, closes the ring */

    void Init();                                                 /* empties the list */
    ListIterator Erase(ListIterator from, ListIterator to);      /* removes and frees [from, to) */
    ListIterator Begin() { return ListIterator(last.next); }
    ListIterator End() { return ListIterator(&last); }
    void Clear() { Erase(Begin(), End()); }
};

/* The list with a flag; it empties itself on construction. */
struct EntryList : public LinkList {
    char unk0c;              /* 0x0c */

    EntryList()
    {
        Init();
        unk0c = 0;
        Clear();
    }
    ~EntryList();
};

/* Second base of the sound manager: the list of its entries. */
struct SoundEntries {
    EntryList entries;       /* 0x00 */
};

struct SoundRecord {
    short unk00;
    short unk02;
    short unk04;
    void Init() { unk00 = 0; unk02 = 2; unk04 = 0; }
};

struct SoundDevice;

extern "C" {
extern SoundDevice *DAT_003eaad8;
void FUN_001c1978(SoundDevice **device, int value);   /* stores a byte in the device object */
}

class SoundManager : public DrawNode, public SoundEntries {
public:
    SoundManager();
    virtual ~SoundManager();
    void ResetRequests();

    int unk4c, unk50, unk54, unk58;
    int *channelIds;            /* 0x5c four ids, -1 when empty */
    char *channelFlags;         /* 0x60 */
    int unk64, unk68, unk6c;
    char unk70, unk71;
    int unk74;
    char unk78, unk79, unk7a, unk7b;
    int unk7c, unk80, unk84;
    char unk88[8];
    char unk90, unk91, unk92, unk93, unk94;
    char requests[11];          /* 0x95 cleared by ResetRequests */
    SoundRecord *records[18];   /* 0xa0 */
    int unke8, unkec;
    LinkList queue;             /* 0xf0 */
};

/* Constructor of the sound manager: empties both lists, allocates the four channel entries and the 18 records. */
SoundManager::SoundManager() : unk74(0)
{
    int i;

    queue.Init();
    unk4c = -1;
    unk50 = -1;
    unk54 = -1;
    unk58 = -1;
    channelIds = new int[4];
    channelFlags = new char[4];
    for (i = 0; i < 4; i++) {
        channelIds[i] = -1;
        channelFlags[i] = 0;
    }
    unk64 = -1;
    unk68 = -1;
    unk6c = 0;
    unk70 = 0;
    unk71 = 0;
    unk78 = 1;
    unk79 = 1;
    unk7a = 1;
    unk7b = 0;
    unk7c = 0;
    unk80 = 0;
    unk84 = 0;
    unk90 = 0;
    unk91 = 0;
    unk92 = 0;
    unk93 = 0;
    unk94 = 0;
    ResetRequests();
    for (i = 0; i < 18; i++) {
        records[i] = new SoundRecord;
        records[i]->Init();
    }
    unke8 = 0xd0;
    unkec = 0xd0;
    queue.Clear();
    FUN_001c1978(&DAT_003eaad8, 1);
}

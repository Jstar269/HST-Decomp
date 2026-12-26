/* HSTMATCH module=hstp_trans_main.prx start=0x001dbc7c end=0x001dbdc4 symbol=DeleteNpc__10NpcManagerFP3Npc lang=c++ */
/* Twin of src/eboot/npc_manager_delete_001cd5a0.cpp with the Sharing module's addresses; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane p4, Claude Sonnet 5.6); exact match verified; names and types await human review. MATCH-PENDING matching idiom: the erase tag comes first by reference, the clearing is split into two inline helpers */

/* the vector helpers are expanded into the caller */
#pragma inline_depth(8)

struct Npc {
    virtual ~Npc();
};

/* Iterator of a vector of NPC pointers. It has no constructor, so copies go through the FPU. */
struct NpcIter {
    Npc **at;
    NpcIter &operator++() { ++at; return *this; }
};
inline bool operator==(const NpcIter &a, const NpcIter &b) { return a.at == b.at; }
inline bool operator!=(const NpcIter &a, const NpcIter &b) { return !(a == b); }
inline Npc *&operator*(const NpcIter &it) { return *it.at; }

struct EraseTag {};

extern "C" {
/* remove_copy: copies [first, last) to out without the entries equal to value */
NpcIter FUN_001dc04c(NpcIter first, NpcIter last, NpcIter out, Npc *const &value);
/* moves the tail of the vector down over [first, last) */
void FUN_001dbfb8(void *vector, Npc **first, Npc **last, EraseTag);
extern void *DAT_003f3610;           /* the lobby's current mode object */
void FUN_002350e0(void *mode, int);
}

inline NpcIter Find(NpcIter first, NpcIter last, Npc *const &value)
{
    while (first != last && !(*first == value))
        ++first;
    return first;
}

/* std::remove: returns the new end of the kept entries. */
inline Npc **Remove(NpcIter first, NpcIter last, Npc *const &value)
{
    first = Find(first, last, value);
    NpcIter next = first;
    return (first == last ? first : FUN_001dc04c(++next, last, first, value)).at;
}

struct NpcVector {
    Npc **data;          /* 0x00 */
    int size;            /* 0x04 */
    int capacity;        /* 0x08 */
    NpcIter begin() { NpcIter it; it.at = data; return it; }
    NpcIter end() { NpcIter it; it.at = data + size; return it; }
    void erase(const EraseTag &tag, Npc **first, NpcIter last) { FUN_001dbfb8(this, first, last.at, tag); }
};

/* Sets the entry to null unless the search ran to the end. */
inline void ClearFound(NpcVector &vector, NpcIter found)
{
    if (found != vector.end())
        *found = 0;
}

inline void ClearFirst(NpcVector &vector, NpcIter first, NpcIter last, Npc *const &value)
{
    while (first != last && !(*first == value))
        ++first;
    ClearFound(vector, first);
}

struct NpcManager {
    char unk00[0x40];
    NpcVector npcs;          /* 0x40 the live NPCs */
    NpcVector entries;       /* 0x4c the same objects by entry: a slot is cleared, not removed */
    void DeleteNpc(Npc *npc);
};

/* Takes the NPC out of both vectors and deletes it. */
void NpcManager::DeleteNpc(Npc *npc)
{
    if (npc != 0) {
        npcs.erase(EraseTag(), Remove(npcs.begin(), npcs.end(), npc), npcs.end());
        ClearFirst(entries, entries.begin(), entries.end(), npc);
        if (npc != 0) {
            delete npc;
            npc = 0;
        }
        FUN_002350e0(DAT_003f3610, 0);
    }
}

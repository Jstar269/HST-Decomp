/* HSTMATCH module=hstp_trans_main.prx start=0x001dbc7c end=0x001dbdc4 symbol=DeleteNpc__10NpcManagerFP3Npc lang=c++ */
/* Reconstruction by an AI agent (port of src/eboot/npc_manager_delete_001cd5a0.cpp, addresses substituted), corrected by an AI agent (Claude Code, claude-opus-5-6): the erase calls and the search are written as in hst/target_list.h, whose vector is the same one; exact match verified; names and types await human review. MATCH-PENDING matching idiom: clear() writes the search loop of Find() out again and is split into two functions, and the first iterator of erase() is taken apart by its caller (Find() in clear(), or two iterators for erase(), do not match). */
/* Takes a lobby character out of its manager. Names provisional. */
#pragma inline_depth(8)

struct Npc {
    virtual ~Npc();
};

/* Iterator of a vector of NPC pointers. */
struct NpcIter {
    Npc **at;
    NpcIter() {}
    NpcIter(Npc **p) : at(p) {}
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

inline NpcIter Find(NpcIter first, const NpcIter &last, Npc *const &value)
{
    while (first != last && !(*first == value))
        ++first;
    return first;
}

/* std::remove: returns the new end of the kept entries. */
inline NpcIter Remove(NpcIter first, NpcIter last, Npc *const &value)
{
    first = Find(first, last, value);
    NpcIter next = first;
    return first == last ? first : FUN_001dc04c(++next, last, first, value);
}

struct NpcVector {
    Npc **data;          /* 0x00 */
    int size;            /* 0x04 */
    int capacity;        /* 0x08 */
    NpcIter begin() { return NpcIter(data); }
    NpcIter end() { return NpcIter(data + size); }
    void erase(Npc **first, NpcIter last) { erase(first, last.at); }
    void erase(Npc **first, Npc **last) { FUN_001dbfb8(this, first, last, EraseTag()); }
    /* A found entry is set to null; the end of the search is left alone. */
    void clear(NpcIter it)
    {
        if (it != end())
            *it = 0;
    }
    void clear(NpcIter first, NpcIter last, Npc *const &value)
    {
        while (first != last && !(*first == value))
            ++first;
        clear(first);
    }
};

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
        npcs.erase(Remove(npcs.begin(), npcs.end(), npc).at, npcs.end());
        entries.clear(entries.begin(), entries.end(), npc);
        if (npc != 0) {
            delete npc;
            npc = 0;
        }
        FUN_002350e0(DAT_003f3610, 0);
    }
}

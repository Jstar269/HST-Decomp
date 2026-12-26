/* HSTMATCH module=EBOOT.BIN start=0x0020edac end=0x0020f048 symbol=FUN_0020edac lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6; started from the near-miss wip draft); exact match verified; names and types await human review. */
/* Collects the actions of one mode that the AI player may choose now. An excluded action is left out; one that its level
   allows counts once, and once more for every time it is in the extra list. Returns how many there are. */
struct Action {
    short id;
    short mode;
    short minLevel[4];
};
template <class T> struct Vector {
    T *data;
    unsigned count;
    unsigned capacity;
    unsigned Size() const { return count; }
    T &operator[](int i) { return data[i]; }
};
struct Param {
    char pad00[0x14];
    signed char level;          /* 0x14 */
};
struct Player {
    char pad000[0x158];
    int unk158;                 /* 0x158 */
};
typedef int (*Predicate)(Player *, int id);
extern "C" {
Param *FUN_000b3c68(Player *);
int FUN_0020b62c(Player *);
}
extern "C" int FUN_0020edac(Player *self, Action **actions, int mode, Vector<Action> *items, Vector<short> *extra,
                            Vector<short> *exclude, Predicate pred)
{
    int actionNum = 0;
    int kind = FUN_000b3c68(self)->level - 1;
    int level = FUN_0020b62c(self);
    for (unsigned i = 0; i < items->Size(); i++) {
        Action *action = &(*items)[i];
        int id = action->id;
        bool ok = true;
        for (unsigned j = 0; j < exclude->Size(); j++) {
            if (id == (*exclude)[j]) {
                ok = false;
                break;
            }
        }
        if (ok && action->mode == mode && pred(self, id)) {
            int count = 0;
            if (self->unk158 == 0) {
                if (level >= action->minLevel[kind])
                    count++;
            }
            for (unsigned j = 0; j < extra->Size(); j++) {
                if (id == (*extra)[j])
                    count++;
            }
            for (int j = 0; j < count; j++) {
                actions[actionNum] = action;
                actionNum++;
            }
        }
    }
    return actionNum;
}

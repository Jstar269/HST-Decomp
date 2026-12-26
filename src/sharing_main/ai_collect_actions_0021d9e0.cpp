/* HSTMATCH module=hstp_trans_main.prx start=0x0021d9e0 end=0x0021dbd8 symbol=FUN_0021d9e0 lang=c++ */
/* Reconstruction by an AI agent: port of ai_collect_actions_0020edac.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern const char DAT_003978bc[];     /* "assertion "%s" failed: file "%s", line %d\n" */
extern const char DAT_00397c94[];     /* "actionNum < 256" */
extern const char DAT_003978fc[];     /* "PlayerAI.cpp" */
void FUN_002164c4(const char *, ...);
Param *FUN_000b6e80(Player *);
int FUN_0021a14c(Player *);
}

/* Assertion of the debug build: prints the text and hangs. */
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_002164c4(DAT_003978bc, text, DAT_003978fc, line); for (;;) {} } } while (0)
extern "C" int FUN_0021d9e0(Player *self, Action **actions, int mode, Vector<Action> *items, Vector<short> *extra,
                            Vector<short> *exclude, Predicate pred)
{
    int actionNum = 0;
    int kind = FUN_000b6e80(self)->level - 1;
    int level = FUN_0021a14c(self);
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
            HST_ASSERT(actionNum < 256, DAT_00397c94, 3288);
                actions[actionNum] = action;
                actionNum++;
            }
        }
    }
    return actionNum;
}

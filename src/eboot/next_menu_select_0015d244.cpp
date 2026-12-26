/* HSTMATCH module=EBOOT.BIN start=0x0015d244 end=0x0015d3fc symbol=FUN_0015d244 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane fm8); exact match verified; names and types await human review. */
/* Chooses the menu that follows the pause menu from the picked entry and the state of the running session. */
enum { PICK_FIRST = 42, PICK_SECOND = 49 };
struct Session {
    char pad00[0x517];
    unsigned char replay;   /* 0x0517 */
    char pad518[0x8178 - 0x518];
    int step;               /* 0x8178 */
    int phase;              /* 0x817c */
    char pad8180[0x8198 - 0x8180];
    unsigned char ended;    /* 0x8198 */
    bool IsReady() const { if (phase == 1 && step == 1) return true; return false; }
    bool IsReplayOver() const { if (ended && replay) return true; return false; }
};
struct Game {
    char pad00[0xa0];
    Session *session;       /* 0xa0 */
};
struct Profile {
    char pad00[0x45];
    unsigned char locked;   /* 0x45 */
};
extern "C" {
extern int DAT_002dcc1c;
extern Game *DAT_003386b0;
extern Profile *DAT_00338b44;
extern unsigned char DAT_00340408;
}
static inline void SetNext(int menu) { DAT_002dcc1c = menu; }

extern "C" void FUN_0015d244(int pick, int cancelled)
{
    DAT_00340408 = 0;
    bool ready = false;
    bool replay_over = false;
    if (DAT_003386b0 != 0 && DAT_003386b0->session != 0) {
        const Session *session = DAT_003386b0->session;
        ready = session->IsReady();
        replay_over = session->IsReplayOver();
    }
    if (cancelled) {
        SetNext(30);
    } else if (replay_over) {
        SetNext(29);
    } else if (ready) {
        bool open = false;
        if (DAT_00338b44 != 0)
            open = !DAT_00338b44->locked;
        switch (pick) {
        case PICK_FIRST:
            SetNext(open ? 38 : 37);
            break;
        case PICK_SECOND:
            SetNext(open ? 45 : 44);
            break;
        case 0:
            SetNext(3);
            break;
        default:
            SetNext(30);
            break;
        }
    } else {
        switch (pick) {
        case PICK_FIRST:
            SetNext(32);
            break;
        case PICK_SECOND:
            SetNext(43);
            break;
        case 0:
            SetNext(30);
            break;
        default:
            SetNext(30);
            break;
        }
    }
}

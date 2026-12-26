/* HSTMATCH module=hstp_trans_main.prx start=0x00125480 end=0x00125680 symbol=FUN_00125480 lang=c++ rodata=0x002d16a0 */
/* Clone of src/eboot/score_event_0011a2ac.cpp (hstclone.py tag r25e): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane sn6); exact match verified; names and types await human review. */
/* Records a scoring event: picks the points for the kind (whether it counts for the current player or the other
   one), queues them for display and, while the kind is enabled, adds them to the total and its counter. */
enum { KIND_COUNT = 11, MODE_FINAL = 7 };
struct Match {
    char pad00[0x50];
    int unk50;
    char pad54[0x98 - 0x54];
    int player;                 /* 0x98 */
    int side;                   /* 0x9c */
};
struct Court {
    char pad00[0x234];
    int player;                 /* 0x234 */
};
struct Game {
    char pad00[0x3c];
    int mode;                   /* 0x3c */
    char pad40[0x88 - 0x40];
    Court *court;               /* 0x88 */
};
struct Event {
    int kind;
    int amount;
    float time;
};
struct EventQueue;
struct Score {
    char pad00[0xf4];
    int total[4];               /* 0x0f4 */
    int count[4][2][KIND_COUNT]; /* 0x104 */
    bool enabled[12];           /* 0x264 */
    int amounts[2][KIND_COUNT]; /* 0x270 */
    char pad2c8[0x2cc - 0x2c8];
    int player;                 /* 0x2cc */
    int side;                   /* 0x2d0 */
    char pad2d4[0x2dd - 0x2d4];
    bool active;                /* 0x2dd */
    char pad2de[0x2e0 - 0x2de];
    int queue[1];               /* 0x2e0 */
};
extern "C" {
extern Match *DAT_003e1e84;
extern Game *DAT_003e19f0;
extern const int DAT_00380c60;
void FUN_00127c74(void *queue, const Event *event);
}
template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }

extern "C" void FUN_00125480(float time, Score *self, int kind)
{
    if (!self->active)
        return;
    int player = self->player;
    int current = DAT_003e1e84->player;
    int side = DAT_003e1e84->side != 0;
    int same = false;
    if (current < 0)
        current = DAT_003e1e84->unk50;
    int mode;
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
        same = self->side == side;
        if (same && player != current)
            return;
        break;
    case 7:
        same = player == current;
        break;
    case 4:
    case 5:
    case 6:
        same = self->side == side;
        break;
    case 8:
    case 9:
    case 10:
        mode = DAT_003e19f0->mode;
        if (mode == MODE_FINAL)
            current = DAT_003e19f0->court->player;
        self->enabled[kind] = !(mode == MODE_FINAL);
        same = player == current;
        break;
    }
    int amount = self->amounts[!same][kind];
    if (amount != 0) {
        Event event;
        event.kind = kind;
        event.amount = amount;
        event.time = time;
        FUN_00127c74(self->queue, &event);
        if (self->enabled[kind]) {
            self->enabled[kind] = false;
            self->total[player] = Max(self->total[player] + amount, DAT_00380c60);
            self->count[same ? 0 : 1][same ? 0 : 1][kind]++;
        }
    }
}

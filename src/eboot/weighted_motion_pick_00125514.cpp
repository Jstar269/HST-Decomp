/* HSTMATCH module=EBOOT.BIN start=0x00125514 end=0x00125750 symbol=FUN_00125514 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane fm8); exact match verified; names and types await human review. */
/* Picks a reaction motion for the scene by weighted chance; returns its index or -1. */
enum { MOTION_COUNT = 224, MAX_PICKS = 32, ANY_SCENE = 16 };
struct Motion {
    char pad00[0x34];
    int weight;             /* 0x34 */
    int condition_a;        /* 0x38 */
    int condition_b;        /* 0x3c */
    char pad40[0x50 - 0x40];
    signed char group;      /* 0x50 */
    signed char scene_a;    /* 0x51 */
    signed char scene_b;    /* 0x52 */
    char pad53[0x58 - 0x53];
};
struct Game;
extern "C" {
extern Motion DAT_0033b584[MOTION_COUNT];
extern unsigned int DAT_00310fc8;
extern Game *DAT_00340284;
int FUN_00131b54(Game *game, int scene, int condition);
}
static inline int Random()
{
    DAT_00310fc8 = DAT_00310fc8 * 0x343fd + 0x269ec3;
    return (DAT_00310fc8 >> 16) & 0x7fff;
}
static inline int Weight(unsigned i) { return DAT_0033b584[i].weight; }
extern "C" int FUN_00125514(void *self, int scene, int second)
{
    int picked = -1;
    int ids[MAX_PICKS] = {0};
    int weights[MAX_PICKS] = {0};
    int total = 0;
    bool any_group = scene > 10 && scene < 16;
    if (scene == ANY_SCENE && second != 0)
        return -1;
    int count = 0;
    for (int i = 0; i < MOTION_COUNT; i++) {
        const Motion &m = DAT_0033b584[i];
        int scene_a = m.scene_a;
        if (scene_a == scene || m.scene_b == scene || scene == ANY_SCENE) {
            if (m.group == (second != 0 ? 3 : 4) || any_group) {
                if (FUN_00131b54(DAT_00340284, scene_a, m.condition_a) != 0
                    && FUN_00131b54(DAT_00340284, m.scene_b, m.condition_b) != 0) {
                    int weight = Weight(i);
                    ids[count] = i;
                    weights[count] = weight;
                    count++;
                    total += weight;
                }
            }
        }
    }
    if (total <= 0)
        return -1;
    int roll = Random() % total;
    for (int i = 0; i < count; i++) {
        if (roll < weights[i]) {
            picked = ids[i];
            break;
        }
        roll -= weights[i];
    }
    return picked;
}

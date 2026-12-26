/* HSTMATCH module=hstp_trans_main.prx start=0x001306e8 end=0x00130958 symbol=FUN_001306e8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224p1, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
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
extern const char DAT_003811cc[];
extern const char DAT_003811f8[];
extern const char DAT_00381204[];
void FUN_00130958(const char *, ...);
extern Motion DAT_003e48c4[MOTION_COUNT];
extern unsigned int DAT_003ba2c8;
extern Game *DAT_003e95c4;
int FUN_0013d10c(Game *game, int scene, int condition);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00130958(DAT_003811cc, txt, DAT_00381204, line); for (;;) {} } } while (0)

static inline int Random()
{
    DAT_003ba2c8 = DAT_003ba2c8 * 0x343fd + 0x269ec3;
    return (DAT_003ba2c8 >> 16) & 0x7fff;
}
static inline int Weight(unsigned i) { return DAT_003e48c4[i].weight; }
extern "C" int FUN_001306e8(void *self, int scene, int second)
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
        const Motion &m = DAT_003e48c4[i];
        int scene_a = m.scene_a;
        if (scene_a == scene || m.scene_b == scene || scene == ANY_SCENE) {
            if (m.group == (second != 0 ? 3 : 4) || any_group) {
                if (FUN_0013d10c(DAT_003e95c4, scene_a, m.condition_a) != 0
                    && FUN_0013d10c(DAT_003e95c4, m.scene_b, m.condition_b) != 0) {
                    int weight = Weight(i);
                    ids[count] = i;
                    weights[count] = weight;
                    count++;
                    total += weight;
                }
            }
        }
    }
    HST_ASSERT(count < MAX_PICKS, DAT_003811f8, 1313);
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

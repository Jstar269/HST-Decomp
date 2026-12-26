/* HSTMATCH module=hstp_trans_main.prx start=0x0021d7b4 end=0x0021d9e0 symbol=FUN_0021d7b4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s2, Sonnet 5.6); exact match verified; names and types await human review. */
struct Param { char pad[0x98]; float aggression; };
struct Action { short id; char pad[8]; short sub; };
struct Player;
extern "C" {
Param *FUN_0022492c(Player *p);
Param *FUN_002248ac(Player *p);
unsigned int FUN_0001342c(void);
int FUN_0021d9e0(Player *p, Action **out, bool special, int a, int b, int c, int d);
void FUN_002164c4(const char *fmt, ...);
extern const float DAT_00397c80;
extern const char DAT_003978bc[], DAT_00397c84[], DAT_003978fc[];
}
inline float Max(const float &a, const float &b) { return a > b ? a : b; }
inline float Rand01() { return (float)(int)(FUN_0001342c() & 0xfffff800) * 4.656613e-10f; }
inline bool Chance(float p) { return Rand01() < p; }
inline float Range(float lo, float hi) { return lo + (float)(int)(FUN_0001342c() & 0xfffff800) * ((hi - lo) * 4.656613e-10f); }
extern "C" void FUN_0021d7b4(Player *self, int *id, int *sub, int a, int b, int c, int d)
{
    Action *list[256];
    int num = 0;
    float base = FUN_0022492c(self)->aggression;
    float total = base + FUN_002248ac(self)->aggression;
    float rate = Max(DAT_00397c80, total);
    bool special = Chance(rate * 0.01f);
    if (special == 1)
        num = FUN_0021d9e0(self, list, special, a, b, c, d);
    if (num == 0)
        num = FUN_0021d9e0(self, list, 0, a, b, c, d);
    if (!(num > 0)) {
        FUN_002164c4(DAT_003978bc, DAT_00397c84, DAT_003978fc, 3217);
        for (;;) {}
    }
    int index = (int)(num * Rand01());
    *id = list[index]->id;
    *sub = list[index]->sub;
    if (*sub == 0)
        *sub = (int)Range(1.0f, 6.0f);
}

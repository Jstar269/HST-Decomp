/* HSTMATCH module=EBOOT.BIN start=0x0024e30c end=0x0024e6a0 symbol=FUN_0024e30c lang=c++ data=0x002fbf00 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. Data: its string literals (8 strings, 0x002fbf00-0x002fbfb9) are defined in place and placed with data= (tools/hstdatapool.py); before, the source named them through address externs. */
#define MAX_NPCS 256
#define NPC_STATE_POOLED 0         /* state 0: goes to the fallback pool */
#define NPC_STATE_LIMITED_MAX 10   /* states 1..10: listed when the per-state check passes */
#define NPC_STATE_ALWAYS_LISTED 99 /* state 99: always listed */
#define SPOT_MIN_SCORE 4           /* minimum result of the per-spot check */

struct Npc {
    char pad0[0x20];
    unsigned short id;
    unsigned short sub;
    char pad24[0x12];
    short x;
    short y;
    char pad3a[0x16];
    short state;
};
/* Spot record: position at +0x36. */
struct Spot {
    char pad[0x36];
    short x;
    short y;
};
inline void *operator new[](unsigned, void *p) { return p; }
extern "C" {
extern unsigned DAT_00310fc8;
int FUN_001930a8(void);
Npc *FUN_00192fd0(int);
unsigned char FUN_0022c988(int);
int FUN_0019319c(void);
Spot *FUN_001930c4(int);
int FUN_0022ab44(int, int, int);
void FUN_0019335c(Npc **, Npc **, Spot *);
void FUN_0024e6a0(const char *, ...);
void FUN_0001cfa4(unsigned *, int, int);
}
/* Entry of the sort array: sort key and the id it stands for (both set to the NPC id). */
struct SortEntry {
    unsigned key;
    unsigned id;
};

extern "C" Npc *FUN_0024e30c(unsigned want)
{
    Npc *chosen[MAX_NPCS];
    Npc *pool[MAX_NPCS];
    SortEntry entries[MAX_NPCS];
    Npc *who[2];
    int count = 0;
    int npool = 0;
    for (int i = 0; i < MAX_NPCS; i++) {
        chosen[i] = 0;
        pool[i] = 0;
    }
    int n = FUN_001930a8();
    for (int i = 0; i < n; i++) {
        Npc *p = FUN_00192fd0(i);
        if (p) {
            int st = p->state;
            unsigned char ok = 0;
            if (st >= 0) {
                if (st == NPC_STATE_POOLED) {
                    pool[npool++] = p;
                } else if (st <= NPC_STATE_LIMITED_MAX) {
                    ok = FUN_0022c988(st - 1);
                } else if (st == NPC_STATE_ALWAYS_LISTED) {
                    ok = 1;
                }
            }
            if (ok) {
                chosen[count] = p;
                entries[count].key = p->id;
                entries[count].id = p->id;
                count++;
            }
        }
    }
    int m = FUN_0019319c();
    for (int i = 0; i < m; i++) {
        Spot *s = FUN_001930c4(i);
        if (s && FUN_0022ab44(s->x, s->y, 0) >= SPOT_MIN_SCORE) {
            new (who) char[8]();
            FUN_0019335c(&who[0], &who[1], s);
            for (int j = 0; j < npool; j++) {
                if ((who[0] && who[0] == pool[j]) || (who[1] && who[1] == pool[j])) {
                    chosen[count] = pool[j];
                    Npc *p = pool[j];
                    pool[j] = 0;
                    entries[count].key = p->id;
                    entries[count].id = p->id;
                    count++;
                }
            }
        }
    }
    FUN_0024e6a0("\n");
    FUN_0024e6a0("******** ExhibitionRandomNpc Calc Start. ********\n");
    FUN_0001cfa4((unsigned *)entries, 0, count - 1);
    FUN_0024e6a0("npcList = {");
    for (int i = 0; i < count; i++)
        FUN_0024e6a0("%03d,", entries[i].id);
    FUN_0024e6a0("};\n");
    FUN_0024e6a0("ListLength = %d\n", count);
    FUN_0024e6a0("\n");
    Npc *r;
    do {
        DAT_00310fc8 = DAT_00310fc8 * 0x343fd + 0x269ec3; /* linear congruential step */
        r = chosen[(int)((DAT_00310fc8 >> 16) & 0x7fff) % count];
        if (!want)
            break;
    } while (want == r->id);
    FUN_0024e6a0("Calc Result Is = [Npc_%03d_%02d].\n", r->id, r->sub);
    FUN_0024e6a0("******** ExhibitionRandomNpc Calc End. ********\n");
    FUN_0024e6a0("\n");
    return r;
}

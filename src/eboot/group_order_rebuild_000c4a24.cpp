/* HSTMATCH module=EBOOT.BIN start=0x000c4a24 end=0x000c4ba0 symbol=FUN_000c4a24 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane fm5); exact match verified; names and types await human review. */
/* Numbers the players group by group: each player's place in the order, and each group's first place and size. */
enum { MAX_PLAYERS = 4 };
extern int DAT_002d5ae8[MAX_PLAYERS];
extern int DAT_002d5af8[MAX_PLAYERS];
extern int DAT_002d5b08[MAX_PLAYERS];
extern int DAT_00338af4[MAX_PLAYERS];
extern unsigned char DAT_003417b8;
extern "C" void FUN_000c48ec();

extern "C" void FUN_000c4a24()
{
    FUN_000c48ec();
    int players = DAT_003417b8 == 0 ? 2 : 4;
    for (int i = 0; i < players; i++)
        DAT_002d5af8[i] = -1;
    int next = 0;
    for (int group = 0; group < players; group++) {
        int first = next;
        int members = 0;
        for (int i = 0; i < players; i++) {
            int own_group = DAT_002d5ae8[i];
            if (own_group == group) {
                DAT_002d5af8[i] = next;
                next++;
                members++;
            }
        }
        if (members > 0) {
            DAT_002d5b08[group] = first;
            DAT_00338af4[group] = members;
        } else {
            DAT_002d5b08[group] = -1;
            DAT_00338af4[group] = 0;
        }
    }
}

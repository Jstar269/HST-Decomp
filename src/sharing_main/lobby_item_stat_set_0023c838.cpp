/* HSTMATCH module=hstp_trans_main.prx start=0x0023c838 end=0x0023c928 symbol=FUN_0023c838 lang=c++ */
/* Reconstruction by an AI agent from src/eboot/write_cell_c_0022ca9c.c and the disassembly (lane agy1224p5, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Sets one item state of a lobby room. */

struct LobbySaveData {
    char pad0000[0x8d10];
    signed char lobbyItemStat[10][6][16];
};

struct SaveData {
    char pad0000[0x3500];
    LobbySaveData lobby;
};

extern "C" {
extern SaveData *DAT_003ea8e8;
extern const char DAT_0039af44[];
extern const char DAT_0039afa8[];
extern const char DAT_0039b2f8[];
extern const char DAT_0039b330[];
extern const char DAT_0039b36c[];
void FUN_00239f10(const char *, ...);
}

#define BULK_OF(a) (sizeof(a) / sizeof((a)[0]))
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, text, DAT_0039afa8, line); for (;;) {} } } while (0)

static inline LobbySaveData *LSD(void)
{
    return &DAT_003ea8e8->lobby;
}

extern "C" void FUN_0023c838(int lobbyID, int roomID, int index, signed char v)
{
    HST_ASSERT(0 <= lobbyID && lobbyID < BULK_OF(LSD()->lobbyItemStat), DAT_0039b2f8, 815);
    HST_ASSERT(0 <= roomID && roomID < BULK_OF(LSD()->lobbyItemStat[0]), DAT_0039b330, 816);
    HST_ASSERT(0 <= index && index < BULK_OF(LSD()->lobbyItemStat[0][0]), DAT_0039b36c, 817);
    LSD()->lobbyItemStat[lobbyID][roomID][index] = v;
}

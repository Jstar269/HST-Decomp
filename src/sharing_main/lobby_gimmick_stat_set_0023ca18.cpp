/* HSTMATCH module=hstp_trans_main.prx start=0x0023ca18 end=0x0023cb4c symbol=FUN_0023ca18 lang=c++ */
/* Reconstruction by an AI agent from src/eboot/write_table_byte_0022cb04.c and the disassembly (lane agy1224p5, Gemini 4 Neon, medium); exact match verified; names and types await human review. */
/* Sets one gimmick state of a lobby room. */

struct LobbySaveData {
    char pad0000[0x8d10];
    signed char lobbyItemStat[10][6][16];
    signed char lobbyGimmickStat[10][6][8][8];
};

struct SaveData {
    char pad0000[0x3500];
    LobbySaveData lobby;
};

extern "C" {
extern SaveData *DAT_003ea8e8;
extern const char DAT_0039af44[];
extern const char DAT_0039afa8[];
extern const char DAT_0039b3a8[];
extern const char DAT_0039b3e4[];
extern const char DAT_0039b420[];
extern const char DAT_0039b45c[];
void FUN_00239f10(const char *, ...);
}

#define BULK_OF(a) (sizeof(a) / sizeof((a)[0]))
#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, text, DAT_0039afa8, line); for (;;) {} } } while (0)

static inline LobbySaveData *LSD(void)
{
    return &DAT_003ea8e8->lobby;
}

extern "C" void FUN_0023ca18(int lobbyID, int roomID, int main, int sub, signed char v)
{
    HST_ASSERT(0 <= lobbyID && lobbyID < BULK_OF(LSD()->lobbyGimmickStat), DAT_0039b3a8, 831);
    HST_ASSERT(0 <= roomID && roomID < BULK_OF(LSD()->lobbyGimmickStat[0]), DAT_0039b3e4, 832);
    HST_ASSERT(0 <= main && main < BULK_OF(LSD()->lobbyGimmickStat[0][0]), DAT_0039b420, 833);
    HST_ASSERT(0 <= sub && sub < BULK_OF(LSD()->lobbyGimmickStat[0][0][0]), DAT_0039b45c, 834);
    LSD()->lobbyGimmickStat[lobbyID][roomID][main][sub] = v;
}

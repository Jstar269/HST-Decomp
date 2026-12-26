/* HSTMATCH module=hstp_trans_main.prx start=0x0023c530 end=0x0023c5e0 symbol=FUN_0023c530 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h1, Gemini 4 Neon, high); exact match verified; names and types await human review. */

extern "C" {
extern void FUN_00239f10(...);
extern const char DAT_0039af44[];
extern const char DAT_0039b2c4[];
extern const char DAT_0039afa8[];
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, txt, DAT_0039afa8, line); for (;;) {} } } while (0)

struct LobbySave {
    char pad0000[0x8d00];
    unsigned char flags[16];
};

struct LobbyGame {
    char pad0000[0x3500];
    LobbySave save;
};

extern "C" LobbyGame *DAT_003ea8e8;

static inline LobbySave *GetLobbySave()
{
    return &DAT_003ea8e8->save;
}

static inline void SetLobbyFlag(int lobby_id, unsigned char mask)
{
    HST_ASSERT(lobby_id >= 0 && (unsigned)lobby_id < 16, DAT_0039b2c4, 30);
    GetLobbySave()->flags[lobby_id] |= mask;
}

extern "C" void FUN_0023c530(int lobby_id)
{
    SetLobbyFlag(lobby_id, 2);
    SetLobbyFlag(lobby_id, 4);
}

/* HSTMATCH module=hstp_trans_main.prx start=0x001cb80c end=0x001cc1a4 symbol=FUN_001cb80c lang=c++ helpers=FUN_001c9440__Fe@0x001c9440-0x001c946c */
/* Reconstruction by an AI agent: port of career_game_add_001bda24.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Adds one finished game to the player's career record: logs the numbers, adds them to the totals (each with its own
   limit) and stores the game in the ring of the last ten. The parameter names are the ones of the log text. */
struct GameResult {
    bool hasWin;                    /* 0x00 */
    bool hasLoss;                   /* 0x01 */
    char pad02[2];
    unsigned shotInNum;             /* 0x04 */
    unsigned wins;                  /* 0x08 */
    unsigned losses;                /* 0x0c */
    unsigned surfaces[3];           /* 0x10 */
    int unk1c;
    unsigned winnerNum;             /* 0x20 */
    unsigned serviceAceNum;         /* 0x24 */
    unsigned firstServeSuccess; /* 0x28 */
    unsigned firstServeNum; /* 0x2c */
    unsigned serviceGameSuccess; /* 0x30 */
    unsigned serviceGameNum; /* 0x34 */
    unsigned breakSuccess; /* 0x38 */
    unsigned breakChanceNum; /* 0x3c */
    unsigned foreHand; /* 0x40 */
    unsigned hardHit; /* 0x44 */
    unsigned shotMaru; /* 0x48 */
    unsigned netPlayNum; /* 0x4c */
    unsigned shotNum; /* 0x50 */
    unsigned serveNum; /* 0x54 */
    unsigned returnNum; /* 0x58 */
    unsigned outNum; /* 0x5c */
    unsigned netNum; /* 0x60 */
    unsigned doubleFaultNum; /* 0x64 */
    unsigned serveTurnNum; /* 0x68 */
    unsigned rankedWinnerNum;       /* 0x6c */
    unsigned rankedServiceAceNum;   /* 0x70 */
    unsigned rankedSmashAceNum;     /* 0x74 */
    unsigned rankedLoveGameNum;     /* 0x78 */
    unsigned rankedReturnAceNum;    /* 0x7c */
    unsigned shotBatu;              /* 0x80 */
    unsigned shotSankaku;           /* 0x84 */
    char pad88[0xa0 - 0x88];
};

enum {
    RECENT_GAMES = 10, SURFACES = 3, IMPACT_SHOTS = 19, COUNT_LIMIT = 9999, SHOT_LIMIT = 99999
};
#define TOTAL_LIMIT 0xf0000000u

struct CareerRecord {
    GameResult total;               /* 0x0000 */
    GameResult recent[RECENT_GAMES]; /* 0x00a0 */
    char pad6e0[0x2000 - 0x6e0];
    int cursor;                     /* 0x2000 */
    int impactShots[IMPACT_SHOTS];  /* 0x2004 */
    char pad2050[0x2088 - 0x2050];
    bool full;                      /* 0x2088 a total reached its limit */
    unsigned impactShotNum;         /* 0x208c */

    void AddTotal(unsigned &value, int count)
    {
        if (!full) {
            value += count;
            if (value > TOTAL_LIMIT) {
                value = TOTAL_LIMIT;
                full = true;
            }
        }
    }
};

extern "C" {
extern const char DAT_003919e8[];   /* "====== GAME RESULT ONE ===========\n" */
extern const char DAT_00391a0c[];   /* "p_surface=%d\n" */
extern const char DAT_00391a1c[];   /* "p_shotInNum=%d\n" */
extern const char DAT_00391a2c[];   /* "p_winnerNum=%d\n" */
extern const char DAT_00391a3c[];   /* "p_serviceAceNum=%d\n" */
extern const char DAT_00391a50[];   /* "p_firstServeSuccess=%d\n" */
extern const char DAT_00391a68[];   /* "p_firstServeNum=%d\n" */
extern const char DAT_00391a7c[];   /* "p_serviceGameSuccess=%d\n" */
extern const char DAT_00391a98[];   /* "p_serviceGameNum=%d\n" */
extern const char DAT_00391ab0[];   /* "p_breakSuccess=%d\n" */
extern const char DAT_00391ac4[];   /* "p_breakChanceNum=%d\n" */
extern const char DAT_00391adc[];   /* "p_foreHand=%d\n" */
extern const char DAT_00391aec[];   /* "p_hardHit=%d\n" */
extern const char DAT_00391afc[];   /* "p_shotMaru=%d\n" */
extern const char DAT_00391b0c[];   /* "p_shotBatu=%d\n" */
extern const char DAT_00391b1c[];   /* "p_shotSankaku=%d\n" */
extern const char DAT_00391b30[];   /* "p_netPlayNum=%d\n" */
extern const char DAT_00391b44[];   /* "p_shotNum=%d\n" */
extern const char DAT_00391b54[];   /* "p_serveNum=%d\n" */
extern const char DAT_00391b64[];   /* "p_returnNum=%d\n" */
extern const char DAT_00391b74[];   /* "p_outNum=%d\n" */
extern const char DAT_00391b84[];   /* "p_netNum=%d\n" */
extern const char DAT_00391b94[];   /* "p_doubleFaultNum=%d\n" */
extern const char DAT_00391bac[];   /* "p_serveTurnNum=%d\n" */
extern const char DAT_00391bc0[];   /* "p_smashAceNum=%d\n" */
extern const char DAT_00391bd4[];   /* "p_0GameNum=%d\n" */
extern const char DAT_00391be4[];   /* "p_returnAceNum=%d\n" */
extern const char DAT_00391bf8[];   /* "p_impactShotNum=%d\n" */
extern const char DAT_00391c0c[];   /* "p_impactShot%02d=%d\n" */
}

/* Debug log: empty in this build, but defined in the same file, so the callers keep their registers. */
static void FUN_001c9440(...)
{
}

static inline void AddCount(unsigned &value, int count)
{
    value += count;
    if (value > COUNT_LIMIT)
        value = COUNT_LIMIT;
}

static inline void AddShots(unsigned &value, int count)
{
    value += count;
    if (value > SHOT_LIMIT)
        value = SHOT_LIMIT;
}

extern "C" void FUN_001cb80c(CareerRecord *self, bool win, bool ranked, int surface, int shotInNum, int winnerNum,
                             int serviceAceNum, int firstServeSuccess, int firstServeNum, int serviceGameSuccess,
                             int serviceGameNum, int breakSuccess, int breakChanceNum, int foreHand, int hardHit,
                             int shotMaru, int shotBatu, int shotSankaku, int netPlayNum, int shotNum,
                             int serveNum, int returnNum, int outNum, int netNum, int doubleFaultNum,
                             int serveTurnNum, int smashAceNum, int loveGameNum, int returnAceNum,
                             int impactShotNum, const int *impactShots)
{
    FUN_001c9440(DAT_003919e8);
    FUN_001c9440(DAT_00391a0c, surface);
    FUN_001c9440(DAT_00391a1c, shotInNum);
    FUN_001c9440(DAT_00391a2c, winnerNum);
    FUN_001c9440(DAT_00391a3c, serviceAceNum);
    FUN_001c9440(DAT_00391a50, firstServeSuccess);
    FUN_001c9440(DAT_00391a68, firstServeNum);
    FUN_001c9440(DAT_00391a7c, serviceGameSuccess);
    FUN_001c9440(DAT_00391a98, serviceGameNum);
    FUN_001c9440(DAT_00391ab0, breakSuccess);
    FUN_001c9440(DAT_00391ac4, breakChanceNum);
    FUN_001c9440(DAT_00391adc, foreHand);
    FUN_001c9440(DAT_00391aec, hardHit);
    FUN_001c9440(DAT_00391afc, shotMaru);
    FUN_001c9440(DAT_00391b0c, shotBatu);
    FUN_001c9440(DAT_00391b1c, shotSankaku);
    FUN_001c9440(DAT_00391b30, netPlayNum);
    FUN_001c9440(DAT_00391b44, shotNum);
    FUN_001c9440(DAT_00391b54, serveNum);
    FUN_001c9440(DAT_00391b64, returnNum);
    FUN_001c9440(DAT_00391b74, outNum);
    FUN_001c9440(DAT_00391b84, netNum);
    FUN_001c9440(DAT_00391b94, doubleFaultNum);
    FUN_001c9440(DAT_00391bac, serveTurnNum);
    FUN_001c9440(DAT_00391bc0, smashAceNum);
    FUN_001c9440(DAT_00391bd4, loveGameNum);
    FUN_001c9440(DAT_00391be4, returnAceNum);
    FUN_001c9440(DAT_00391bf8, impactShotNum);
    for (int i = 0; i < IMPACT_SHOTS; i++)
        FUN_001c9440(DAT_00391c0c, i, impactShots[i]);
    if (win) {
        AddCount(self->total.wins, 1);
        self->total.hasWin = true;
    } else {
        AddCount(self->total.losses, 1);
        self->total.hasLoss = true;
    }
    if (surface >= 0 && surface < SURFACES)
        AddCount(self->total.surfaces[surface], 1);
    AddShots(self->total.shotInNum, shotInNum);
    AddShots(self->impactShotNum, impactShotNum);
    AddCount(self->total.winnerNum, winnerNum);
    AddCount(self->total.serviceAceNum, serviceAceNum);
    self->AddTotal(self->total.shotNum, shotNum);
    self->AddTotal(self->total.firstServeSuccess, firstServeSuccess);
    self->AddTotal(self->total.firstServeNum, firstServeNum);
    self->AddTotal(self->total.serviceGameSuccess, serviceGameSuccess);
    self->AddTotal(self->total.serviceGameNum, serviceGameNum);
    self->AddTotal(self->total.breakSuccess, breakSuccess);
    self->AddTotal(self->total.breakChanceNum, breakChanceNum);
    self->AddTotal(self->total.foreHand, foreHand);
    self->AddTotal(self->total.hardHit, hardHit);
    self->AddTotal(self->total.shotMaru, shotMaru);
    self->AddTotal(self->total.shotBatu, shotBatu);
    self->AddTotal(self->total.shotSankaku, shotSankaku);
    self->AddTotal(self->total.netPlayNum, netPlayNum);
    self->AddTotal(self->total.serveNum, serveNum);
    self->AddTotal(self->total.returnNum, returnNum);
    self->AddTotal(self->total.outNum, outNum);
    self->AddTotal(self->total.netNum, netNum);
    self->AddTotal(self->total.doubleFaultNum, doubleFaultNum);
    self->AddTotal(self->total.serveTurnNum, serveTurnNum);
    if (ranked) {
        AddCount(self->total.rankedWinnerNum, winnerNum);
        AddCount(self->total.rankedServiceAceNum, serviceAceNum);
        AddCount(self->total.rankedSmashAceNum, smashAceNum);
        AddCount(self->total.rankedLoveGameNum, loveGameNum);
        AddCount(self->total.rankedReturnAceNum, returnAceNum);
    }
    GameResult *game = &self->recent[self->cursor];
    game->winnerNum = winnerNum;
    game->serviceAceNum = serviceAceNum;
    game->firstServeSuccess = firstServeSuccess;
    game->firstServeNum = firstServeNum;
    game->serviceGameSuccess = serviceGameSuccess;
    game->serviceGameNum = serviceGameNum;
    game->breakSuccess = breakSuccess;
    game->breakChanceNum = breakChanceNum;
    game->foreHand = foreHand;
    game->hardHit = hardHit;
    game->shotMaru = shotMaru;
    game->shotBatu = shotBatu;
    game->shotSankaku = shotSankaku;
    game->netPlayNum = netPlayNum;
    game->shotNum = shotNum;
    game->serveNum = serveNum;
    game->returnNum = returnNum;
    game->outNum = outNum;
    game->netNum = netNum;
    game->doubleFaultNum = doubleFaultNum;
    game->serveTurnNum = serveTurnNum;
    if (++self->cursor >= RECENT_GAMES)
        self->cursor = 0;
    for (int i = 0; i < IMPACT_SHOTS; i++)
        self->impactShots[i] = self->impactShots[i] + impactShots[i];
}

/* HSTMATCH module=EBOOT.BIN start=0x001bda24 end=0x001be424 symbol=FUN_001bda24 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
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
extern const char DAT_002e9db0[];   /* "====== GAME RESULT ONE ===========\n" */
extern const char DAT_002e9dd4[];   /* "p_surface=%d\n" */
extern const char DAT_002e9de4[];   /* "p_shotInNum=%d\n" */
extern const char DAT_002e9df4[];   /* "p_winnerNum=%d\n" */
extern const char DAT_002e9e04[];   /* "p_serviceAceNum=%d\n" */
extern const char DAT_002e9e18[];   /* "p_firstServeSuccess=%d\n" */
extern const char DAT_002e9e30[];   /* "p_firstServeNum=%d\n" */
extern const char DAT_002e9e44[];   /* "p_serviceGameSuccess=%d\n" */
extern const char DAT_002e9e60[];   /* "p_serviceGameNum=%d\n" */
extern const char DAT_002e9e78[];   /* "p_breakSuccess=%d\n" */
extern const char DAT_002e9e8c[];   /* "p_breakChanceNum=%d\n" */
extern const char DAT_002e9ea4[];   /* "p_foreHand=%d\n" */
extern const char DAT_002e9eb4[];   /* "p_hardHit=%d\n" */
extern const char DAT_002e9ec4[];   /* "p_shotMaru=%d\n" */
extern const char DAT_002e9ed4[];   /* "p_shotBatu=%d\n" */
extern const char DAT_002e9ee4[];   /* "p_shotSankaku=%d\n" */
extern const char DAT_002e9ef8[];   /* "p_netPlayNum=%d\n" */
extern const char DAT_002e9f0c[];   /* "p_shotNum=%d\n" */
extern const char DAT_002e9f1c[];   /* "p_serveNum=%d\n" */
extern const char DAT_002e9f2c[];   /* "p_returnNum=%d\n" */
extern const char DAT_002e9f3c[];   /* "p_outNum=%d\n" */
extern const char DAT_002e9f4c[];   /* "p_netNum=%d\n" */
extern const char DAT_002e9f5c[];   /* "p_doubleFaultNum=%d\n" */
extern const char DAT_002e9f74[];   /* "p_serveTurnNum=%d\n" */
extern const char DAT_002e9f88[];   /* "p_smashAceNum=%d\n" */
extern const char DAT_002e9f9c[];   /* "p_0GameNum=%d\n" */
extern const char DAT_002e9fac[];   /* "p_returnAceNum=%d\n" */
extern const char DAT_002e9fc0[];   /* "p_impactShotNum=%d\n" */
extern const char DAT_002e9fd4[];   /* "p_impactShot%02d=%d\n" */
void FUN_001be424(const char *format, ...);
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

extern "C" void FUN_001bda24(CareerRecord *self, bool win, bool ranked, int surface, int shotInNum, int winnerNum,
                             int serviceAceNum, int firstServeSuccess, int firstServeNum, int serviceGameSuccess,
                             int serviceGameNum, int breakSuccess, int breakChanceNum, int foreHand, int hardHit,
                             int shotMaru, int shotBatu, int shotSankaku, int netPlayNum, int shotNum,
                             int serveNum, int returnNum, int outNum, int netNum, int doubleFaultNum,
                             int serveTurnNum, int smashAceNum, int loveGameNum, int returnAceNum,
                             int impactShotNum, const int *impactShots)
{
    FUN_001be424(DAT_002e9db0);
    FUN_001be424(DAT_002e9dd4, surface);
    FUN_001be424(DAT_002e9de4, shotInNum);
    FUN_001be424(DAT_002e9df4, winnerNum);
    FUN_001be424(DAT_002e9e04, serviceAceNum);
    FUN_001be424(DAT_002e9e18, firstServeSuccess);
    FUN_001be424(DAT_002e9e30, firstServeNum);
    FUN_001be424(DAT_002e9e44, serviceGameSuccess);
    FUN_001be424(DAT_002e9e60, serviceGameNum);
    FUN_001be424(DAT_002e9e78, breakSuccess);
    FUN_001be424(DAT_002e9e8c, breakChanceNum);
    FUN_001be424(DAT_002e9ea4, foreHand);
    FUN_001be424(DAT_002e9eb4, hardHit);
    FUN_001be424(DAT_002e9ec4, shotMaru);
    FUN_001be424(DAT_002e9ed4, shotBatu);
    FUN_001be424(DAT_002e9ee4, shotSankaku);
    FUN_001be424(DAT_002e9ef8, netPlayNum);
    FUN_001be424(DAT_002e9f0c, shotNum);
    FUN_001be424(DAT_002e9f1c, serveNum);
    FUN_001be424(DAT_002e9f2c, returnNum);
    FUN_001be424(DAT_002e9f3c, outNum);
    FUN_001be424(DAT_002e9f4c, netNum);
    FUN_001be424(DAT_002e9f5c, doubleFaultNum);
    FUN_001be424(DAT_002e9f74, serveTurnNum);
    FUN_001be424(DAT_002e9f88, smashAceNum);
    FUN_001be424(DAT_002e9f9c, loveGameNum);
    FUN_001be424(DAT_002e9fac, returnAceNum);
    FUN_001be424(DAT_002e9fc0, impactShotNum);
    for (int i = 0; i < IMPACT_SHOTS; i++)
        FUN_001be424(DAT_002e9fd4, i, impactShots[i]);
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

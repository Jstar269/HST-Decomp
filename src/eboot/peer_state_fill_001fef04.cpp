/* HSTMATCH module=EBOOT.BIN start=0x001fef04 end=0x001ff3dc symbol=FUN_001fef04 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#include "hst/adhoc_net.h"
#include "hst/peer_state.h"

struct NetRoot {
    char pad00[0x40];
    PeerBanks *banks;                   /* 0x40 */
};

struct MatchSettings {
    char pad0000[0x1038];
    unsigned short prize;               /* 0x1038 */
};

struct MatchSetup {
    MatchSettings *settings;
    char pad04[0x20 - 4];
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    Profile profile;                    /* 0x44 */
};

struct SaveInfo {
    char pad000[0x138];
    int unk138;                         /* 0x138 */
};

extern "C" {
extern NetRoot *DAT_003386c8;
extern AdhocNet *DAT_00338ac4;
extern int DAT_0034a678;                /* current scene */
extern MatchSetup DAT_00341ccc;
int FUN_000be7b4(AdhocNet *);
int FUN_0016b534(void);
int FUN_0016b550(void);
bool FUN_0016b540(void);
void FUN_001bb6b0(PackedRules *, int, int, int, int, int, int, int, int, int);
int FUN_0022c1c4(void);
SaveInfo *FUN_0022cd60(void);
}

/* The receive bank in use, 0 without a network. */
inline PeerBank *currentBank()
{
    PeerBank *bank = 0;
    if (DAT_003386c8 != 0) {
        if (DAT_00338ac4 != 0) {
            PeerBanks *banks = DAT_003386c8->banks;
            if (DAT_00338ac4->unk178 != 0)
                bank = &banks->bank[1];
            else
                bank = &banks->bank[0];
        }
    }
    return bank;
}

/* Take over what the other console sent and fill in the state this console sends next. */
extern "C" void FUN_001fef04(int state, int ready, int frames)
{
    if (DAT_003386c8 != 0 && DAT_00338ac4 != 0) {
        PeerBanks *banks = DAT_003386c8->banks;
        if (FUN_000be7b4(DAT_00338ac4)) {
            PeerBank *bank = currentBank();
            MatchSetup &match = DAT_00341ccc;
            if (bank->peer.valid) {
                banks->local.peerReady = bank->peer.ready;
                banks->local.peerNetState = bank->peer.netState;
                if (!DAT_00338ac4->unk178)
                    match.profile = bank->peer.profile;
            }
            banks->local.valid = 1;
            banks->local.scene = DAT_0034a678;
            banks->local.ready = ready;
            banks->local.state = state;
            banks->local.netState = DAT_00338ac4->state;
            banks->local.frames = frames;
            if (DAT_00338ac4->unk178) {
                banks->local.prize = match.settings->prize;
                bool c = FUN_0016b540();
                int b = FUN_0016b550();
                banks->local.court = FUN_0016b534();
                banks->local.unk36 = b;
                banks->local.unk37 = c;
                FUN_001bb6b0(&banks->local.rules, match.unk20, match.unk30, match.unk34, match.unk2c, match.unk24, match.unk28, match.unk38, match.unk3c, 1);
                banks->local.profile = match.profile;
                banks->local.unka4 = FUN_0022c1c4();
                banks->local.unka8 = FUN_0022cd60()->unk138;
            }
        }
    }
}

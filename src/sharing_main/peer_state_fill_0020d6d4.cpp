/* HSTMATCH module=hstp_trans_main.prx start=0x0020d6d4 end=0x0020dbac symbol=FUN_0020d6d4 lang=c++ */
/* Reconstruction by an AI agent: port of peer_state_fill_001fef04.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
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
extern NetRoot *DAT_003e1a08;
extern AdhocNet *DAT_003e1e04;
extern int DAT_003f39a8;                /* current scene */
extern MatchSetup DAT_003eb004;
int FUN_000c1e54(AdhocNet *);
int FUN_001776f8(void);
int FUN_00177714(void);
bool FUN_00177704(void);
void FUN_001c946c(PackedRules *, int, int, int, int, int, int, int, int, int);
int FUN_0023bc78(void);
SaveInfo *FUN_0023ce60(void);
}

/* The receive bank in use, 0 without a network. */
inline PeerBank *currentBank()
{
    PeerBank *bank = 0;
    if (DAT_003e1a08 != 0) {
        if (DAT_003e1e04 != 0) {
            PeerBanks *banks = DAT_003e1a08->banks;
            if (DAT_003e1e04->unk178 != 0)
                bank = &banks->bank[1];
            else
                bank = &banks->bank[0];
        }
    }
    return bank;
}

/* Take over what the other console sent and fill in the state this console sends next. */
extern "C" void FUN_0020d6d4(int state, int ready, int frames)
{
    if (DAT_003e1a08 != 0 && DAT_003e1e04 != 0) {
        PeerBanks *banks = DAT_003e1a08->banks;
        if (FUN_000c1e54(DAT_003e1e04)) {
            PeerBank *bank = currentBank();
            MatchSetup &match = DAT_003eb004;
            if (bank->peer.valid) {
                banks->local.peerReady = bank->peer.ready;
                banks->local.peerNetState = bank->peer.netState;
                if (!DAT_003e1e04->unk178)
                    match.profile = bank->peer.profile;
            }
            banks->local.valid = 1;
            banks->local.scene = DAT_003f39a8;
            banks->local.ready = ready;
            banks->local.state = state;
            banks->local.netState = DAT_003e1e04->state;
            banks->local.frames = frames;
            if (DAT_003e1e04->unk178) {
                banks->local.prize = match.settings->prize;
                bool c = FUN_00177704();
                int b = FUN_00177714();
                banks->local.court = FUN_001776f8();
                banks->local.unk36 = b;
                banks->local.unk37 = c;
                FUN_001c946c(&banks->local.rules, match.unk20, match.unk30, match.unk34, match.unk2c, match.unk24, match.unk28, match.unk38, match.unk3c, 1);
                banks->local.profile = match.profile;
                banks->local.unka4 = FUN_0023bc78();
                banks->local.unka8 = FUN_0023ce60()->unk138;
            }
        }
    }
}

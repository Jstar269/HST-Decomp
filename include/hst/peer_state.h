/* State a console sends to the other one in the ad-hoc menus (0xb0 bytes): one local copy and one in each receive bank. */
#ifndef HST_PEER_STATE_H
#define HST_PEER_STATE_H

#include "hst/match_profile.h"

/* Bytes packed by FUN_001bb6b0. */
struct PackedRules { unsigned char b[17]; };

struct PeerState {
    unsigned char valid;                /* 0x00 */
    int scene;                          /* 0x04 */
    int ready;                          /* 0x08 */
    int peerReady;                      /* 0x0c the other console's `ready` as last received */
    int state;                          /* 0x10 */
    int frames;                         /* 0x14 */
    int netState;                       /* 0x18 */
    int peerNetState;                   /* 0x1c the other console's `netState` as last received */
    PackedRules rules;                  /* 0x20 */
    char pad31[3];
    unsigned char prize;                /* 0x34 */
    unsigned char court;                /* 0x35 */
    unsigned char unk36;
    unsigned char unk37;
    Profile profile;                    /* 0x38 */
    int unka4;                          /* 0xa4 */
    int unka8;                          /* 0xa8 */
    int unkac;
};

/* Receive bank; hst/record_bank.h describes the same memory for the C sources. */
struct PeerBank {
    char pad000[0x3a8];
    PeerState peer;                     /* 0x3a8 */
};

struct PeerBanks {
    char pad0000[0x890];
    PeerState local;                    /* 0x0890 */
    char pad0940[0x1aa0 - 0x940];
    PeerBank bank[2];                   /* 0x1aa0 */
};

#endif

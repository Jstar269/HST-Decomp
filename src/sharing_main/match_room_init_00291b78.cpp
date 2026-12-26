/* HSTMATCH module=hstp_trans_main.prx start=0x00291b78 end=0x00292368 symbol=FUN_00291b78 lang=c++ helpers=FUN_002918a8__Fe@0x002918a8-0x002918d4 */
/* Reconstruction by an AI agent: port of match_room_init_00280830.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. MATCH-PENDING matching idiom: the same as in src/eboot/match_room_init_00280830.cpp. */
#include "hst/adhoc_net.h"
#include "hst/match_room.h"

#pragma inline_depth(8)

/* The empty log call of retail; the compiler sees here that it leaves the registers alone. */
static void FUN_002918a8(...)
{
}

extern "C" {
extern const char DAT_003a7734[];       /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003a7774[];       /* "adhoc_matching.cpp" */
extern const char DAT_003a7804[];       /* "false" */
extern AdhocNet *DAT_003e1e04;
extern Profile DAT_003eb048;
extern SeqSource *DAT_003ea8e8;
extern char DAT_002ce9e0[];             /* "tADH_SeqInfo::Init()\n" */
extern char DAT_003a76d8[];             /* product of the ad-hoc control library */
extern char DAT_003a76e8[];             /* "MTP1A000" */
extern char DAT_003a76f0[];             /* "MTP1A001" */
extern char DAT_003a77d4[];             /* "Matching::Initialize(): already initialized.\n" */
void *FUN_00000bcc(unsigned size);
void *FUN_000114c0(void *, int, unsigned);
void FUN_000149a8(char *dst, const char *src);
void FUN_0008e818(void *, const void *);
void FUN_0008e830(void *, const void *);
void FUN_0008e860(void *);
void FUN_0008ea40(SeqChunk *);
AdhocNet *FUN_000bd5ec(void *);
int FUN_000bd7d0(AdhocNet *);
int FUN_000bd8c0(AdhocNet *, AdhocConfig *);
void FUN_000bdd24(AdhocNet *, AdhocConfig *);
unsigned char FUN_0023cd08(void);
void FUN_00269ecc(Rec200 *, const Rec200 *);
}

static inline void ClearIds(SeqInfo *info)
{
    unsigned i = 0;
    while (true) {
        info->ids[i] = -1;
        if (++i >= 4)
            break;
    }
    info->ids[4] = -1;
}

/* The same with a walking pointer. */
static inline void WalkIds(SeqInfo *info)
{
    unsigned i = 0;
    int *id = info->ids;
    do {
        i++;
        *id++ = -1;
    } while (i < 4);
    info->ids[4] = -1;
}

static inline void ClearRest(SeqInfo *info)
{
    info->unk14 = 0;
    FUN_0008e860(info->unk18);
    FUN_0008ea40(&info->chunk[0]);
    info->chunk[0].unkcc = 0;
    FUN_0008ea40(&info->chunk[1]);
    FUN_0008ea40(&info->chunk[2]);
    info->chunk[1].unkcc = 0;
    info->chunk[2].unkcc = 0;
    FUN_0008e830(info->chunk[0].unk108, DAT_003ea8e8->unk04);
    FUN_0008e818(info->chunk[0].unk118, DAT_003ea8e8->unk18);
}

static inline void ClearSeq(SeqInfo *info)
{
    ClearIds(info);
    ClearRest(info);
}

/* Same body as FUN_0008e5ec after its constructors. */
static inline void InitSeq(SeqInfo *info)
{
    ClearSeq(info);
    info->unk3a8 = 0;
    info->unk3ac = 0;
    info->unk3b0 = 0;
    info->unk3b4 = 0;
    info->unk3c0 = 0;
    info->unk3c4 = 0;
    info->unk3b8 = 0;
    info->unk3bc = 0;
    info->unk3c8 = 0;
    info->unk3c9 = 1;
    info->unk3ca = 2;
    info->unk3cb = 0;
    info->unk3d1 = 0;
    info->unk3d2 = 0;
    info->unk3ce = 1;
    info->unk3d8 = 0;
    info->unk3dc = 0;
    info->unk3dd = 0;
    info->unk3de = 0;
    FUN_000114c0(&info->room, 0, sizeof(RoomBlock));
    info->room.unk68 = -1;
    info->room.unk6a = -1;
    info->room.unk24 = -1;
    info->unk44c = 0;
    info->unk450 = 0;
    FUN_002918a8(DAT_002ce9e0);
}

/* Copies the player of the first seat into the first entry. */
static inline void TakePlayer(MatchRoom *self)
{
    FUN_00269ecc(&self->entries[0].base, &self->seats[0].chara);
    self->entries[0].unkc8 = self->seats[0].unke0;
    FUN_000149a8(self->entries[0].strc9, self->seats[0].name);
    self->entries[0].unkec = self->seats[0].unk114;
    self->entries[0].unkf0 = self->seats[0].unk118;
    self->entries[0].unkf1 = self->seats[0].unk119;
}

/* Prepares the room for a kind of match: starts the ad-hoc network when it is not up yet, takes the player's data and
   the profile the kind needs, and clears every sequence record. */
extern "C" void FUN_00291b78(MatchRoom *self, int kind, int again)
{
    if (self->ready != 0 && again == 0) {
        FUN_002918a8(DAT_003a77d4);
        return;
    }
    if (DAT_003e1e04 == 0) {
        void *mem = FUN_00000bcc(ADHOC_NET_SIZE);
        AdhocConfig config;
        if (mem != 0)
            mem = FUN_000bd5ec(mem);
        DAT_003e1e04 = (AdhocNet *)mem;
        FUN_000bd7d0(DAT_003e1e04);
        FUN_000bdd24(DAT_003e1e04, &config);
        config.poolSize = 0x12000;
        config.unk14 = 0x4000;
        config.product = DAT_003a76d8;
        switch (kind) {
        case 0:
        case 1:
            config.groupName = DAT_003a76e8;
            break;
        case 2:
        case 3:
            config.groupName = DAT_003a76f0;
            break;
        default:
            FUN_002918a8(DAT_003a7734, DAT_003a7804, DAT_003a7774, 349);
            for (;;) {
            }
        }
        FUN_000bd8c0(DAT_003e1e04, &config);
    }
    self->address = *(RoomAddr *)DAT_003e1e04->unk38;
    switch (kind) {
    case 0:
        self->unk2c01 = 0;
        break;
    case 1:
        self->unk2c01 = 1;
        self->unk00 = 1;
        self->unk01 = 0;
        self->players = 1;
        TakePlayer(self);
        break;
    case 3:
        self->unk2c01 = 1;
        self->unk00 = 1;
        self->unk01 = 1;
        self->players = 1;
        TakePlayer(self);
        self->unk5c = 1;
        self->teamPattern = 3;
        self->profile = DAT_003eb048;
        self->allowed = FUN_0023cd08();
        break;
    case 2:
        self->unk2c01 = 0;
        self->unk01 = 1;
        self->unk5c = 1;
        self->teamPattern = 3;
        break;
    }
    self->unk2c02 = 0;
    self->unk2c03 = 0;
    self->unk38d4 = 0;
    self->unk2c08 = 0;
    self->unk2c0c = 0;
    self->netState = DAT_003e1e04->state;
    self->unk2c14 = 0;
    self->unk2c18 = 0;
    self->unk2c04 = 0;
    for (int i = 0; i < ROOM_PEERS; i++) {
        InitSeq(&self->sent[i]);
        InitSeq(&self->received[i]);
    }
    WalkIds(&self->own);
    ClearRest(&self->own);
    ClearSeq(&self->next);
    self->unk34d0 = 0;
    self->unk38d8 = 0;
    self->ready = 1;
}

/* HSTMATCH module=hstp_trans_main.prx start=0x001d7c44 end=0x001d823c symbol=FUN_001d7c44 lang=c++ data=0x0039279c */
/* Reconstruction by an AI agent: port of lobby_start_challenge_001c97b0.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Takes the named challenge as the current match: copies its record to the match profile, notes who the player talks to
   and who the partner is, works out whether the court was already played and goes to the next lobby step. */
#define PrepareLobby FUN_001d8310
#define FindChallenge FUN_0019f928
#define SetChallengeName FUN_0023c2b4
#define GetProgress FUN_00239ea4
#define IsCourtNew FUN_0023a7a8
#define CourtResult FUN_0023a3c0
#define TableEntry FUN_00157e10
#define SetVariable FUN_00157ec0
#define SetupPanels FUN_001a1754
#define StringPrint FUN_000143b0
#define SlotRelease FUN_001c2834
#define SlotReset FUN_001c04c4
#define PROFILE DAT_003eb048
#define PROFILE_SLOT DAT_003eaad8
#define GAME DAT_003e48b4

#include "hst/lobby_scene.h"

enum { NEXT_MATCH = 37, NEXT_TALK = 38, NEXT_NPC = 42 };

struct Profile {
    ChallengeRecord record; /* 0x00 */
    char pad6c[0x78 - 0x6c];
    bool newCourt;          /* 0x78 */
    bool hasResult;         /* 0x79 */
    int result;             /* 0x7c */
};

struct Progress {
    char pad0000[0xab2c];
    int talker;             /* 0xab2c */
    int character;          /* 0xab30 */
    int costume;            /* 0xab34 */
    int partner;            /* 0xab38 */
    int partnerCostume;     /* 0xab3c */
    char padab40[0xab4f - 0xab40];
    bool leftSide;          /* 0xab4f */
    bool rightSide;         /* 0xab50 */
};

struct Variables;
struct Game {
    char pad0000[0x1324];
    Variables *variables;   /* 0x1324 */
};

struct ProfileSlot;

extern "C" {
void FUN_001d0468(const char *format, ...);
extern const char DAT_00391f58[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_00391fac[];   /* source file name */
extern const char DAT_00392794[];   /* "pMatch" */
void PrepareLobby(Lobby *);
ChallengeRecord *FindChallenge(const char *name);
void SetChallengeName(const char *name);
Progress *GetProgress();
bool IsCourtNew(int character, int costume);
int CourtResult(int character, int costume, int *done);
int *TableEntry(Variables *, int index);
void SetVariable(Variables *, int index, int value);
void SetupPanels(ChallengeRecord *, const char *name);
int StringPrint(char *, const char *format, ...);
void SlotRelease(ProfileSlot *);
void SlotReset(ProfileSlot *);
extern Profile PROFILE;
extern ProfileSlot PROFILE_SLOT;
extern Game *GAME;
}

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_001d0468(DAT_00391f58, text, DAT_00391fac, line); for (;;) {} } } while (0)

/* Every read of the progress goes through its getter, so the two values come with an object each. */
inline bool IsTalkCourtNew(const Progress *who, const Progress *dress)
{
    return IsCourtNew(who->character, dress->costume);
}

inline int TalkCourtResult(const Progress *who, const Progress *dress, int *done)
{
    return CourtResult(who->character, dress->costume, done);
}

inline void SetPartner(int partnerCostume, int costume, int character, int partner)
{
    if (character == GetProgress()->character) {
        GetProgress()->partner = partner;
        GetProgress()->partnerCostume = partnerCostume;
    } else {
        GetProgress()->partner = character;
        GetProgress()->partnerCostume = costume;
    }
}

extern "C" void FUN_001d7c44(Lobby *self, int isNpc, int npc)
{
    self->unkf9 = false;
    PrepareLobby(self);
    ChallengeRecord *record = FindChallenge(self->challenge);
    HST_ASSERT(record != 0, DAT_00392794, 4510);
    PROFILE.record = *record;
    if (self->longMatch) {
        PROFILE.record.games = 16;
        self->longMatch = false;
    }
    SetChallengeName(self->challenge);
    if (GetProgress()->talker < 0) {
        Progress *progress = GetProgress();
        progress->character = record->character;
        progress = GetProgress();
        progress->costume = record->costume;
        for (It<TalkInfo *> it = self->talkers.begin(); it != self->talkers.end(); ++it) {
            TalkInfo *talker = *it;
            if (talker != 0) {
                progress = GetProgress();
                if (talker->character == progress->character) {
                    GetProgress()->talker = talker->id;
                    break;
                }
            }
        }
    }
    if (record->partner != -1) {
        SetPartner(record->partnerCostume, record->costume, record->character, record->partner);
    } else {
        Progress *progress = GetProgress();
        progress->partner = -1;
    }
    Progress *progress = GetProgress();
    progress->leftSide = record->side == 2;
    progress = GetProgress();
    progress->rightSide = record->side == 1;
    int done = 0;
    PROFILE.newCourt = IsTalkCourtNew(GetProgress(), GetProgress());
    PROFILE.result = TalkCourtResult(GetProgress(), GetProgress(), &done);
    PROFILE.hasResult = done != 0;
    Variables *variables = GAME->variables;
    SetVariable(variables, 15, *TableEntry(variables, 8));
    int next = NEXT_MATCH;
    if (isNpc) {
        if (npc < 0) {
            SetupPanels(record, 0);
        } else {
            char name[16];
            StringPrint(name, "Npc_%03d_%02d", npc, 0);
            SetupPanels(record, name);
        }
        next = NEXT_NPC;
    } else {
        switch (record->kind) {
        case 1:
        case 2:
        case 5:
            next = NEXT_TALK;
            break;
        }
    }
    SlotRelease(&PROFILE_SLOT);
    SlotReset(&PROFILE_SLOT);
    self->next = next;
    self->step = 4;
    self->frame = 0;
    self->menu->ClearFade();
}

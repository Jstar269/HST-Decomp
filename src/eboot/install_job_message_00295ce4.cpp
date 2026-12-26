/* HSTMATCH module=EBOOT.BIN start=0x00295ce4 end=0x0029675c symbol=FUN_00295ce4 lang=c++ data=0x002cacf0 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
#pragma inline_depth(8)
#include "hst/install_job.h"
#include "hst/text_bank_lookup.h"

enum { TEXT_BANK_LANGUAGE = 0x13, TEXT_GROUP_INSTALL = 15, TEXT_GROUP_GAME = 10 };
/* Strings of the install group. */
enum {
    INSTALL_DONE = 7, INSTALL_CANCELLED = 9, INSTALL_NO_CARD = 10, INSTALL_NEEDS_KB = 11, INSTALL_NEEDS_MB = 12,
    INSTALL_BROKEN = 13, INSTALL_PROTECTED = 14, INSTALL_READ_ONLY = 15, INSTALL_ERROR = 16, INSTALL_NO_ENTRY = 23,
    INSTALL_IN_USE = 24
};
enum { SOUND_ERROR = 5, SOUND_DONE = 14 };

#define CLUSTER 32768
#define SPARE_KB 96
#define LARGEST_KB 9999u                /* more is told in MB */

struct SoundPlayer;

extern "C" {
extern SoundPlayer DAT_0034179c;
TextBank *FUN_0018c9f4(int bank);
int FUN_000143b0(char *, const char *, ...); /* sprintf */
char *FUN_000149a8(char *, const char *); /* strcpy */
char *FUN_00014d64(const char *, const char *); /* strstr */
int FUN_001b1c44(SoundPlayer *, int);
}

static inline const char *InstallText(int index)
{
    return TextGet(FUN_0018c9f4(TEXT_BANK_MESSAGES), TEXT_GROUP_INSTALL, index);
}

/* The name of the game in the language of the job. */
static inline const char *GameName(InstallJob *self)
{
    TextBank *bank = FUN_0018c9f4(TEXT_BANK_LANGUAGE);
    return TextGet(bank, TEXT_GROUP_GAME, self->lang);
}

static inline void Say(InstallJob *self, int index)
{
    FUN_000149a8(self->name, InstallText(index));
}

/* A text with a number; some languages have the name of the game in it, too. */
static inline void SayNumber(InstallJob *self, int index, unsigned number)
{
    if (FUN_00014d64(InstallText(index), "%s")) {
        const char *game = GameName(self);
        FUN_000143b0(self->name, InstallText(index), game, number);
    } else
        FUN_000143b0(self->name, InstallText(index), number);
}

static inline unsigned Megabytes(unsigned kilobytes) { return (kilobytes + 1023) / 1024; }

/* Puts the text for the result of the job into its message, with a sound. */
extern "C" void FUN_00295ce4(InstallJob *self, int error)
{
    if (error == 0) {
        FUN_001b1c44(&DAT_0034179c, SOUND_DONE);
        self->unk20 = 0;
        Say(self, INSTALL_DONE);
        return;
    }
    switch (error) {
    case 0x80000006:
        FUN_001b1c44(&DAT_0034179c, SOUND_ERROR);
        Say(self, INSTALL_CANCELLED);
        break;
    case 0x80020321:
    case 0x80010013:
        FUN_001b1c44(&DAT_0034179c, SOUND_ERROR);
        Say(self, INSTALL_NO_CARD);
        break;
    case 0x8001001c: {
        FUN_001b1c44(&DAT_0034179c, SOUND_ERROR);
        unsigned size = ((self->unk10 + CLUSTER - 1) / CLUSTER + (self->unk14 + CLUSTER - 1) / CLUSTER) * CLUSTER / 1024 + SPARE_KB;
        if (size >= LARGEST_KB) {
            unsigned megabytes = Megabytes(size);
            SayNumber(self, INSTALL_NEEDS_MB, megabytes);
        } else
            SayNumber(self, INSTALL_NEEDS_KB, size);
        break;
    }
    case 0x80000004:
    case 0x80010002:
        FUN_001b1c44(&DAT_0034179c, SOUND_ERROR);
        Say(self, INSTALL_BROKEN);
        break;
    case 0x80000005:
        FUN_001b1c44(&DAT_0034179c, SOUND_ERROR);
        Say(self, INSTALL_PROTECTED);
        break;
    case 0x80010011:
        FUN_001b1c44(&DAT_0034179c, SOUND_ERROR);
        Say(self, INSTALL_READ_ONLY);
        break;
    case 0x80410b03:
        FUN_001b1c44(&DAT_0034179c, SOUND_ERROR);
        Say(self, INSTALL_NO_ENTRY);
        break;
    case 0x80410b0f:
        FUN_001b1c44(&DAT_0034179c, SOUND_ERROR);
        Say(self, INSTALL_IN_USE);
        break;
    default:
        FUN_001b1c44(&DAT_0034179c, SOUND_ERROR);
        SayNumber(self, INSTALL_ERROR, error);
        break;
    }
}

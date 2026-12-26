/* HSTMATCH module=hstp_trans_main.prx start=0x000b7180 end=0x000b7314 symbol=FUN_000b7180 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (debug version of src/eboot/npc_name_lookup_000b3f20.cpp); exact match verified; names and types await human review. */
#include "hst/npc_voice.h"

extern "C" {
const char *FUN_00014d64(const char *text, const char *part); /* strstr */
int FUN_0000fe64(int c);              /* isdigit */
int FUN_0000d644(const char *text);   /* atoi */
void FUN_00097e3c(const char *, ...);
extern const char DAT_0037a6cc[], DAT_0037a704[]; /* the message and the file of an assertion */
extern const char DAT_0037a8b8[], DAT_0037b010[], DAT_0037b02c[]; /* the conditions */
extern const char DAT_0037b000[]; /* "NPC_w" */
extern const char DAT_0037b008[]; /* "NPC_m" */
}

#define ASSERT(condition, text, line) \
    if (!(condition)) { FUN_00097e3c(DAT_0037a6cc, text, DAT_0037a704, line); for (;;) {} }

/* The voices of one character: by group and number. */
struct Voices {
    signed char voice[NPC_VOICE_GROUPS][NPC_VOICE_COLS];
    int Get(int group, int sub) const { return voice[group][sub]; }
    signed char *Group(int group) { return voice[group]; }
    signed char (*All())[NPC_VOICE_COLS] { return voice; }
};

struct VoiceTable {
    Voices *rows;
    unsigned count;
    unsigned capacity;
    Voices *Rows() { return rows; }
};

static inline bool IsDigit(char c) { return FUN_0000fe64(c) != 0; }

/* The voice (counted from 0) of the character `name` ("NPC_w.." or "NPC_m.."): the digits of the name give the row. */
extern "C" int FUN_000b7180(VoiceTable *tables, const char *name, int group, int sub)
{
    int kind;
    if (FUN_00014d64(name, DAT_0037b000))
        kind = NPC_KIND_W;
    else if (FUN_00014d64(name, DAT_0037b008))
        kind = NPC_KIND_M;
    else
        ASSERT(0, DAT_0037a8b8, 12859);
    while (IsDigit(*name) ^ 1)
        name++;
    unsigned number = FUN_0000d644(name);
    ASSERT(number < tables[kind].count, DAT_0037b010, 12867);
    int voice = tables[kind].rows[number].All()[group][sub];
    ASSERT(voice > 0 && voice <= 3, DAT_0037b02c, 12869);
    return voice - 1;
}

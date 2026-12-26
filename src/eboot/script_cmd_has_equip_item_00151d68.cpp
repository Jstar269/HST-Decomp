/* HSTMATCH module=EBOOT.BIN start=0x00151d68 end=0x00151ea4 symbol=FUN_00151d68 lang=c++ */
/* Reconstruction by an AI agent (lane p1, Claude Sonnet 5.6) from the earlier draft wip/equip_item_is_00151d68.c, rewritten against the disassembly and the exact twin 0x00151acc; exact match verified; names and types await human review. */
#include "hst/script_cmd.h"

/* The command record as this command reads it: a result register, a part number and an item. */
struct EquipIsCmd {
    char pad00[8];
    int reg;                 /* 0x08 */
    int part;                /* 0x0c */
    int item;                /* 0x10 */
};

/* One equipment part; only its item word is read. */
struct EquipPart {
    char pad00[0x1b4];
    int item;                /* 0x1b4 */
    int Item() const { return item; }
};
/* The global player object seen through its part pointers. */
struct EquipPlayer {
    char pad00[0x54];
    EquipPart *part[4];      /* 0x54 */
};

extern "C" {
extern unsigned char DAT_003402f0;  /* script trace flag */
extern EquipPlayer *DAT_0034a118;
extern char DAT_002dc5e0[];
void FUN_0014d044(ScriptCtx *ctx);
void FUN_0014fd94(const char *format, int reg, int part, int item);
int *FUN_0014c384(int bank, int reg); /* register slot of a script register bank */
}

/* Whether the player has a part in that place and it is the given item. */
static inline bool Wears(int part, const int &item)
{
    return DAT_0034a118->part[part] != 0 && item == DAT_0034a118->part[part]->item;
}

/* Script command: store in the result register whether the player's equipment in the given part number is the
   given item; part 3 covers two places. */
extern "C" int FUN_00151d68(EquipIsCmd *cmd, ScriptCtx *ctx)
{
    if (DAT_003402f0 != 0) {
        FUN_0014d044(ctx);
        FUN_0014fd94(DAT_002dc5e0, cmd->reg, cmd->part, cmd->item);
    }
    int regs = ctx->regs;
    bool result = false;
    switch (cmd->part) {
    case 1:
        result = cmd->item == DAT_0034a118->part[0]->Item();
        break;
    case 2:
        result = cmd->item == DAT_0034a118->part[1]->Item();
        break;
    case 3:
        result = Wears(2, cmd->item) || Wears(3, cmd->item);
        break;
    }
    int value = result;
    *FUN_0014c384(regs, cmd->reg) = value;
    return 0;
}

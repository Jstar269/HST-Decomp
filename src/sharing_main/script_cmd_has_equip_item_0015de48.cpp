/* HSTMATCH module=hstp_trans_main.prx start=0x0015de48 end=0x0015df84 symbol=FUN_0015de48 lang=c++ */
/* Clone of src/eboot/script_cmd_has_equip_item_00151d68.cpp: addresses substituted; exact match verified; names and types await human review. */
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
extern unsigned char DAT_003e9630;  /* script trace flag */
extern EquipPlayer *DAT_003f3450;
extern char DAT_00383ac8[];
void FUN_00158b2c(ScriptCtx *ctx);
void FUN_0015bb68(const char *format, int reg, int part, int item);
int *FUN_00157e10(int bank, int reg); /* register slot of a script register bank */
}

/* Whether the player has a part in that place and it is the given item. */
static inline bool Wears(int part, const int &item)
{
    return DAT_003f3450->part[part] != 0 && item == DAT_003f3450->part[part]->item;
}

/* Script command: store in the result register whether the player's equipment in the given part number is the
   given item; part 3 covers two places. */
extern "C" int FUN_0015de48(EquipIsCmd *cmd, ScriptCtx *ctx)
{
    if (DAT_003e9630 != 0) {
        FUN_00158b2c(ctx);
        FUN_0015bb68(DAT_00383ac8, cmd->reg, cmd->part, cmd->item);
    }
    int regs = ctx->regs;
    bool result = false;
    switch (cmd->part) {
    case 1:
        result = cmd->item == DAT_003f3450->part[0]->Item();
        break;
    case 2:
        result = cmd->item == DAT_003f3450->part[1]->Item();
        break;
    case 3:
        result = Wears(2, cmd->item) || Wears(3, cmd->item);
        break;
    }
    int value = result;
    *FUN_00157e10(regs, cmd->reg) = value;
    return 0;
}

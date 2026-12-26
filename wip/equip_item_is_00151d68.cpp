/* HSTMATCH module=EBOOT.BIN start=0x00151d68 end=0x00151ea4 symbol=FUN_00151d68 lang=c++ */
/* Reconstruction by an AI agent from the disassembly, sibling of equip_item_get_00151acc.c; NOT exact, 11 of 79 words differ; names and types await human review. */

struct ScriptCtx { int regs; };
struct ScriptCmd {
    const void *vtable;
    int unk04;
    int reg;                /* 0x08 */
    int parts;              /* 0x0c */
    int item;               /* 0x10 */
};

/* One equipment part; only its item word is read. */
struct EquipPart {
    char pad[0x1b4];
    int item;
    int Item() const { return item; }
};
/* The global player object seen through its part pointers. */
struct EquipPlayer {
    char pad[0x54];
    EquipPart *part[2];     /* 0x54 */
    EquipPart *extra[2];    /* 0x5c either may be missing */

};

extern "C" {
extern unsigned char DAT_003402f0; /* script trace flag */
extern EquipPlayer *DAT_0034a118;
extern const char DAT_002dc5e0[];  /* "IsEquipItem [reg:%d, parts:%d, id:%d]\n" */
void FUN_0014d044(ScriptCtx *);
void FUN_0014fd94(const char *, ...);
int *FUN_0014c384(int, int); /* register slot of a script register bank */
}

inline bool Is(const EquipPart *part, const ScriptCmd *cmd) { return cmd->item == part->item; }

inline int Has(const EquipPart *part, const ScriptCmd *cmd)
{
    if (part == 0 || cmd->item != part->Item())
        return 0;
    return 1;
}

inline bool HasExtra(const ScriptCmd *cmd)
{
    bool worn = 1;
    if (!Has(DAT_0034a118->extra[0], cmd)) {
        if (!Has(DAT_0034a118->extra[1], cmd))
            worn = 0;
    }
    return worn;
}

/* Script command "IsEquipItem": stores whether the player wears the item in the part into the command's register. */
extern "C" int FUN_00151d68(ScriptCmd *cmd, ScriptCtx *ctx)
{
    if (DAT_003402f0 != 0) {
        FUN_0014d044(ctx);
        FUN_0014fd94(DAT_002dc5e0, cmd->reg, cmd->parts, cmd->item);
    }
    int regs = ctx->regs;
    bool equipped = false;
    switch (cmd->parts) {
    case 1:
        equipped = DAT_0034a118->part[0]->Item() == cmd->item;
        break;
    case 2:
        equipped = DAT_0034a118->part[1]->Item() == cmd->item;
        break;
    case 3:
        equipped = HasExtra(cmd);
        break;
    }
    *FUN_0014c384(regs, cmd->reg) = equipped;
    return 0;
}
// 79 of 79 words, 11 differ: inside case 3 retail sets the flag to 0 first and to the shared constant 1 on equality (bne; move a2,a3).
// About 300 forms of the two inline predicates tried. New here: the accessor Item() gives the load order of cases 1 and 2. (lane small-20261225)

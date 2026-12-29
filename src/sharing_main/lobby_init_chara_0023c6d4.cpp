/* HSTMATCH module=hstp_trans_main.prx start=0x0023c6d4 end=0x0023c7b0 symbol=FUN_0023c6d4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224h1, Gemini 4 Neon, high); corrected by an AI agent (Claude Code, claude-opus-5-6): the save data comes from its shared header; exact match verified; names and types await human review. */
#include "hst/save_file.h"

extern "C" {
extern void FUN_00239f10(...);
extern const char DAT_0039af44[];
extern const char DAT_0039b1bc[];
extern const char DAT_0039afa8[];
extern int FUN_0023c7b0(int pc_id);
extern void FUN_001cd380(void *sub, int pc_id, int flag);
}

#define HST_ASSERT(cond, txt, line) do { if (!(cond)) { FUN_00239f10(DAT_0039af44, txt, DAT_0039afa8, line); for (;;) {} } } while (0)

extern "C" SaveFile *DAT_003ea8e8;

static inline void SetCharaVal(int pc_id, short v)
{
    HST_ASSERT(pc_id >= 0 && pc_id < 15, DAT_0039b1bc, 490);
    DAT_003ea8e8->unseen[pc_id] = v;
}

extern "C" void FUN_0023c6d4(int pc_id)
{
    HST_ASSERT(pc_id >= 0 && pc_id < 15, DAT_0039b1bc, 796);
    if (!FUN_0023c7b0(pc_id)) {
        SetCharaVal(pc_id, 200);
    }
    FUN_001cd380(DAT_003ea8e8->table, pc_id, 4);
}

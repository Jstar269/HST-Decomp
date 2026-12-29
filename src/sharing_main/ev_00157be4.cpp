/* HSTMATCH module=hstp_trans_main.prx start=0x00157be4 end=0x00157c78 symbol=FUN_00157be4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): returns a context object by value, whose constructors and destructor are the calls that were written out before; exact match verified; names and types await human review. */
/* Makes the context of module `no` of a table. */
#include "hst/module_ctx.h"

extern "C" {
extern const char DAT_003834cc[];
extern const char DAT_0038355c[];
extern const char DAT_0038350c[];
void FUN_00157280(const char *format, const char *condition, const char *file, int line);
void FUN_0015827c(ModuleCtx *, ModuleTable *, ModuleRules *, int);
void FUN_0015b528(DListHead *);
void FUN_001583fc(ModuleCtx *, const ModuleCtx *);
void FUN_00158308(ModuleCtx *, int);
}

#define ASSERT(condition, line)                                               \
    if (!(condition)) {                                                       \
        FUN_00157280(DAT_003834cc, DAT_0038355c, DAT_0038350c, line);         \
        for (;;) {                                                            \
        }                                                                     \
    }

struct ModuleContext : ModuleCtx {
    ModuleContext(ModuleTable *table, ModuleRules *rules, int arg) { FUN_0015827c(this, table, rules, arg); }
    ModuleContext(const ModuleContext &other)
    {
        owned = 0;
        FUN_0015b528(&nodes);
        FUN_001583fc(this, &other);
    }
    ~ModuleContext() { FUN_00158308(this, -1); }
};

extern "C" ModuleContext FUN_00157be4(ModuleTable *table, unsigned no, int arg)
{
    ASSERT(no < table->count(), 317);
    ModuleContext context(table, (*table)[no].module, arg);
    return context;
}

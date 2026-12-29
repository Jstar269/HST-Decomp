/* HSTMATCH module=EBOOT.BIN start=0x001cd164 end=0x001cd190 symbol=FUN_001cd164 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): the shared state type, and the two tests are inline helpers; exact match verified; names and types await human review. */
#include "hst/gimmick_mgr.h"

static inline bool HasUnk6c(const GimmickState *state) { return state->unk6c >= 0; }
static inline bool IsKind2(const GimmickState *state) { return state->kind == 2; }
static inline bool HasUnk6cOrKind2(const GimmickState *state) { return HasUnk6c(state) || IsKind2(state); }

/* Whether the state's unk6c is set (not negative) or the state is of kind 2. */
extern "C" bool FUN_001cd164(GimmickMgr *self)
{
  return HasUnk6cOrKind2(self->state);
}

/* HSTMATCH module=EBOOT.BIN start=0x002530b8 end=0x0025322c symbol=FUN_002530b8 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): use typed view rows, axes and payload; corrected by an AI agent (Claude Code, claude-opus-5-6): set both axes with one inline function; the normalized vectors are computed by the game and never read; exact match verified; names and types await human review. */
#include "hst/actor_state.h"
extern "C" void FUN_0025322c(Float4 *out, Float4 *b);
extern "C" void FUN_00022518(Float4 *dst, Float4 *src);
extern "C" void FUN_0005bbd4(void *o, float, float, float, float, float, float);
extern "C" void FUN_0005c7a4(void *o, int i, Float4 *v);
extern "C" void FUN_0005c810(void *o, int i, void *p);
extern "C" void FUN_0005c780(void *o, void *p);
extern "C" void FUN_0005bc58(void *o);

/* Sets axis `index` of the target. The normalized axis is computed as well, but the game never uses it. */
static inline void SetAxis(ViewTarget *dst, int index, Float4 *axis, void *slot)
{
  Float4 direction;

  FUN_00022518(&direction, axis);
  direction.w = 0.0f;
  FUN_0005c7a4(dst, index, axis);
  FUN_0005c810(dst, index, slot);
}

extern "C" void FUN_002530b8(ViewSource *src, ViewTarget *dst)
{
  Float4 frame[4];
  Float4 front, up;

  FUN_0025322c(frame, src->frame);
  dst->rows[0] = frame[3];
  dst->rows[1] = frame[2];
  dst->rows[2] = frame[1];
  FUN_0005bbd4(dst, 0.0f, 0.0f, 480.0f, 272.0f, src->unk20, src->unk24);
  front = src->axes[0];
  up = src->axes[1];
  SetAxis(dst, 0, &front, &src->slots[0]);
  SetAxis(dst, 1, &up, &src->slots[1]);
  FUN_0005c780(dst, &src->payload);
  FUN_0005bc58(dst);
}

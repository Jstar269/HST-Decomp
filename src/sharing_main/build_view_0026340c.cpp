/* HSTMATCH module=hstp_trans_main.prx start=0x0026340c end=0x00263580 symbol=FUN_0026340c lang=c++ */
/* Clone of src/eboot/build_view_002530b8.cpp (hstclone.py tag c015707): addresses substituted; corrected by an AI agent (Codex, gpt-6.3-astra): use typed view rows, axes and payload; corrected by an AI agent (Claude Code, claude-opus-5-6): set both axes with one inline function; the normalized vectors are computed by the game and never read; exact match verified; names and types await human review. */
#include "hst/actor_state.h"
extern "C" void FUN_00263580(Float4 *out, Float4 *b);
extern "C" void FUN_00022540(Float4 *dst, Float4 *src);
extern "C" void FUN_0005c85c(void *o, float, float, float, float, float, float);
extern "C" void FUN_0005d42c(void *o, int i, Float4 *v);
extern "C" void FUN_0005d4fc(void *o, int i, void *p);
extern "C" void FUN_0005d408(void *o, void *p);
extern "C" void FUN_0005c8e0(void *o);

/* Sets axis `index` of the target. The normalized axis is computed as well, but the game never uses it. */
static inline void SetAxis(ViewTarget *dst, int index, Float4 *axis, void *slot)
{
  Float4 direction;

  FUN_00022540(&direction, axis);
  direction.w = 0.0f;
  FUN_0005d42c(dst, index, axis);
  FUN_0005d4fc(dst, index, slot);
}

extern "C" void FUN_0026340c(ViewSource *src, ViewTarget *dst)
{
  Float4 frame[4];
  Float4 front, up;

  FUN_00263580(frame, src->frame);
  dst->rows[0] = frame[3];
  dst->rows[1] = frame[2];
  dst->rows[2] = frame[1];
  FUN_0005c85c(dst, 0.0f, 0.0f, 480.0f, 272.0f, src->unk20, src->unk24);
  front = src->axes[0];
  up = src->axes[1];
  SetAxis(dst, 0, &front, &src->slots[0]);
  SetAxis(dst, 1, &up, &src->slots[1]);
  FUN_0005d408(dst, &src->payload);
  FUN_0005c8e0(dst);
}

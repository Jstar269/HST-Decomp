/* HSTMATCH module=EBOOT.BIN start=0x0005c810 end=0x0005c854 symbol=FUN_0005c810 lang=c99 */
/* AI-assisted reconstruction corrected by an AI agent (Codex, gpt-6.3-astra): grew the light count and copied the selected directional light color; corrected by an AI agent (Claude Code, claude-opus-5-6): type the light array of the camera; exact match verified; names and types await human review. */
#include "hst/shop_scene.h"
#include "hst/vec.h"

void FUN_0005c810(ShopCamera *self, int index, const Float4 *color)
{
  unsigned count;
  unsigned needed;
  needed = index + 1U;
  count = self->lightCount;
  self->lightCount = count > needed ? count : needed;
  {
    ShopLight *lights = self->lights;
    float *dest = lights[index].color;
    dest[0] = color->x;
    dest[1] = color->y;
    dest[2] = color->z;
    dest[3] = color->w;
  }
}

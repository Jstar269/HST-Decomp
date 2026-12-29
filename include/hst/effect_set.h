/* Object holding four effect slots (0x1b0 bytes each) plus two owned members; shared by its constructor, destructor and per-slot updates. */
#ifndef HST_EFFECT_SET_H
#define HST_EFFECT_SET_H

enum { EFFECT_SLOTS = 4, EFFECT_SLOT_SIZE = 0x1b0 };

#ifdef __cplusplus
/* Model part of an effect; its second virtual function takes the loaded resource. */
struct EffectModel {
  virtual void unkVirtual0();
  virtual void SetResource(void *resource);
  char pad04[0x80 - 4];
};
#endif

typedef struct EffectSlot {
#ifdef __cplusplus
  EffectModel effect;
#else
  char effect[0x80];
#endif
  float unk80;
  char pad84[0x90 - 0x84];
  char unk90[0xc0 - 0x90];
  unsigned char unkc0;
  float unkc4;
  char padc8[0xd0 - 0xc8];
  float unkd0;
  char padd4[0x104 - 0xd4];
  float unk104;
  char pad108[EFFECT_SLOT_SIZE - 0x108];
} EffectSlot;

typedef struct EffectSet {
  const void *vtable;               /* 0x0 */
  char pad04[0x38];
  void *unk3c;                      /* 0x3c owned member, freed by the destructor */
  void *unk40;                      /* 0x40 owned member, freed by the destructor */
  char pad44[0xc];
  EffectSlot slots[EFFECT_SLOTS]; /* 0x50 */
  unsigned char unk710;             /* 0x710 */
  char pad711[0x7a0 - 0x711];
  unsigned char unk7a0[EFFECT_SLOTS]; /* 0x7a0 per-slot flag */
} EffectSet;

#endif

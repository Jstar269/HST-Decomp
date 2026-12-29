/* HSTMATCH module=hstp_trans_main.prx start=0x00131b48 end=0x00131e9c symbol=FUN_00131b48 lang=c++ */
/* Clone of src/eboot/ctor_object_001268d8.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; the 0x22418 result is returned BY VALUE from an inline wrapper (`self->vec1d0 = Sub(a, b)`: retail's batched f3,f2,f1,f0 copy and the lui hoisting follow); the constant vectors and zero stores are plain per-field stores; names and types await human review. */
#include "hst/avatar_obj.h"

static inline AvatarVec4 Sub(float *a, float *b);
extern "C" {
extern float DAT_002cc260, DAT_002cc264, DAT_002cc268, DAT_002cc26c;
extern float DAT_002cc270, DAT_002cc274, DAT_002cc278, DAT_002cc27c;
extern float DAT_002cc280, DAT_002cc284, DAT_002cc288, DAT_002cc28c;
extern float DAT_002cc290, DAT_002cc294, DAT_002cc298, DAT_002cc29c;
extern float DAT_0038141c, DAT_00381424;
extern char DAT_003b131c[];
extern char DAT_003b1330[];
void FUN_000934c8(void);
void FUN_00297ebc(void *p);
void FUN_00022440(AvatarVec4 *out, float *a, float *b);
void FUN_000dba70(void *p);
void FUN_00137748(void *p);
void FUN_001333a8(void *p);
}

static inline AvatarVec4 Sub(float *a, float *b)
{
    AvatarVec4 r;
    FUN_00022440(&r, a, b);
    return r;
}

/* Avatar constructor: base constructors, then every field set to its starting value (ids are -1, flags 0). */
extern "C" Avatar *FUN_00131b48(Avatar *self)
{
    FUN_000934c8();
    FUN_00297ebc(&self->vtbl2);
    self->vtbl = DAT_003b131c;
    self->vtbl2 = DAT_003b1330;
    self->unk150 = 0;
    self->unk154 = 0;
    self->unk160 = 0;
    self->unk164 = 0;
    self->unk168 = 0;
    self->unk16c = 0;
    self->vec170.x = DAT_002cc280;
    self->vec170.y = DAT_002cc284;
    self->vec170.z = DAT_002cc288;
    self->vec170.w = DAT_002cc28c;
    self->vec180.x = DAT_002cc260;
    self->vec180.y = DAT_002cc264;
    self->vec180.z = DAT_002cc268;
    self->vec180.w = DAT_002cc26c;
    self->unk190 = 14;
    self->unk194 = 14;
    self->unk198 = 0;
    self->unk1a0 = 0;
    self->unk1a4 = 0;
    self->unk1a8 = 0;
    self->unk1ac = 0;
    self->vec1b0.x = DAT_002cc290;
    self->vec1b0.y = DAT_002cc294;
    self->vec1b0.z = DAT_002cc298;
    self->vec1b0.w = DAT_002cc29c;
    self->vec1c0.x = DAT_002cc290;
    self->vec1c0.y = DAT_002cc294;
    self->vec1c0.z = DAT_002cc298;
    self->vec1c0.w = DAT_002cc29c;
    self->vec1d0 = Sub(&DAT_002cc290, &DAT_002cc280);
    self->unk1e0 = 0;
    self->unk1e4 = 0;
    self->unk1e8 = 0;
    float n3 = -DAT_002cc27c;
    float n2 = -DAT_002cc278;
    float n1 = -DAT_002cc274;
    self->vec1f0.x = -DAT_002cc270;
    self->vec1f0.y = n1;
    self->vec1f0.z = n2;
    self->vec1f0.w = n3;
    self->vec200.x = DAT_002cc280;
    self->vec200.y = DAT_002cc284;
    self->vec200.z = DAT_002cc288;
    self->vec200.w = DAT_002cc28c;
    self->vec210.x = DAT_002cc260;
    self->vec210.y = DAT_002cc264;
    self->vec210.z = DAT_002cc268;
    self->vec210.w = DAT_002cc26c;
    self->unk220 = 1;
    self->unk221 = 1;
    self->unk224 = 0;
    self->vec230.x = DAT_002cc290;
    self->vec230.y = DAT_002cc294;
    self->vec230.z = DAT_002cc298;
    self->vec230.w = DAT_002cc29c;
    n3 = -DAT_002cc27c;
    n2 = -DAT_002cc278;
    n1 = -DAT_002cc274;
    self->vec240.x = -DAT_002cc270;
    self->vec240.y = n1;
    self->vec240.z = n2;
    self->vec240.w = n3;
    self->unk250 = 0;
    self->unk254 = 0;
    FUN_000dba70(self->parts258);
    self->unk320 = DAT_0038141c;
    self->unk324 = DAT_00381424;
    self->unk328 = 1.0f;
    self->unk32c = 0;
    self->unk32d = 0;
    self->unk330 = 0;
    self->unk334 = -1;
    self->unk338 = 0;
    self->unk339 = 0;
    self->unk33c = 0;
    self->unk340 = 0;
    self->unk344 = 0;
    self->unk348 = 0;
    self->unk34c = 0;
    self->unk350 = -1;
    self->unk354 = 0;
    self->unk358 = 0;
    self->unk35c = 0;
    self->unk360 = 0;
    FUN_00137748(&self->parts370);
    self->unk410 = 1;
    self->unk414 = 0;
    self->unk418 = 0;
    self->unk41c = 0;
    self->unk364 = 0;
    self->unk365 = 0;
    self->unk366 = 0;
    self->unk367 = 0;
    self->unk368 = 0;
    self->unk369 = 0;
    FUN_001333a8(self);
    return self;
}


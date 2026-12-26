/* HSTMATCH module=hstp_trans_main.prx start=0x000cb408 end=0x000cb870 symbol=FUN_000cb408 lang=c++ data=0x0037c9d4 */
/* Reconstruction by an AI agent: port of footprint_effects_init_000c7928.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
extern const char DAT_0037c690[];
extern const char DAT_0037cbe4[];
extern const char DAT_0037c6c8[];
extern "C" void FUN_000cb244(const char *, ...);
extern const char DAT_0037cbd4[];
extern const char DAT_0037cbc4[];
extern const char DAT_0037cbb0[];
struct Effect;
struct Anim;

struct Banner {
    virtual void v0();
    virtual void v1();
    virtual void Load(const char *path, const char *name, int a, int b, int c, int d);
};

extern "C" {
void *FUN_00000bcc(unsigned);
Banner *FUN_000577ec(void *);
void FUN_00057ff4(Banner *, int, const char *, int, int);
Effect *FUN_00054098(void *);
Anim *FUN_0005697c(void *);
void FUN_0005427c(Effect *, const char *, const char *, int, int, int, int);
void FUN_00056a58(Anim *, const char *, int);
}

struct Sprite {
    virtual void v0();
    virtual void SetEffect(Effect *);
    char pad[0xc0 - 4];
    unsigned char visible;
    char padc1[3];
    float alpha;
    char padc8[0xd0 - 0xc8];
    float alpha2;
    char padd4[0x1b0 - 0xd4];
};

extern "C" {
void FUN_00058090(Sprite *, int, Anim *, int);
void FUN_000587ac(Sprite *, float, int, int);
void FUN_00059ba8(float, Sprite *, int);
void FUN_00059ac0(Sprite *, int, int);
void FUN_00059d68(Sprite *, int);
}

struct Player;
struct Ctx {
    char pad0[0x70];
    Player *players[4];
};

struct Game {
    char pad[0x1364];
    int court;
};

struct Self {
    char pad0[0x1c0];
    Banner *piyori;
    char pad1c4[0x1d0 - 0x1c4];
    Sprite *prints;
    unsigned char *flags;
    Effect *effect;
    Anim *anim;
};

extern Ctx *DAT_003e19f0;
extern Game *DAT_003e95e0;

/* Load the piyori banner and the footprint effect and animation (variant chosen by DAT_003e95e0->court), then set up one sprite per active slot. */
extern "C" void FUN_000cb408(Self *self)
{
    if (self->piyori == 0) {
        Banner *banner = (Banner *)FUN_00000bcc(0x1b0);
        if (banner)
            banner = FUN_000577ec(banner);
        self->piyori = banner;
    }
    self->piyori->Load("data/menu/game_eff/piyori/eff_piyori.i3r", "data/menu/game_eff/piyori/", 0, 0, 0, 0);
    FUN_00057ff4(self->piyori, 0, "data/menu/game_eff/piyori/eff_piyori.i3m", 0, 0);
    if (self->effect == 0) {
        Effect *effect = (Effect *)FUN_00000bcc(0x30);
        if (effect)
            effect = FUN_00054098(effect);
        self->effect = effect;
    }
    if (self->anim == 0) {
        Anim *anim = (Anim *)FUN_00000bcc(0x10);
        if (anim)
            anim = FUN_0005697c(anim);
        self->anim = anim;
    }
    int court = DAT_003e95e0->court;
    if (court == 3 || court == 5 || court == 9 || court == 13 || court == 15) {
        FUN_0005427c(self->effect, "data/menu/game_eff/footprint/eff_tobitsuki_zuza.i3r", "data/menu/game_eff/footprint/", 0, 0, 0, 0);
        FUN_00056a58(self->anim, "data/menu/game_eff/footprint/eff_tobitsuki_zuza.i3m", 0);
    } else if (court == 2 || court == 4 || court == 7 || court == 16 || court == 17 || court == 20) {
        FUN_0005427c(self->effect, "data/menu/game_eff/footprint/eff_tobitsuki_zuza2.i3r", "data/menu/game_eff/footprint/", 0, 0, 0, 0);
        FUN_00056a58(self->anim, "data/menu/game_eff/footprint/eff_tobitsuki_zuza2.i3m", 0);
    } else if (court == 1 || court == 6 || court == 14 || court == 18) {
        FUN_0005427c(self->effect, "data/menu/game_eff/footprint/eff_tobitsuki_zuza3.i3r", "data/menu/game_eff/footprint/", 0, 0, 0, 0);
        FUN_00056a58(self->anim, "data/menu/game_eff/footprint/eff_tobitsuki_zuza3.i3m", 0);
    } else {
        FUN_0005427c(self->effect, "data/menu/game_eff/footprint/eff_tobitsuki_zuza.i3r", "data/menu/game_eff/footprint/", 0, 0, 0, 0);
        FUN_00056a58(self->anim, "data/menu/game_eff/footprint/eff_tobitsuki_zuza.i3m", 0);
    }
    if (!(self->prints)) { FUN_000cb244(DAT_0037c690, DAT_0037cbb0, DAT_0037c6c8, 394); for (;;) {} }
    if (!(self->flags)) { FUN_000cb244(DAT_0037c690, DAT_0037cbc4, DAT_0037c6c8, 395); for (;;) {} }
    if (!(self->effect)) { FUN_000cb244(DAT_0037c690, DAT_0037cbd4, DAT_0037c6c8, 396); for (;;) {} }
    if (!(self->anim)) { FUN_000cb244(DAT_0037c690, DAT_0037cbe4, DAT_0037c6c8, 397); for (;;) {} }
    for (int i = 0; i < 4; i++) {
        self->flags[i] = 0;
        if (DAT_003e19f0->players[i]) {
            self->prints[i].SetEffect(self->effect);
            FUN_00058090(&self->prints[i], 0, self->anim, 0);
            FUN_000587ac(&self->prints[i], 0.0f, 0, 0);
            Sprite *sprite = &self->prints[i];
            FUN_00059ba8(1.0f, sprite, -1);
            sprite->alpha = 1.0f;
            sprite = &self->prints[i];
            FUN_00059ac0(sprite, 1, -1);
            sprite->visible = 1;
            sprite = &self->prints[i];
            FUN_00059d68(sprite, -1);
            sprite->alpha2 = sprite->alpha;
        }
    }
}

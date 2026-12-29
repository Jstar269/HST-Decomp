/* HSTMATCH module=EBOOT.BIN start=0x000f4260 end=0x000f4c9c symbol=FUN_000f4260 lang=c++ data=0x002d812c */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): reads the games and points of a player through getters; exact match verified; names and types await human review. MATCH-PENDING matching idiom: SetGames and SetPoints do the same in two spellings; with one of them for both, 9 or 17 words differ. */
/* One frame of the score board: slides the board in, turns the digits that changed over like the leaves of a flip clock and lights the lamp next to them. */
#pragma inline_depth(8)
extern "C" float fabsf(float);

#include "hst/score_board.h"

extern Match *DAT_00338b44;
extern SpriteDef DAT_002d7cf4[SPRITE_COUNT];
extern const Leaf DAT_002c0b30[10][2];
extern const unsigned char DAT_002c0bf8[BLINK_FRAMES];
extern const unsigned char DAT_002c0c34[];
extern "C" {
void FUN_00103128(ScoreBoard *);
Sprite *FUN_000f4c9c(ScoreBoard *, int);
}

/* Shows the last digit of a player's games, as one of the ten frames from `first` on; SetPoints does the same. */
static inline void SetGames(Sprite *sprite, int first, int games)
{
    first += games % 10;
    sprite->SetFrame(first);
}

static inline void SetPoints(Sprite *sprite, int first, int points)
{
    sprite->SetFrame(first + points % 10);
}

/* The body of FUN_000ede98: a step towards the goal, or the goal itself once it is near enough. */
static inline float Approach(float value, float goal, float rate, float limit)
{
    float d = goal - value;
    if (fabsf(d) >= limit)
        value = value + rate * d;
    else
        value = goal;
    return value;
}

static inline int Clamp(const int &v, const int &lo, const unsigned &hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static inline void Place(ScoreBoard *self, int id, const Leaf *leaf, const short &x, const short &y)
{
    float scale = 1.0f;
    if (id >= FIRST_SMALL_SPRITE)
        scale = SMALL_SCALE;
    FUN_000f4c9c(self, id)->x0 = x + leaf->x0 * scale;
    FUN_000f4c9c(self, id)->y0 = y + leaf->y0;
    FUN_000f4c9c(self, id)->x1 = x + leaf->x1 * scale;
    FUN_000f4c9c(self, id)->y1 = y + leaf->y1;
    FUN_000f4c9c(self, id)->color = (unsigned char)PERCENT(leaf->alpha) << 24 | FUN_000f4c9c(self, id)->color & 0xffffff;
}

/* Moves one leaf of a digit; without a player it is one of the digits that both share. */
static inline void Turn(ScoreBoard *self, int player, int digit, int half, const Leaf *leaf)
{
    if (player < 0) {
        int id = digit + half;
        if ((digit == 66 || digit == 72) && !self->show_all)
            FUN_000f4c9c(self, id)->color = FUN_000f4c9c(self, id)->color & 0xffffff;
        else
            Place(self, id, leaf, self->other_x[half], self->other_y[half]);
    } else if (self->changed[player][half]) {
        int id = digit + half;
        Place(self, id, leaf, self->x[player][half], self->y[player][half]);
    }
}

extern "C" void FUN_000f4260(ScoreBoard *self)
{
    static int turn_frame = 10;

    FUN_00103128(self);
    if (self->time >= SLIDE_START)
        self->slide = Approach(self->slide, 0.0f, SLIDE_RATE, 0.0f);
    self->layer->x = (float)(int)(SLIDE_DISTANCE * self->slide);
    self->layer->Update();

    for (int i = 0; i < 2; i++) {
        self->sprite[i]->SetAlpha(PERCENT(DAT_002c0bf8[self->time % (unsigned)BLINK_FRAMES]));
        if (self->time == turn_frame) {
            SetGames(self->sprite[SPRITE_DIGIT + 2 + 4 * i], DAT_002d7cf4[SPRITE_DIGIT + 2 + 4 * i].frame, DAT_00338b44->GetGames(i));
            SetPoints(self->sprite[SPRITE_DIGIT + 3 + 4 * i], DAT_002d7cf4[SPRITE_DIGIT + 3 + 4 * i].frame, DAT_00338b44->GetPoints(i));
            self->changed[i][0] = self->sprite[SPRITE_DIGIT + 4 * i]->frame != self->sprite[SPRITE_DIGIT + 2 + 4 * i]->frame;
            self->changed[i][1] = self->sprite[SPRITE_DIGIT + 1 + 4 * i]->frame != self->sprite[SPRITE_DIGIT + 3 + 4 * i]->frame;
        }
        for (int j = 0; j < 2; j++) {
            int step = Clamp(self->time - turn_frame, 0, 9u);
            int id = SPRITE_DIGIT + 4 * i + 2 * j;
            const Leaf *leaf = &DAT_002c0b30[step][j];
            Turn(self, i, id, 0, leaf);
            Turn(self, i, id, 1, leaf);
        }
        if (self->changed[i][0] || self->changed[i][1]) {
            int step = Clamp(self->time - turn_frame, 0, 29u);
            int id = self->changed[i][0] ? SPRITE_LAMP_LEFT + i : SPRITE_LAMP_RIGHT + i;
            unsigned char light = DAT_002c0c34[step];
            self->sprite[id]->SetRed(light * 243 / 100);
            self->sprite[id]->SetGreen(light * 222 / 100);
            self->sprite[id]->SetBlue(light * 20 / 100);
            self->sprite[id]->SetAlpha(light * 51 / 100 + 51);
        }
    }
    ++self->time;
}

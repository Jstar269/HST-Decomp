/* HSTMATCH module=hstp_trans_main.prx start=0x001baf04 end=0x001bb56c symbol=FUN_001baf04 lang=c++ */
/* Reconstruction by an AI agent: port of team_page_draw_001ad89c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Redraws the team page: the up/down arrows and the number of each team's row, then the four player names. With
   rules kind 0 or 4 only one name per team is shown. `active` shows the cursor on the chosen team. */
#include "hst/match_entry_screen.h"

extern "C" {
extern const char DAT_003899a4[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003899d0[];   /* "strlen(pProfile->GetPlayerName())>0" */
extern const char DAT_003899f4[];   /* "kak_sprite.cpp" */
unsigned FUN_00014a40(const char *text);
void FUN_001b8b34(const char *format, ...);
MatchLobby *FUN_001aa91c(void);
LocalProfile *FUN_00177d40(void);
const char *FUN_0020d1e0(int table, int column, int row);
void FUN_00105470(ScreenIcon *icon, int hidden);
void FUN_00113a50(ScreenText *text);
void FUN_00111b58(ScreenWidget *cursor, int index, int animate);
}

enum {
    TEAMS = 2, ARROW_LEFT_ITEM = 89, ARROW_RIGHT_ITEM = 90, ROW_ITEM = 93, FRAME_ITEM = 95,
    SINGLE_LABEL = 7, PAIR_LABEL = 9, LAST_LABEL = 12, RULES_FREE = 0, RULES_SINGLES = 4
};

#define HST_ASSERT(cond, text, line) do { if (!(cond)) { FUN_001b8b34(DAT_003899a4, text, DAT_003899f4, line); for (;;) {} } } while (0)

static inline void SetText(ScreenText *text, const char *value, int fixed)
{
    text->text = value;
    text->fixedSize = fixed;
    FUN_00113a50(text);
}

extern "C" void FUN_001baf04(TeamScreen *self, bool active)
{
    int team = FUN_001aa91c()->team;
    TeamRow *rows = FUN_001aa91c()->teamRows;
    for (int i = 0; i < TEAMS; i++) {
        ScreenItem *number = &self->items[ROW_ITEM + i];
        ScreenItem *left = &self->items[ARROW_LEFT_ITEM + i * 2];
        ScreenItem *right = &self->items[ARROW_RIGHT_ITEM + i * 2];
        ScreenItem *frame = &self->items[FRAME_ITEM + i];
        if (active) {
            if (team == i) {
                if (rows[i].value <= 0) {
                    FUN_00105470(left->icon, 0);
                    FUN_00105470(right->icon, 1);
                } else if (rows[i].value >= 2) {
                    FUN_00105470(left->icon, 1);
                    FUN_00105470(right->icon, 0);
                } else {
                    FUN_00105470(left->icon, 0);
                    FUN_00105470(right->icon, 0);
                }
                FUN_00105470(frame->icon, 0);
            } else {
                FUN_00105470(left->icon, 1);
                FUN_00105470(right->icon, 1);
                FUN_00105470(frame->icon, 1);
            }
        } else {
            FUN_00105470(left->icon, 1);
            FUN_00105470(right->icon, 1);
            FUN_00105470(frame->icon, 1);
        }
        number->icon->SetOffset(rows[i].Get());
    }
    MatchRules *rules = &FUN_001aa91c()->rules;
    for (int i = SINGLE_LABEL; i <= LAST_LABEL; i++)
        self->labels[i].text->Hide(1);
    switch (rules->kind) {
    case RULES_FREE:
    case RULES_SINGLES:
        for (int i = 0; i < MATCH_PLAYERS; i++) {
            bool hidden = false;
            PlayerEntry *player = &FUN_001aa91c()->players[i];
            if (player->hidden)
                hidden = true;
            if (i == 0 || i == 2) {
                ScreenLabel *label = i == 0 ? &self->labels[SINGLE_LABEL] : &self->labels[SINGLE_LABEL + 1];
                label->text->Hide(0);
                if (FUN_001aa91c()->links->joined[i] == 0) {
                    SetText(label->text, FUN_0020d1e0(TEXT_COMMON, 0, 0), 0);
                } else if (hidden) {
                    SetText(label->text, FUN_0020d1e0(TEXT_COMMON, 0, 0), 0);
                } else {
                    switch (FUN_001aa91c()->nameKind[i]) {
                    case NAME_LOCAL:
                        SetText(label->text, FUN_00177d40()->name, 0);
                        break;
                    case NAME_CHARACTER:
                        SetText(label->text, FUN_0020d1e0(TEXT_CHARACTER, 0, FUN_001aa91c()->names[i]->id), 0);
                        break;
                    case NAME_NPC:
                        SetText(label->text, FUN_0020d1e0(TEXT_NPC, 0, FUN_001aa91c()->names[i]->id), 0);
                        break;
                    case NAME_NETWORK:
                        HST_ASSERT(FUN_00014a40(player->name) > 0, DAT_003899d0, 3062);
                        SetText(label->text, player->name, 0);
                        break;
                    }
                }
            }
        }
        break;
    default:
        for (int i = 0; i < MATCH_PLAYERS; i++) {
            ScreenLabel *label = &self->labels[PAIR_LABEL + i];
            PlayerEntry *player = &FUN_001aa91c()->players[i];
            bool hidden = false;
            if (player->hidden)
                hidden = true;
            label->text->Hide(0);
            if (FUN_001aa91c()->links->joined[i] == 0) {
                SetText(label->text, FUN_0020d1e0(TEXT_COMMON, 0, 0), 0);
            } else if (hidden) {
                SetText(label->text, FUN_0020d1e0(TEXT_COMMON, 0, 0), 0);
            } else {
                switch (FUN_001aa91c()->nameKind[i]) {
                case NAME_LOCAL:
                    SetText(label->text, FUN_00177d40()->name, 0);
                    break;
                case NAME_CHARACTER:
                    SetText(label->text, FUN_0020d1e0(TEXT_CHARACTER, 0, FUN_001aa91c()->names[i]->id), 0);
                    break;
                case NAME_NPC:
                    SetText(label->text, FUN_0020d1e0(TEXT_NPC, 0, FUN_001aa91c()->names[i]->id), 0);
                    break;
                case NAME_NETWORK:
                    HST_ASSERT(FUN_00014a40(player->name) > 0, DAT_003899d0, 3109);
                    SetText(label->text, player->name, 0);
                    break;
                }
            }
        }
        break;
    }
    if (active) {
        self->cursor->Hide(0);
        FUN_00111b58(self->cursor, team, 0);
    }
}

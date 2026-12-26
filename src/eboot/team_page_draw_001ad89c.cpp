/* HSTMATCH module=EBOOT.BIN start=0x001ad89c end=0x001ade94 symbol=FUN_001ad89c lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Redraws the team page: the up/down arrows and the number of each team's row, then the four player names. With
   rules kind 0 or 4 only one name per team is shown. `active` shows the cursor on the chosen team. */
#include "hst/match_entry_screen.h"

extern "C" {
MatchLobby *FUN_0019d474(void);
LocalProfile *FUN_0016bb7c(void);
const char *FUN_001fea10(int table, int column, int row);
void FUN_000ffb3c(ScreenIcon *icon, int hidden);
void FUN_0010d4a8(ScreenText *text);
void FUN_0010b980(ScreenWidget *cursor, int index, int animate);
}

enum {
    TEAMS = 2, ARROW_LEFT_ITEM = 89, ARROW_RIGHT_ITEM = 90, ROW_ITEM = 93, FRAME_ITEM = 95,
    SINGLE_LABEL = 7, PAIR_LABEL = 9, LAST_LABEL = 12, RULES_FREE = 0, RULES_SINGLES = 4
};

static inline void SetText(ScreenText *text, const char *value, int fixed)
{
    text->text = value;
    text->fixedSize = fixed;
    FUN_0010d4a8(text);
}

extern "C" void FUN_001ad89c(TeamScreen *self, bool active)
{
    int team = FUN_0019d474()->team;
    TeamRow *rows = FUN_0019d474()->teamRows;
    for (int i = 0; i < TEAMS; i++) {
        ScreenItem *number = &self->items[ROW_ITEM + i];
        ScreenItem *left = &self->items[ARROW_LEFT_ITEM + i * 2];
        ScreenItem *right = &self->items[ARROW_RIGHT_ITEM + i * 2];
        ScreenItem *frame = &self->items[FRAME_ITEM + i];
        if (active) {
            if (team == i) {
                if (rows[i].value <= 0) {
                    FUN_000ffb3c(left->icon, 0);
                    FUN_000ffb3c(right->icon, 1);
                } else if (rows[i].value >= 2) {
                    FUN_000ffb3c(left->icon, 1);
                    FUN_000ffb3c(right->icon, 0);
                } else {
                    FUN_000ffb3c(left->icon, 0);
                    FUN_000ffb3c(right->icon, 0);
                }
                FUN_000ffb3c(frame->icon, 0);
            } else {
                FUN_000ffb3c(left->icon, 1);
                FUN_000ffb3c(right->icon, 1);
                FUN_000ffb3c(frame->icon, 1);
            }
        } else {
            FUN_000ffb3c(left->icon, 1);
            FUN_000ffb3c(right->icon, 1);
            FUN_000ffb3c(frame->icon, 1);
        }
        number->icon->SetOffset(rows[i].Get());
    }
    MatchRules *rules = &FUN_0019d474()->rules;
    for (int i = SINGLE_LABEL; i <= LAST_LABEL; i++)
        self->labels[i].text->Hide(1);
    switch (rules->kind) {
    case RULES_FREE:
    case RULES_SINGLES:
        for (int i = 0; i < MATCH_PLAYERS; i++) {
            bool hidden = false;
            PlayerEntry *player = &FUN_0019d474()->players[i];
            if (player->hidden)
                hidden = true;
            if (i == 0 || i == 2) {
                ScreenLabel *label = i == 0 ? &self->labels[SINGLE_LABEL] : &self->labels[SINGLE_LABEL + 1];
                label->text->Hide(0);
                if (FUN_0019d474()->links->joined[i] == 0) {
                    SetText(label->text, FUN_001fea10(TEXT_COMMON, 0, 0), 0);
                } else if (hidden) {
                    SetText(label->text, FUN_001fea10(TEXT_COMMON, 0, 0), 0);
                } else {
                    switch (FUN_0019d474()->nameKind[i]) {
                    case NAME_LOCAL:
                        SetText(label->text, FUN_0016bb7c()->name, 0);
                        break;
                    case NAME_CHARACTER:
                        SetText(label->text, FUN_001fea10(TEXT_CHARACTER, 0, FUN_0019d474()->names[i]->id), 0);
                        break;
                    case NAME_NPC:
                        SetText(label->text, FUN_001fea10(TEXT_NPC, 0, FUN_0019d474()->names[i]->id), 0);
                        break;
                    case NAME_NETWORK:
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
            PlayerEntry *player = &FUN_0019d474()->players[i];
            bool hidden = false;
            if (player->hidden)
                hidden = true;
            label->text->Hide(0);
            if (FUN_0019d474()->links->joined[i] == 0) {
                SetText(label->text, FUN_001fea10(TEXT_COMMON, 0, 0), 0);
            } else if (hidden) {
                SetText(label->text, FUN_001fea10(TEXT_COMMON, 0, 0), 0);
            } else {
                switch (FUN_0019d474()->nameKind[i]) {
                case NAME_LOCAL:
                    SetText(label->text, FUN_0016bb7c()->name, 0);
                    break;
                case NAME_CHARACTER:
                    SetText(label->text, FUN_001fea10(TEXT_CHARACTER, 0, FUN_0019d474()->names[i]->id), 0);
                    break;
                case NAME_NPC:
                    SetText(label->text, FUN_001fea10(TEXT_NPC, 0, FUN_0019d474()->names[i]->id), 0);
                    break;
                case NAME_NETWORK:
                    SetText(label->text, player->name, 0);
                    break;
                }
            }
        }
        break;
    }
    if (active) {
        self->cursor->Hide(0);
        FUN_0010b980(self->cursor, team, 0);
    }
}

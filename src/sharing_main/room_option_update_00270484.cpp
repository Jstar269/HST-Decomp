/* HSTMATCH module=hstp_trans_main.prx start=0x00270484 end=0x0027218c symbol=FUN_00270484 lang=c++ rodata=0x002dadc0 helpers=FUN_0026fdfc@0x0026fdfc-0x0026fe28 */
/* Reconstruction by an AI agent: port of room_option_update_0025f65c.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* One frame of the option menu of a game with others: moves the cursor past the rows that are fixed, takes over what the
   host has announced, then changes an option, draws lots for all of them or finishes the menu, and shows the rows, the
   icons of the teams, the court and the help. */
#include "hst/room_option_menu.h"
#include "hst/pad_state.h"

#pragma inline_depth(8)

#define ScreenPanel DAT_003e1a00
#define ROOM_MENU DAT_003e1a08
#define FIXED_RULES DAT_003eaaf6
#define PAD DAT_003751d4
#define SOUNDS DAT_003eaad8
#define SAVE DAT_003ea8e8
#define VOICE_FIRST DAT_003a68a4
#define VOICE_LAST DAT_003a68a8
#define TEAM_ICONS DAT_002dacb8
#define TEXT_GAME_SHARING DAT_003a67ac
#define TEXT_ROOM_SIZE DAT_002ce9f8
#define TEXT_VOICES DAT_003a68ac
#define TEXT_VOICE DAT_003a68c4
#define TEXT_VOICE_CHOSEN DAT_003a68cc
#define TEXT_FLIP_RANGE DAT_002dae08
#define TEXT_TEST_RANGE DAT_002d6fe4
#define TEXT_RESET_RANGE DAT_002dade4
#define DebugPrint FUN_0026fdfc
#define Abort FUN_0000d530
#define GetReent FUN_0000fe3c
#define CursorSelect FUN_00111aa4
#define CursorSlide FUN_00111bf8
#define PadHold FUN_0001de88
#define HideSprite FUN_00105470
#define PlaySound FUN_001bfc3c
#define MenuEnterState FUN_0026f4c0
#define MenuShowRules FUN_0026fac8
#define JudgeValue FUN_00263998
#define JudgeCount FUN_00263a60
#define JudgeShow FUN_00263808
#define JudgeRefresh FUN_002637c0
#define CourtValue FUN_00263d94
#define CourtCount FUN_00263dec
#define CourtShow FUN_00263b28
#define CourtMask FUN_001e82ac
#define ChoiceCount FUN_00263ee8
#define ChoiceText FUN_00263df4
#define TextLayout FUN_00113a50
#define HelpSetText FUN_002636c0
#define EntryClear FUN_002721d0
#define RoomClearUnk10 FUN_002721c8
#define RulesClear FUN_0008e860
#define ProfileClear FUN_0027218c
#define StringCopy FUN_000149a8
#define Random FUN_0001342c
#define RandomSeed FUN_000133f4
#define RandomBelow FUN_001aa810
#define GetHelpPanel FUN_0008f170
#define PanelSetDepth FUN_00108e6c
#define PanelSetPriority FUN_001090f4
#define memset FUN_000114c0

struct ScreenPanelObj {
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void SetPriority(int priority); /* +0x1c */
    virtual void SetDepth(float depth);     /* +0x20 */
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void Update();                  /* +0x34 */
};

struct HelpPanel {
    virtual void d0();
    virtual void d1();
    virtual void Update();                  /* +0x10 */
};

struct RoomMenu;
struct File;
struct Reent {
    int error;
    File *in;
    File *out;
    File *err;                      /* 0x0c */
};

/* The part of the save data that a new room takes over. */
enum { VOICES = 8 };
struct PlayerRecord {
    char pad000[0xfe1];
    unsigned char voice[VOICES];    /* 0xfe1 */
    const unsigned char *Voice(int i) const
    {
        if (i >= 0 && i < VOICES)
            return &voice[i];
        return 0;
    }
};
struct SaveData {
    char pad0000[0x20];
    char userName[0x80 - 0x20];     /* 0x0020 */
    PlayerRecord record;            /* 0x0080 */
    char pad1069[0x10ba - 0x1069];
    unsigned short judgeVoice;      /* 0x10ba */
    unsigned char randomVoice;      /* 0x10bc */
    char pad10bd[0x10d4 - 0x10bd];
    int unk10d4;                    /* 0x10d4 */
};

/* Object without data that draws the numbers. */
struct RandomSource {
    char unused;
    RandomSource() : unused(0) {}
};

extern "C" {
static void DebugPrint(...) { }
void Abort(void);
Reent *GetReent(void);
void CursorSelect(OptionCursor *, int item, int);
bool CursorSlide(OptionCursor *, int *value, int count, int wrap);
void PadHold(PadState *, int buttons, int on);
void HideSprite(OptionSprite *, bool hidden);
int PlaySound(char *, int sound);
void MenuEnterState(RoomOptionMenu *, int state);
void MenuShowRules(RoomOptionMenu *);
int JudgeValue(JudgeRow *, int index);
int JudgeCount(JudgeRow *);
void JudgeShow(JudgeRow *, int index);
void JudgeRefresh(JudgeRow *, bool);
int CourtValue(CourtRow *, int index);
int CourtCount(CourtRow *);
void CourtShow(CourtRow *);
int CourtMask(CourtRow *);
int ChoiceCount(int kind);
const char *ChoiceText(int kind, int value);
void TextLayout(OptionText *);
void HelpSetText(int group, int index);
void EntryClear(PlayerEntry *);
void RoomClearUnk10(TwoWords *);
void RulesClear(RoomRules *);
void ProfileClear(ShortProfile *);
char *StringCopy(char *, const char *);
int Random(void);
void RandomSeed(unsigned seed);
unsigned RandomBelow(RandomSource *, unsigned count);
HelpPanel *GetHelpPanel(RoomMenu *);
void PanelSetDepth(float depth, HelpPanel *);
void PanelSetPriority(HelpPanel *, int priority);
void *memset(void *, int value, unsigned size);
extern ScreenPanelObj *ScreenPanel;
extern RoomMenu *ROOM_MENU;
extern unsigned char FIXED_RULES;
extern PadState *PAD;
extern char SOUNDS[];
extern SaveData *SAVE;
extern const int VOICE_FIRST, VOICE_LAST;
extern const int TEAM_ICONS[][ICONS];
extern const char TEXT_GAME_SHARING[], TEXT_ROOM_SIZE[], TEXT_VOICES[], TEXT_VOICE[], TEXT_VOICE_CHOSEN[];
extern const char TEXT_FLIP_RANGE[], TEXT_TEST_RANGE[], TEXT_RESET_RANGE[];
}

enum { PAD_DOWN = 0x40 };
enum { SOUND_CURSOR = 1, SOUND_DECIDE = 3, SOUND_CANCEL = 4, SOUND_REFUSE = 5, SOUND_SHUFFLE = 6 };
enum { SELECT_KEEP, SELECT_REDRAW };
enum { ROW_COURT = 5, ROW_DECIDE = 6 };  /* rows of the cursor: the first one shown is OPTION_TEAMS */
enum { COURT_SPECIAL_1 = 16, COURT_SPECIAL_2, COURT_SPECIAL_3, COURT_SPECIAL_END };
enum { MENU_CLOSED = 4, HELP_GROUP = 8, HELP_GROUP_JOINED, HELP_GROUP_COURT = 44 };

inline bool FlagSet::test(unsigned pos) const
{
    if (pos >= FLAG_SET_BITS) {
        DebugPrint(GetReent()->err, TEXT_TEST_RANGE);
        Abort();
    }
    return (bits & (1u << pos)) != 0;
}

inline void FlagSet::flip(unsigned pos)
{
    if (pos >= FLAG_SET_BITS) {
        DebugPrint(GetReent()->err, TEXT_FLIP_RANGE);
        Abort();
    }
    unsigned mask = 1u << pos;
    if (bits & mask)
        bits &= ~mask;
    else
        bits |= mask;
}

inline void FlagSet::reset(unsigned pos)
{
    if (pos >= FLAG_SET_BITS) {
        DebugPrint(GetReent()->err, TEXT_RESET_RANGE);
        Abort();
    }
    bits &= ~(1u << pos);
}

static inline bool Pressed(int state) { return !(state != 0); }
static inline int Clamp(const int &v, const int &lo, const int &hi) { return v < lo ? lo : (hi < v ? hi : v); }

static inline unsigned Scramble(int seed)
{
    seed = seed * 0x343fd + 0x269ec3;
    return (seed >> 16) & 0x7fff;
}

/* A number from 0 to count - 1. */
static inline int RandomIndex(int count)
{
    float t = (1.0f / 32768.0f) * (float)Scramble(Random());
    return (int)((float)count * t);
}

static inline void Swap(int &a, int &b)
{
    int old = a;
    a = b;
    b = old;
}

struct RandomAccessTag {};
static inline int Distance(int *first, int *last, RandomAccessTag) { return last - first; }

static inline void Shuffle(int *first, int *last)
{
    int count = Distance(first, last, RandomAccessTag());
    if (count > 1) {
        for (--last; first < last; ++first, --count) {
            RandomSource random;
            Swap(*first, first[RandomBelow(&random, count)]);
        }
    }
}

static inline void SetText(OptionText *w, const char *text, int align)
{
    w->text = text;
    w->align = align;
    TextLayout(w);
}

static inline int RowCount(OptionRow *row)
{
    if (row->kind == ROW_JUDGES)
        return JudgeCount(row->judges);
    else if (row->kind == ROW_COURTS)
        return CourtCount(row->courts);
    else
        return ChoiceCount(row->kind);
}

static inline void RowShow(OptionRow *row)
{
    int value = row->value;
    if (row->kind == ROW_JUDGES)
        value = JudgeValue(row->judges, value);
    else if (row->kind == ROW_COURTS)
        value = CourtValue(row->courts, value);
    SetText(row->text, ChoiceText(row->kind, value), 1);
}

static inline void RowSet(RoomOptionMenu *self, int option, int value)
{
    int &old = self->Value(option);
    OptionRow &row = self->Row(option);
    old = value;
    RowShow(&row);
}

static inline void RoomReset(RoomInfo *info)
{
    memset(info, 0, sizeof(RoomInfo));
    for (unsigned i = 0; i < ROOM_PEERS; i++) {
        EntryClear(&info->entries[i]);
        info->entries[i].name[0] = 0;
    }
    RoomClearUnk10(&info->unk10);
    RulesClear(&info->rules);
    ProfileClear(&info->profile);
    DebugPrint(TEXT_ROOM_SIZE, sizeof(RoomInfo));
}

static inline bool SameRules(const RoomRules &a, const RoomRules &b)
{
    for (int i = 0; i < RULE_COUNT; i++) {
        if (a.value[i] != b.value[i])
            return false;
    }
    for (int i = 0; i < 2; i++) {
        if (a.unk1c[i] != b.unk1c[i] || a.unk24[i] != b.unk24[i])
            return false;
    }
    return true;
}

/* One of the three special courts is on show in the room of another player. */
static inline bool CourtIsSpecial(RoomOptionMenu *self, int row)
{
    if (row != ROW_COURT)
        return false;
    int court = CourtValue(&self->courts, self->Value(row + 1));
    return self->joined != 0 && court >= COURT_SPECIAL_1 && court < COURT_SPECIAL_END;
}

static inline void ShowCourtKeys(RoomOptionMenu *self, int shown)
{
    if (self->joined && (!self->canChoose || FIXED_RULES)) {
        HideSprite(self->courtKey[0], 1);
        HideSprite(self->courtKey[1], 1);
        HideSprite(self->courtArrow[0], 1);
        HideSprite(self->courtArrow[1], 1);
    } else {
        if (self->canChoose) {
            HideSprite(self->courtKey[0], 0);
            HideSprite(self->courtKey[1], 0);
        }
        HideSprite(self->courtArrow[0], shown);
        HideSprite(self->courtArrow[1], shown);
    }
}

static inline bool IsChosen(const RoomOptionMenu &menu, int court) { return menu.courts.chosen.test(court); }
extern "C" void FUN_00270484(RoomOptionMenu *self)
{
    ScreenPanel->SetDepth(99980.0f);
    ScreenPanel->SetPriority(-256);
    ScreenPanel->Update();

    if (!self->joined && FIXED_RULES) {
        if (PAD->byte89.st0 == 0 || PAD->byte89.st2 == 0) {
            int item = self->cursor->item;
            CursorSelect(self->cursor, item == 0 ? ROW_DECIDE : 0, 0);
            if (item == ROW_DECIDE)
                PadHold(PAD, PAD_DOWN, 1);
        }
    } else if ((self->joined && self->canChoose && self->row[OPTION_PLAYERS].value == 1)
               || (!self->joined && self->row[OPTION_PLAYERS].value == 1)) {
        int item = self->cursor->item;
        if (PAD->byte89.st0 >= 0) {
            item = item == 4 ? 3 : item;
            CursorSelect(self->cursor, item, 0);
        } else if (PAD->byte89.st2 >= 0) {
            CursorSelect(self->cursor, item == 4 ? 5 : item, 0);
            if (item == 5)
                PadHold(PAD, PAD_DOWN, 1);
        }
    }

    int row = self->cursor->item;
    if (self->joined) {
        if (self->canChoose && !FIXED_RULES)
            row++;
    } else if (self->row[OPTION_PLAYERS].value == 1) {
        row++;
    }

    if (self->joined && (!self->canChoose || FIXED_RULES)) {
        ShowCourtKeys(self, 1);
        if (!SameRules(self->shownRules, self->info->rules)) {
            self->shownRules = self->info->rules;
            MenuShowRules(self);
        }
    }

    if (self->cursor->moved)
        PlaySound(SOUNDS, SOUND_CURSOR);
    if (self->joined && Pressed(PAD->byte8b.st2)) {
        PlaySound(SOUNDS, SOUND_CANCEL);
        self->finished = 1;
    }
    if (!self->joined && Pressed(PAD->byte8b.st2)) {
        PlaySound(SOUNDS, SOUND_CANCEL);
        MenuEnterState(self, MENU_CLOSED);
        return;
    }

    if (self->frames >= 3 && PAD->byte88.st3 == 0) {
        PlaySound(SOUNDS, SOUND_CURSOR);
        CursorSelect(self->cursor, ROW_DECIDE, 0);
    } else if (self->cursor->decided || (!self->joined && Pressed(PAD->byte8b.st1))) {
        if (row == ROW_DECIDE) {
            PlaySound(SOUNDS, SOUND_DECIDE);
            if (!self->joined) {
                RoomReset(self->info);
                StringCopy(self->info->title, SAVE ? SAVE->userName : TEXT_GAME_SHARING);
                self->info->unk4e0 = SAVE ? SAVE->unk10d4 : 0;
            }
            for (int i = 0; i < OPTION_COUNT; i++) {
                if (i == OPTION_COURT)
                    self->info->rules.value[i] = CourtMask(&self->courts);
                else if (i == OPTION_JUDGE)
                    self->info->rules.value[i] = JudgeValue(&self->judges, self->row[i].value);
                else
                    self->info->rules.value[i] = self->row[i].value;
            }
            if (!self->joined) {
                if (!FIXED_RULES) {
                    if (SAVE->randomVoice) {
                        int voices[VOICES] = {0};
                        int count = 0;
                        DebugPrint(TEXT_VOICES);
                        for (int i = 0; i < VOICES; i++) {
                            if (SAVE) {
                                unsigned char kind = *SAVE->record.Voice(i);
                                if (kind == 4 || kind == 5) {
                                    voices[count++] = i;
                                    DebugPrint(TEXT_VOICE, voices[count - 1]);
                                }
                            }
                        }
                        int index = RandomIndex(count);
                        self->info->unk4d4 = Clamp(voices[index], VOICE_FIRST, VOICE_LAST);
                        self->info->unk4d8 = 0;
                        DebugPrint(TEXT_VOICE_CHOSEN, index, self->info->unk4d4);
                    } else {
                        self->info->unk4d4 = SAVE->judgeVoice;
                        self->info->unk4d8 = 0;
                    }
                } else {
                    self->info->unk4d4 = 0;
                    self->info->unk4d8 = 0;
                }
            }
            self->finished = 1;
        } else if (row == ROW_COURT && (!self->joined || (self->canChoose && !FIXED_RULES))) {
            int court = CourtValue(&self->courts, self->Value(row + 1));
            if (CourtIsSpecial(self, row)) {
                PlaySound(SOUNDS, SOUND_REFUSE);
            } else if (self->courts.chosen.count() < 2) {
                if ((court == COURT_SPECIAL_1
                     && (IsChosen(*self, COURT_SPECIAL_2) || IsChosen(*self, COURT_SPECIAL_3)))
                    || (court == COURT_SPECIAL_2
                        && (IsChosen(*self, COURT_SPECIAL_1) || IsChosen(*self, COURT_SPECIAL_3)))
                    || (court == COURT_SPECIAL_3
                        && (IsChosen(*self, COURT_SPECIAL_1) || IsChosen(*self, COURT_SPECIAL_2)))) {
                    PlaySound(SOUNDS, SOUND_REFUSE);
                } else {
                    PlaySound(SOUNDS, SOUND_DECIDE);
                    self->courts.chosen.flip(court);
                }
            } else {
                if (self->courts.chosen.test(court))
                    PlaySound(SOUNDS, SOUND_DECIDE);
                else
                    PlaySound(SOUNDS, SOUND_REFUSE);
                self->courts.chosen.reset(court);
            }
        } else {
            PlaySound(SOUNDS, SOUND_REFUSE);
            if (self->joined && (!self->canChoose || FIXED_RULES)) {
                for (int i = 0; i < ROWS_SHOWN; i++) {
                    OptionRow *option = &self->row[i + 1];
                    if (i != ROW_COURT) {
                        HideSprite(option->left, 1);
                        HideSprite(option->right, 1);
                    }
                }
            }
        }
        self->cursor->decided = 0;
    } else if (!self->joined && PAD->byte8b.st3 == 0 && !FIXED_RULES) {
        PlaySound(SOUNDS, SOUND_SHUFFLE);
        RandomSeed(self->frames);
        for (int i = 0; i < ROWS_SHOWN; i++) {
            OptionRow *option = &self->row[i + 1];
            if (i == ROW_COURT && self->row[OPTION_PLAYERS].value == 1)
                continue;
            if (i == ROW_COURT) {
                int count = CourtCount(&self->courts);
                int order[20];
                for (int k = 0; k < count - 3; k++)
                    order[k] = k;
                order[count - 3] = count - 3 + Random() % 3;
                Shuffle(order, &order[count - 2]);
                int chosen = Random() % 3;
                self->courts.chosen.bits = 0;
                switch (chosen) {
                case 2:
                    self->courts.chosen.flip(CourtValue(&self->courts, order[1]));
                case 1:
                    self->courts.chosen.flip(CourtValue(&self->courts, order[0]));
                    break;
                }
            } else {
                option->value = Random() % RowCount(option);
                if (i == 0 && self->row[OPTION_PLAYERS].value == 1)
                    option->value = 0;
                RowShow(option);
            }
        }
    } else if (row < ROWS_SHOWN) {
        for (int i = 0; i < ROWS_SHOWN; i++) {
            OptionRow *option = &self->row[i + 1];
            if (i == row) {
                bool moved = false;
                if (!(self->joined && (!self->canChoose || FIXED_RULES)) || (i == ROW_COURT && !FIXED_RULES)) {
                    if (i != 0 || self->row[OPTION_PLAYERS].value != 1)
                        moved = CursorSlide(self->cursor, &option->value, RowCount(option), 0);
                }
                if (moved) {
                    PlaySound(SOUNDS, SOUND_CURSOR);
                    CursorSelect(self->cursor, self->cursor->item, SELECT_REDRAW);
                    RowShow(option);
                }
                HideSprite(option->line, 0);
                if (self->joined && (!self->canChoose || FIXED_RULES) && !(i == ROW_COURT && !FIXED_RULES)) {
                    HideSprite(option->left, 1);
                    HideSprite(option->right, 1);
                    HideSprite(option->frame, 1);
                } else if (i == 0 && (self->row[OPTION_PLAYERS].value == 1 || self->joined)) {
                    HideSprite(option->left, 1);
                    HideSprite(option->right, 1);
                    HideSprite(option->frame, 0);
                } else {
                    HideSprite(option->left, option->value == 0);
                    HideSprite(option->right, option->value == RowCount(option) - 1);
                    HideSprite(option->frame, 1);
                }
            } else {
                HideSprite(option->line, 1);
                HideSprite(option->left, 1);
                HideSprite(option->right, 1);
                if ((i == 0 && (self->row[OPTION_PLAYERS].value == 1 || self->joined))
                    || (i == ROW_COURT && self->row[OPTION_PLAYERS].value == 1))
                    HideSprite(option->frame, 0);
                else
                    HideSprite(option->frame, 1);
            }

            if (FIXED_RULES) {
                RowSet(self, OPTION_3, 0);
                RowSet(self, OPTION_4, 0);
                RowSet(self, OPTION_5, 0);
                RowSet(self, OPTION_COURT, 2);
                self->courts.chosen.bits = 0;
                self->courts.chosen.bits |= 1u << COURT_SPECIAL_1;
                self->judges.fixed = FIXED_RULES != 0;
                JudgeRefresh(&self->judges, 1);
                RowSet(self, OPTION_JUDGE, 0);
                if (self->joined) {
                    HideSprite(option->frame, 1);
                    HideSprite(option->line, 0);
                } else {
                    switch (i) {
                    case 0:
                        HideSprite(option->frame, 1);
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        HideSprite(option->frame, 0);
                        break;
                    }
                }
            } else {
                if (i == 0 && self->row[OPTION_PLAYERS].value == 1) {
                    option->value = 0;
                    RowShow(option);
                }
                if (self->joined && !self->canChoose) {
                    HideSprite(option->frame, 1);
                    HideSprite(option->line, 0);
                }
                self->judges.fixed = FIXED_RULES != 0;
                JudgeRefresh(&self->judges, !self->joined || self->canChoose);
            }

            if (i == ROW_COURT) {
                if (CourtIsSpecial(self, i) && self->canChoose && !FIXED_RULES) {
                    option->text->SetTint(0x40000000);
                    ShowCourtKeys(self, 1);
                } else {
                    option->text->SetTint(0x80000000);
                    ShowCourtKeys(self, 0);
                }
            }
        }
        self->courtKey[0]->color = 0x80808080;
    } else {
        for (int i = 0; i < ROWS_SHOWN; i++) {
            OptionRow *option = &self->row[i + 1];
            HideSprite(option->line, 1);
            HideSprite(option->left, 1);
            HideSprite(option->right, 1);
        }
        self->courtKey[0]->color = self->courtColor;
    }

    if (self->row[OPTION_TEAMS].value == 0) {
        HideSprite(self->icon[0], 1);
        HideSprite(self->icon[1], 0);
        HideSprite(self->icon[2], 0);
        HideSprite(self->icon[3], 1);
        self->icon[1]->MoveTo((self->iconX[0] + self->iconX[1]) / 2);
        self->icon[2]->MoveTo((self->iconX[2] + self->iconX[3]) / 2);
        if (self->joined) {
            self->icon[1]->SetFrame(self->iconFrame);
            self->icon[2]->SetFrame(self->iconFrame + 1);
        }
    } else {
        for (unsigned i = 0; i < ICONS; i++) {
            HideSprite(self->icon[i], 0);
            self->icon[i]->MoveTo(self->iconX[i]);
            if (self->joined)
                self->icon[i]->SetFrame(self->iconFrame + TEAM_ICONS[self->info->teamPattern][i]);
        }
    }

    JudgeShow(&self->judges, self->row[OPTION_JUDGE].value);
    CourtShow(&self->courts);
    HideSprite(self->courtMark, !self->courts.chosen.test(CourtValue(&self->courts, self->Value(OPTION_COURT))));

    int frame;
    if (self->joined) {
        if (self->canChoose && !FIXED_RULES)
            frame = self->titleFrame + 2;
        else
            frame = self->titleFrame + 4;
    } else {
        frame = self->titleFrame;
    }
    self->title->SetFrame(frame);
    if (self->joined)
        SetText(self->name, self->info->title, 1);
    else
        SetText(self->name, SAVE ? SAVE->userName : TEXT_GAME_SHARING, 1);

    int group = HELP_GROUP;
    if (self->joined && (!self->canChoose || FIXED_RULES))
        group = HELP_GROUP_JOINED;
    int index = row + 2;
    switch (row) {
    case ROW_DECIDE:
        index = 0;
        break;
    case ROW_COURT:
        group = HELP_GROUP_COURT;
        index = CourtValue(&self->courts, self->Value(OPTION_COURT));
        if (index >= COURT_SPECIAL_1)
            index -= 7;
        break;
    }
    if (CourtIsSpecial(self, row) && self->canChoose && !FIXED_RULES)
        HelpSetText(HELP_GROUP, 9);
    else
        HelpSetText(group, index);

    PanelSetDepth(100000.0f, GetHelpPanel(ROOM_MENU));
    PanelSetPriority(GetHelpPanel(ROOM_MENU), -1);
    GetHelpPanel(ROOM_MENU)->Update();
}

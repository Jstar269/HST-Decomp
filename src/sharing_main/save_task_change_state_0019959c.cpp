/* HSTMATCH module=hstp_trans_main.prx start=0x0019959c end=0x0019b92c symbol=FUN_0019959c lang=c++ rodata=0x002d2a54 helpers=FUN_00199570@0x00199570-0x0019959c,__dt__7StrPairFv@0x0019b92c-0x0019b98c */
/* Reconstruction by an AI agent: port of save_task_change_state_0018cdbc.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* SaveTaskBody::ChangeState (named by its message): enters a state of the save task. A state starts the save utility,
   shows a message or its question, or opens the keyboard for the user's name; the idle state takes the next request. */
#define HST_TEXT_BANK_SHARING
#include "hst/text_bank_lookup.h"
#include "hst/save_task_body.h"

#pragma inline_depth(8)

#define DebugPrint FUN_00199570
#define ChangeState FUN_0019959c
#define GetTextBank FUN_001991d4
#define GetText FUN_0019b98c
#define PackAdd FUN_000c4230
#define PackStart FUN_000c43b4
#define QueuePush FUN_0019d1fc
#define QueuePop FUN_0019d16c
#define DialogHide FUN_00108f54
#define DialogShow FUN_0011fe78
#define DialogShowTimed FUN_0011fe84
#define StringFormat FUN_000143b0
#define StringLength FUN_00014a40
#define StringCopy FUN_000149a8
#define StringAppend FUN_00014788
#define StringFromWide FUN_00045830
#define WideText FUN_0004587c
#define TimeStampUpdate FUN_002bd594
#define FramesToTime FUN_002bd4c8
#define KeyboardOpen FUN_001a5d3c
#define RecordConvert FUN_001ccf20
#define TextWrap FUN_001a4bcc
#define DIALOG DAT_003ea8ec
#define SAVE DAT_003ea8e8
#define SAVE_CHANGED DAT_003ba329
#define LANGUAGE DAT_003eaae0
#define TEXT_DRAW DAT_003eaaac
#define TEXT_REQUEST DAT_002d2d44
#define TEXT_PUSH_REQUEST DAT_002d2d10
#define TEXT_UNKNOWN_REQUEST DAT_002d2ce0
#define TEXT_UNKNOWN_STATE DAT_00388928
#define TEXT_NO_REASON DAT_00388924
#define TEXT_NO_TITLE DAT_002d2d68

enum {
    STATE_IDLE, STATE_CHECK_SAVE, STATE_CHECK_LOAD, STATE_COMPARE, STATE_CHECK_SPACE, STATE_NO_CARD, STATE_REMOVED,
    STATE_FULL, STATE_NO_DATA, STATE_FAILED, STATE_BROKEN, STATE_ERROR, STATE_WAIT, STATE_SAVE, STATE_AUTO_SAVE,
    STATE_SAVED, STATE_AUTO_SAVED, STATE_ASK_LOAD, STATE_ASK_AUTO, STATE_NOTICE, STATE_CLOSE, STATE_ASK_NAME,
    STATE_NAME, STATE_NAME_AGAIN, STATE_NAME_BLANK, STATE_NAME_CHOSEN, STATE_ASK_RETRY, STATE_ASK_OVERWRITE,
    STATE_CHECK_START, STATE_CONVERT, STATE_ASK_CONTINUE
};

enum { TEXT_GROUP_SAVE = 12, TEXT_GROUP_NAME = 13, MESSAGE_SIZE = 192, NAME_LENGTH = 63, OLD_FILE_SIZE = 0x100000 };
enum { PACK_COPY, PACK_ALLOCATE, PACK_EMPTY };

struct Dialog;
struct TextDraw;

extern "C" {
static void DebugPrint(...) { }
void ChangeState(SaveTaskBody *, int state);
TextBank *GetTextBank(int bank);
const char *GetText(TextBank *, int group, int index);
int PackAdd(SavePack *, int kind, void *data, int size, int offset, const char *name, int number);
int PackStart(SavePack *, int mode, const PackConfig *);
void QueuePush(RequestQueue *, const int &);
void QueuePop(RequestQueue *);
void DialogHide(Dialog *, int hidden);
void DialogShow(Dialog *, int kind, const char *text, const char *buttons, int);
void DialogShowTimed(Dialog *, int kind, const char *text, const char *buttons, int);
int StringFormat(char *, const char *format, ...);
int StringLength(const char *);
char *StringCopy(char *, const char *);
char *StringAppend(char *, const char *);
StrPair StringFromWide(const unsigned short *);
const unsigned short *WideText(StrPair *);
void TimeStampUpdate(SaveFile *);
void FramesToTime(unsigned frames, unsigned *hours, unsigned *minutes, unsigned *seconds);
void KeyboardOpen(SaveKeyboard *);
void RecordConvert(int *record, const int *id, const FlagEntry *, int, const FlagPair *, int, const unsigned char *, int,
                   const unsigned char *, int, const unsigned char *, int);
const char *TextWrap(TextDraw *, const char *text, int size, char *buffer);
extern Dialog *DIALOG;
extern SaveFile *SAVE;
extern unsigned char SAVE_CHANGED;
extern int LANGUAGE;
extern TextDraw *TEXT_DRAW;
extern const char TEXT_REQUEST[], TEXT_PUSH_REQUEST[], TEXT_UNKNOWN_REQUEST[], TEXT_UNKNOWN_STATE[];
extern const char TEXT_NO_REASON[], TEXT_NO_TITLE[];
}

static inline const char *SaveText(int index) { return TextGet(GetTextBank(TEXT_BANK_MESSAGES), TEXT_GROUP_SAVE, index); }
static inline const char *NameText(int index) { return TextGet(GetTextBank(TEXT_BANK_MESSAGES), TEXT_GROUP_NAME, index); }
static inline const char *FindSaveText(int index)
{
    return GetText(GetTextBank(TEXT_BANK_MESSAGES), TEXT_GROUP_SAVE, index);
}

/* The answers below a message about a failed access. */
static inline const char *AnswerText(SaveTaskBody *self)
{
    const char *text = FindSaveText(0);
    switch (self->lastState) {
    case STATE_SAVE:
    case STATE_CHECK_LOAD:
        text = FindSaveText(1);
        break;
    case STATE_AUTO_SAVE:
        text = FindSaveText(3);
        break;
    default:
        text = FindSaveText(0);
        break;
    }
    return text;
}

/* What the access was for. */
static inline const char *TitleText(SaveTaskBody *self)
{
    switch (self->lastState) {
    case STATE_SAVE:
    case STATE_CHECK_LOAD:
        return SaveText(24);
    case STATE_AUTO_SAVE:
        return SaveText(25);
    default:
        return TEXT_NO_TITLE;
    }
}

static inline const char *RemovedText(SaveTaskBody *self)
{
    switch (self->lastState) {
    case STATE_SAVE:
    case STATE_CHECK_LOAD:
        return SaveText(4);
    case STATE_AUTO_SAVE:
        return SaveText(5);
    default:
        return TEXT_NO_REASON;
    }
}

/* Hands the save data to the save utility and starts it. */
static inline void StartUtility(SaveTaskBody *self, int kind, int mode)
{
    StringFormat(self->detail, FindSaveText(34), SAVE->userName);
    self->config.detail.text = self->detail;
    self->config.names.saveTitle = FindSaveText(39);
    PackAdd(self->pack, kind, SAVE, sizeof(SaveFile), (char *)&SAVE->stamp - (char *)SAVE, 0, -1);
    PackStart(self->pack, mode, &self->config);
}

/* The save data now belongs to the file on the memory stick. */
static inline void TakeStamp(SaveTaskBody *self)
{
    SAVE_CHANGED = 0;
    self->pack->stamp = SAVE->stamp;
}

static inline void StartRequest(SaveTaskBody *self, int request)
{
    DebugPrint(TEXT_REQUEST, request);
    if (self->state != STATE_IDLE) {
        QueuePush(&self->pending, request);
        DebugPrint(TEXT_PUSH_REQUEST, request);
    } else {
        self->request = request;
        switch (request) {
        case 0:
        case 1:
        case 2:
            ChangeState(self, STATE_CHECK_SAVE);
            break;
        case 3:
            ChangeState(self, STATE_CHECK_LOAD);
            break;
        case 4:
            TakeStamp(self);
            ChangeState(self, STATE_SAVE);
            break;
        case 5:
            ChangeState(self, STATE_AUTO_SAVE);
            break;
        case 6:
            ChangeState(self, STATE_ASK_LOAD);
            break;
        case 7:
            ChangeState(self, STATE_ASK_AUTO);
            break;
        case 8:
            ChangeState(self, STATE_NOTICE);
            break;
        case 9:
            ChangeState(self, STATE_CHECK_START);
            break;
        case 10:
            ChangeState(self, STATE_CONVERT);
            break;
        default:
            DebugPrint(TEXT_UNKNOWN_REQUEST, request);
            break;
        }
    }
}

extern "C" void FUN_0019959c(SaveTaskBody *self, int state)
{
    self->lastState = self->state;
    self->state = state;
    self->stateFrames = 0;
    switch (state) {
    case STATE_IDLE:
        DialogHide(DIALOG, 1);
        if (!self->pending.empty()) {
            StartRequest(self, self->pending.front());
            QueuePop(&self->pending);
        }
        break;
    case STATE_CHECK_SAVE:
        if (self->request == 1)
            StartUtility(self, PACK_ALLOCATE, 7);
        else
            StartUtility(self, PACK_ALLOCATE, 5);
        DialogShow(DIALOG, 0, SaveText(6), 0, 0);
        break;
    case STATE_CHECK_LOAD:
        StartUtility(self, PACK_COPY, 0);
        DialogShow(DIALOG, 0, SaveText(6), 0, 0);
        break;
    case STATE_COMPARE:
        StartUtility(self, PACK_ALLOCATE, 5);
        break;
    case STATE_CHECK_SPACE:
        StartUtility(self, PACK_COPY, 0);
        DialogHide(DIALOG, 1);
        break;
    case STATE_NO_CARD:
        DialogShow(DIALOG, 1, SaveText(4), AnswerText(self), 0);
        break;
    case STATE_REMOVED: {
        const char *reason = RemovedText(self);
        StringCopy(self->message, TitleText(self));
        StringAppend(self->message, reason);
        StringAppend(self->message, AnswerText(self));
        DialogShow(DIALOG, 1, self->message, 0, 0);
        break;
    }
    case STATE_FULL:
        StringCopy(self->message, TitleText(self));
        StringAppend(self->message, SaveText(7));
        StringAppend(self->message, AnswerText(self));
        DialogShow(DIALOG, 1, self->message, 0, 0);
        break;
    case STATE_NO_DATA:
        DialogShow(DIALOG, 1, SaveText(16), AnswerText(self), 0);
        break;
    case STATE_FAILED:
        switch (self->lastState) {
        case STATE_SAVE:
            DialogShow(DIALOG, 1, SaveText(11), AnswerText(self), 0);
            break;
        case STATE_AUTO_SAVE:
        default:
            DialogShow(DIALOG, 1, SaveText(12), AnswerText(self), 0);
            break;
        }
        break;
    case STATE_BROKEN:
        DialogShow(DIALOG, 1, SaveText(13), AnswerText(self), 0);
        break;
    case STATE_ERROR:
        switch (self->lastState) {
        case STATE_SAVE:
            DialogShow(DIALOG, 1, SaveText(14), AnswerText(self), 0);
            break;
        case STATE_AUTO_SAVE:
        default:
            DialogShow(DIALOG, 1, SaveText(15), AnswerText(self), 0);
            break;
        }
        break;
    case STATE_WAIT:
        DialogShow(DIALOG, 0, SaveText(8), 0, 0);
        break;
    case STATE_SAVE:
        if (self->lastState != STATE_COMPARE && self->lastState != STATE_ASK_OVERWRITE) {
            ChangeState(self, STATE_COMPARE);
            break;
        }
        TimeStampUpdate(SAVE);
        if (StringLength(SAVE->userName) == 0)
            StringCopy(SAVE->userName, NameText(0));
        StartUtility(self, PACK_COPY, 2);
        DialogShow(DIALOG, 0, SaveText(26), 0, 0);
        break;
    case STATE_AUTO_SAVE:
        StartUtility(self, PACK_ALLOCATE, 7);
        DialogShow(DIALOG, 0, SaveText(10), 0, 0);
        break;
    case STATE_SAVED:
        DialogShow(DIALOG, 2, SaveText(19), 0, 0);
        break;
    case STATE_AUTO_SAVED: {
        unsigned hours, minutes, seconds;
        TakeStamp(self);
        int month = SAVE->month;
        int day = SAVE->day;
        const char *name = SAVE->userName;
        FramesToTime(SAVE->playFrames, &hours, &minutes, &seconds);
        switch (LANGUAGE) {
        case 0:
        case 9:
        case 10:
            StringFormat(self->message, SaveText(17), month, day, name, hours, minutes, seconds);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            StringFormat(self->message, SaveText(17), day, month, name, hours, minutes, seconds);
            break;
        }
        DialogShowTimed(DIALOG, 0, self->message, 0, 0);
        break;
    }
    case STATE_ASK_LOAD:
        DialogShow(DIALOG, 1, SaveText(20), 0, 0);
        break;
    case STATE_ASK_AUTO:
        DialogShow(DIALOG, 1, SaveText(21), 0, 0);
        break;
    case STATE_NOTICE:
        DialogShow(DIALOG, 2, SaveText(22), 0, 0);
        break;
    case STATE_CLOSE:
        StartUtility(self, PACK_EMPTY, 13);
        DialogHide(DIALOG, 1);
        break;
    case STATE_ASK_NAME:
        DialogShow(DIALOG, 1, SaveText(27), 0, 0);
        break;
    case STATE_NAME:
    case STATE_NAME_AGAIN:
        DialogHide(DIALOG, 1);
        self->userName = StrPair(SAVE->userName);
        self->keyboard->param->initial = WideText(&self->userName);
        self->keyboard->param->title = WideText(&self->keyboardTitle);
        self->keyboard->param->length = NAME_LENGTH;
        self->keyboard->param->out = self->typed;
        self->keyboard->param->limit = 8;
        KeyboardOpen(self->keyboard);
        break;
    case STATE_NAME_BLANK: {
        char text[MESSAGE_SIZE];
        self->userName = StrPair(NameText(0));
        StringCopy(self->message, self->userName.s.c_str());
        const char *name = self->userName.s.c_str();
        StringFormat(text, NameText(1), name);
        self->userName = StrPair(text);
        DialogShow(DIALOG, 1, self->userName.s.c_str(), 0, 0);
        break;
    }
    case STATE_NAME_CHOSEN: {
        char text[MESSAGE_SIZE];
        self->userName = StringFromWide(self->typed);
        StringCopy(self->message, self->userName.s.c_str());
        const char *name = self->userName.s.c_str();
        StringFormat(text, NameText(1), name);
        self->userName = StrPair(text);
        DialogShow(DIALOG, 1, self->userName.s.c_str(), 0, 0);
        break;
    }
    case STATE_ASK_RETRY:
        if (self->lastState == STATE_SAVE)
            DialogShow(DIALOG, 1, SaveText(28), 0, 0);
        else
            DialogShow(DIALOG, 1, SaveText(29), 0, 0);
        break;
    case STATE_ASK_OVERWRITE:
        DialogShow(DIALOG, 1, SaveText(30), 0, 0);
        break;
    case STATE_CHECK_START:
        if (self->loaded != 0) {
            delete[] (char *)self->loaded;
            self->loaded = 0;
        }
        self->loaded = (LoadedFile *)new char[OLD_FILE_SIZE];
        PackAdd(self->pack, PACK_ALLOCATE, self->loaded, OLD_FILE_SIZE, 0, 0, -1);
        PackStart(self->pack, 7, &self->oldConfig);
        DialogShow(DIALOG, 0, SaveText(6), 0, 0);
        break;
    case STATE_CONVERT: {
        LoadedFile *file = self->loaded;
        StringCopy(SAVE->userName, file->userName);
        RecordConvert(SAVE->record, file->Id(), file->Entries(), 15, file->Pairs(), 640, file->First(), 640,
                      file->Second(), 640, file->Third(), 640);
        if (self->loaded != 0) {
            delete[] (char *)self->loaded;
            self->loaded = 0;
        }
        TakeStamp(self);
        ChangeState(self, STATE_SAVE);
        break;
    }
    case STATE_ASK_CONTINUE: {
        const char *text = SaveText(36);
        const char *buttons = SaveText(3);
        DialogShow(DIALOG, 1, TextWrap(TEXT_DRAW, text, MESSAGE_SIZE, self->wrapped), buttons, 0);
        break;
    }
    default:
        DebugPrint(TEXT_UNKNOWN_STATE, self->state);
        break;
    }
}

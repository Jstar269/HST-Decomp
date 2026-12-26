/* HSTMATCH module=hstp_trans_main.prx start=0x0019ba18 end=0x0019c784 symbol=FUN_0019ba18 lang=c++ rodata=0x002d2b28 helpers=FUN_00199570@0x00199570-0x0019959c */
/* Reconstruction by an AI agent: port of save_task_action_0018f238.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* SaveTaskBody::Action (named by its messages): per-frame step of the save task. Every state waits for the save utility
   or for the message window and then chooses the next state from the result and from the running request. */
#define TaskSetState FUN_0019959c
#define SaveResult FUN_00199318
#define SaveFinish FUN_00199028
#define DebugPrint FUN_00199570
#define WindowBusy FUN_00120618
#define WindowActive FUN_00120668
#define WindowNext FUN_001205c8
#define WindowDone FUN_001204dc
#define WindowAnswer FUN_001205f0
#define IsBlankText FUN_002bd54c
#define StringCopy FUN_000149a8
#define WINDOW DAT_003ea8ec
#define PROFILE DAT_003ea8e8
#define SAVE_CODE DAT_003e1e10
#define KEYBOARD_OPEN DAT_003eaab1
#define SAVE_CHANGED DAT_003ba329
#define ASSERT_FORMAT DAT_002d0090
#define ASSERT_TEXT DAT_002d005c
#define ASSERT_FILE DAT_002d0050
#define TEXT_INTERNAL_ERROR DAT_00388960
#define TEXT_STAMPS DAT_00388998
#define TEXT_CLUSTER_SIZE DAT_003889b4
#define TEXT_FREE_CLUSTER DAT_003889d4
#define TEXT_USE_CLUSTER DAT_003889f4
#define TEXT_UNKNOWN_STATE DAT_00388a14

/* Results of the save utility. */
enum {
    RESULT_OK, RESULT_NO_CARD, RESULT_CARD_LOCKED, RESULT_FULL, RESULT_BROKEN, RESULT_REMOVED, RESULT_FAILED,
    RESULT_NO_DATA, RESULT_ERROR_8, RESULT_ERROR_9, RESULT_PARAMETER
};

enum {
    STATE_IDLE, STATE_CHECK_SAVE, STATE_CHECK_LOAD, STATE_COMPARE, STATE_CHECK_SPACE, STATE_NO_CARD, STATE_REMOVED,
    STATE_FULL, STATE_NO_DATA, STATE_FAILED, STATE_BROKEN, STATE_ERROR, STATE_WAIT, STATE_SAVE, STATE_AUTO_SAVE,
    STATE_SAVED, STATE_AUTO_SAVED, STATE_ASK_LOAD, STATE_ASK_AUTO, STATE_NOTICE, STATE_CLOSE, STATE_ASK_NAME,
    STATE_NAME, STATE_NAME_AGAIN, STATE_NAME_BLANK, STATE_NAME_CHOSEN, STATE_ASK_RETRY, STATE_ASK_OVERWRITE,
    STATE_CHECK_START, STATE_29, STATE_ASK_CONTINUE
};

enum { REQUEST_0, REQUEST_1, REQUEST_2, REQUEST_9 = 9 };
enum { UTILITY_IDLE = 9, WAIT_FRAMES = 15, MESSAGE_FRAMES = 150, KEYBOARD_ACCEPTED = 2, ICON_SIZE = 4912 };

struct Storage {
    int clusterSize;
    int freeClusters;
};

struct Save {
    char pad000[0x40];
    int status;             /* 0x040 */
    char pad044[0x664 - 0x44];
    Storage *storage;       /* 0x664 */
    char pad668[0x788 - 0x668];
    unsigned long long stamp; /* 0x788 */
};

struct KeyboardResult {
    char pad00[0x2c];
    int result;             /* 0x2c */
};

struct Keyboard {
    char pad00[0x70];
    KeyboardResult *result; /* 0x70 */
};

struct Task {
    int frames;             /* 0x000 */
    int stateFrames;        /* 0x004 */
    int state;              /* 0x008 */
    int lastState;          /* 0x00c */
    Save *save;             /* 0x010 */
    char pad014[0x24 - 0x14];
    int sizes[4];      /* 0x024 */
    char pad034[0xac - 0x34];
    bool succeeded;         /* 0x0ac */
    bool saved;             /* 0x0ad */
    bool checked;           /* 0x0ae */
    int request;            /* 0x0b0 */
    char pad0b4[0xcc - 0xb4];
    char name[0x280 - 0xcc]; /* 0x0cc */
    Keyboard *keyboard;     /* 0x280 */
    unsigned short text[1]; /* 0x284 */
};

struct Profile {
    char pad00[0x18];
    unsigned long long stamp; /* 0x18 */
    char name[1];           /* 0x20 */
};

struct Sprite {
    char pad00[0xe];
    unsigned short flags;   /* 0x0e */
};

struct SpriteList {
    char pad00[0x10];
    Sprite **sprites;       /* 0x10 */
    int count;              /* 0x14 */

    inline Sprite *GetSprite(int i) const;
};

struct Window {
    char pad00[0x54];
    SpriteList *sprites;    /* 0x54 */
};

extern "C" {
static void DebugPrint(...) { }
void TaskSetState(Task *, int state);
int SaveResult(int code);
void SaveFinish();
int WindowBusy(Window *);
int WindowActive(Window *);
void WindowNext(Window *);
int WindowDone(Window *);
int WindowAnswer(Window *);
int IsBlankText(const unsigned short *);
char *StringCopy(char *, const char *);
extern const char ASSERT_FORMAT[], ASSERT_TEXT[], ASSERT_FILE[];
extern Window *WINDOW;
extern Profile *PROFILE;
extern int SAVE_CODE;
extern unsigned char KEYBOARD_OPEN;
extern unsigned char SAVE_CHANGED;
extern const char TEXT_INTERNAL_ERROR[], TEXT_STAMPS[], TEXT_CLUSTER_SIZE[], TEXT_FREE_CLUSTER[];
extern const char TEXT_USE_CLUSTER[], TEXT_UNKNOWN_STATE[];
}

inline Sprite *SpriteList::GetSprite(int i) const
{
    if (!(i < count)) {
        DebugPrint(ASSERT_FORMAT, ASSERT_TEXT, ASSERT_FILE, 1019);
        for (;;) {
        }
    }
    return sprites[i];
}

/* The saved data. */
struct SaveData {
    char data[0x979c0];
};

#define CLUSTERS(size, cluster) (((size) + (cluster) - 1) / (cluster))

extern "C" void FUN_0019ba18(Task *self)
{
    if (self->state != STATE_IDLE && !(WINDOW->sprites->GetSprite(0)->flags & 3) && !WindowBusy(WINDOW)
        && !WindowActive(WINDOW))
        WindowNext(WINDOW);
    switch (self->state) {
    case STATE_IDLE:
        break;
    case STATE_CHECK_SAVE:
    case STATE_CHECK_START: {
        if (self->save->status != UTILITY_IDLE)
            break;
        if (self->stateFrames < WAIT_FRAMES)
            break;
        int result = SaveResult(SAVE_CODE);
        if (self->request == REQUEST_0 || self->request == REQUEST_1) {
            switch (result) {
            case RESULT_OK:
                self->succeeded = true;
                if (self->request == REQUEST_9) {
                    self->saved = false;
                    self->checked = true;
                } else {
                    self->saved = true;
                    self->checked = false;
                }
                if (self->request == REQUEST_1)
                    TaskSetState(self, STATE_WAIT);
                else
                    TaskSetState(self, STATE_IDLE);
                break;
            default:
                self->succeeded = false;
                self->saved = false;
                self->checked = false;
                TaskSetState(self, STATE_CHECK_SPACE);
                break;
            }
        } else if (self->request == REQUEST_2 || self->request == REQUEST_9) {
            switch (result) {
            case RESULT_OK:
                self->succeeded = true;
                if (self->request == REQUEST_9) {
                    self->saved = false;
                    self->checked = true;
                } else {
                    self->saved = true;
                    self->checked = false;
                }
                TaskSetState(self, STATE_IDLE);
                break;
            default:
                switch (SAVE_CODE) {
                case 1:
                case 2:
                    if (self->request == REQUEST_9)
                        TaskSetState(self, STATE_CHECK_START);
                    else
                        TaskSetState(self, STATE_CHECK_SAVE);
                    break;
                default:
                    self->succeeded = false;
                    self->saved = false;
                    self->checked = false;
                    if (self->request == REQUEST_9) {
                        switch (result) {
                        case RESULT_FAILED:
                        case RESULT_ERROR_8:
                        case RESULT_ERROR_9:
                        case RESULT_PARAMETER:
                            TaskSetState(self, STATE_ASK_CONTINUE);
                            break;
                        default:
                            TaskSetState(self, STATE_IDLE);
                            break;
                        }
                    } else {
                        TaskSetState(self, STATE_IDLE);
                    }
                    break;
                }
                break;
            }
        } else {
            switch (result) {
            case RESULT_OK:
            case RESULT_NO_DATA:
                TaskSetState(self, STATE_CHECK_SPACE);
                break;
            case RESULT_FAILED:
            case RESULT_PARAMETER:
                TaskSetState(self, STATE_FAILED);
                break;
            case RESULT_NO_CARD:
            case RESULT_CARD_LOCKED:
            case RESULT_REMOVED:
                TaskSetState(self, STATE_NO_CARD);
                break;
            case RESULT_BROKEN:
                TaskSetState(self, STATE_BROKEN);
                break;
            case RESULT_FULL:
                TaskSetState(self, STATE_FULL);
                break;
            case RESULT_ERROR_8:
            case RESULT_ERROR_9:
                DebugPrint(TEXT_INTERNAL_ERROR, self->state, result);
                TaskSetState(self, STATE_ERROR);
                break;
            }
        }
        break;
    }
    case STATE_CHECK_LOAD: {
        if (self->save->status != UTILITY_IDLE)
            break;
        if (self->stateFrames < WAIT_FRAMES)
            break;
        int result = SaveResult(SAVE_CODE);
        switch (result) {
        case RESULT_OK:
        case RESULT_FULL:
            TaskSetState(self, STATE_SAVE);
            break;
        case RESULT_NO_CARD:
            switch (SAVE_CODE) {
            case 1:
            case 2:
                TaskSetState(self, STATE_CHECK_LOAD);
                break;
            default:
                TaskSetState(self, STATE_REMOVED);
                break;
            }
            break;
        case RESULT_CARD_LOCKED:
        case RESULT_REMOVED:
            TaskSetState(self, STATE_REMOVED);
            break;
        case RESULT_BROKEN:
            TaskSetState(self, STATE_BROKEN);
            break;
        case RESULT_FAILED:
        case RESULT_NO_DATA:
        case RESULT_PARAMETER:
            TaskSetState(self, STATE_ASK_NAME);
            break;
        case RESULT_ERROR_8:
        case RESULT_ERROR_9:
            DebugPrint(TEXT_INTERNAL_ERROR, self->state, result);
            TaskSetState(self, STATE_ERROR);
            break;
        }
        break;
    }
    case STATE_COMPARE:
        if (self->save->status != UTILITY_IDLE)
            break;
        switch (SaveResult(SAVE_CODE)) {
        case RESULT_OK:
            DebugPrint(TEXT_STAMPS, PROFILE->stamp, self->save->stamp);
            if (PROFILE->stamp != self->save->stamp)
                TaskSetState(self, STATE_ASK_OVERWRITE);
            else
                TaskSetState(self, STATE_SAVE);
            break;
        default:
            TaskSetState(self, STATE_SAVE);
            break;
        }
        break;
    case STATE_CHECK_SPACE: {
        if (self->save->status != UTILITY_IDLE)
            break;
        int result = SaveResult(SAVE_CODE);
        switch (result) {
        case RESULT_OK:
        case RESULT_NO_DATA: {
            Storage *storage = self->save->storage;
            int cluster = storage->clusterSize;
            int freeClusters = storage->freeClusters;
            int used = CLUSTERS(sizeof(SaveData), cluster);
            for (int i = 0; i < 4; i++)
                used += CLUSTERS(self->sizes[i], cluster);
            used += CLUSTERS(ICON_SIZE, cluster);
            DebugPrint(TEXT_CLUSTER_SIZE, cluster);
            DebugPrint(TEXT_FREE_CLUSTER, freeClusters);
            DebugPrint(TEXT_USE_CLUSTER, used + 1);
            if (freeClusters < used + 1)
                TaskSetState(self, STATE_FULL);
            else if (self->request == REQUEST_1)
                TaskSetState(self, STATE_WAIT);
            else
                TaskSetState(self, STATE_IDLE);
            break;
        }
        case RESULT_NO_CARD:
        case RESULT_CARD_LOCKED:
        case RESULT_REMOVED:
            switch (SAVE_CODE) {
            case 1:
            case 2:
                TaskSetState(self, STATE_CHECK_SPACE);
                break;
            default:
                TaskSetState(self, STATE_NO_CARD);
                break;
            }
            break;
        case RESULT_FULL:
            TaskSetState(self, STATE_FULL);
            break;
        case RESULT_FAILED:
        case RESULT_PARAMETER:
            TaskSetState(self, STATE_FAILED);
            break;
        case RESULT_BROKEN:
            TaskSetState(self, STATE_BROKEN);
            break;
        case RESULT_ERROR_8:
        case RESULT_ERROR_9:
            DebugPrint(TEXT_INTERNAL_ERROR, self->state, result);
            TaskSetState(self, STATE_ERROR);
            break;
        }
        break;
    }
    case STATE_NO_CARD:
    case STATE_REMOVED:
    case STATE_FULL:
    case STATE_NO_DATA:
    case STATE_FAILED:
    case STATE_BROKEN:
    case STATE_ERROR:
        if (!WindowDone(WINDOW))
            break;
        if (WindowAnswer(WINDOW) == 0) {
            switch (self->lastState) {
            case STATE_SAVE:
                TaskSetState(self, STATE_SAVE);
                break;
            case STATE_CHECK_LOAD:
                TaskSetState(self, STATE_CHECK_LOAD);
                break;
            case STATE_AUTO_SAVE:
                TaskSetState(self, STATE_AUTO_SAVE);
                break;
            default:
                TaskSetState(self, STATE_WAIT);
                break;
            }
        } else {
            switch (self->lastState) {
            case STATE_SAVE:
            case STATE_CHECK_LOAD:
            case STATE_AUTO_SAVE:
                self->succeeded = false;
                TaskSetState(self, STATE_IDLE);
                break;
            default:
                TaskSetState(self, STATE_CHECK_SAVE);
                break;
            }
        }
        break;
    case STATE_WAIT:
        if (self->stateFrames < MESSAGE_FRAMES)
            break;
        self->succeeded = true;
        TaskSetState(self, STATE_IDLE);
        break;
    case STATE_SAVE:
    case STATE_AUTO_SAVE: {
        if (self->save->status != UTILITY_IDLE)
            break;
        if (self->stateFrames <= WAIT_FRAMES)
            break;
        SaveFinish();
        self->succeeded = false;
        int result = SaveResult(SAVE_CODE);
        switch (result) {
        case RESULT_OK:
            self->succeeded = true;
            if (self->state == STATE_SAVE)
                TaskSetState(self, STATE_SAVED);
            else
                TaskSetState(self, STATE_AUTO_SAVED);
            break;
        case RESULT_NO_CARD:
        case RESULT_CARD_LOCKED:
        case RESULT_REMOVED:
            switch (SAVE_CODE) {
            case 1:
            case 2:
                TaskSetState(self, STATE_ASK_RETRY);
                break;
            default:
                TaskSetState(self, STATE_REMOVED);
                break;
            }
            break;
        case RESULT_FULL:
            TaskSetState(self, STATE_FULL);
            break;
        case RESULT_BROKEN:
            TaskSetState(self, STATE_BROKEN);
            break;
        case RESULT_FAILED:
        case RESULT_PARAMETER:
            TaskSetState(self, STATE_FAILED);
            break;
        case RESULT_NO_DATA:
            TaskSetState(self, STATE_NO_DATA);
            break;
        case RESULT_ERROR_8:
        case RESULT_ERROR_9:
            DebugPrint(TEXT_INTERNAL_ERROR, self->state, result);
            TaskSetState(self, STATE_ERROR);
            break;
        }
        break;
    }
    case STATE_SAVED:
    case STATE_AUTO_SAVED:
        if (!WindowDone(WINDOW))
            break;
        TaskSetState(self, STATE_IDLE);
        break;
    case STATE_ASK_LOAD:
        if (!WindowDone(WINDOW))
            break;
        if (WindowAnswer(WINDOW) == 0)
            TaskSetState(self, STATE_CHECK_LOAD);
        else
            TaskSetState(self, STATE_IDLE);
        break;
    case STATE_ASK_AUTO:
        if (!WindowDone(WINDOW))
            break;
        if (WindowAnswer(WINDOW) == 0)
            TaskSetState(self, STATE_AUTO_SAVE);
        else
            TaskSetState(self, STATE_IDLE);
        break;
    case STATE_NOTICE:
        if (!WindowDone(WINDOW))
            break;
        TaskSetState(self, STATE_CLOSE);
        break;
    case STATE_CLOSE:
        if (self->save->status != UTILITY_IDLE)
            break;
        TaskSetState(self, STATE_IDLE);
        break;
    case STATE_ASK_NAME:
        if (!WindowDone(WINDOW))
            break;
        if (WindowAnswer(WINDOW) == 0)
            TaskSetState(self, STATE_NAME);
        else
            TaskSetState(self, STATE_SAVE);
        break;
    case STATE_NAME:
    case STATE_NAME_AGAIN:
        if (KEYBOARD_OPEN)
            break;
        if (self->keyboard->result->result != KEYBOARD_ACCEPTED) {
            if (self->state == STATE_NAME_AGAIN)
                TaskSetState(self, STATE_IDLE);
            else
                TaskSetState(self, STATE_ASK_NAME);
        } else {
            if (self->text[0] == 0 || IsBlankText(self->text))
                TaskSetState(self, STATE_NAME_BLANK);
            else
                TaskSetState(self, STATE_NAME_CHOSEN);
        }
        break;
    case STATE_NAME_BLANK:
    case STATE_NAME_CHOSEN:
        if (!WindowDone(WINDOW))
            break;
        if (WindowAnswer(WINDOW) == 0) {
            StringCopy(PROFILE->name, self->name);
            TaskSetState(self, STATE_SAVE);
        } else {
            TaskSetState(self, STATE_NAME);
        }
        break;
    case STATE_ASK_RETRY:
        if (!WindowDone(WINDOW))
            break;
        if (WindowAnswer(WINDOW) == 0) {
            if (self->lastState == STATE_SAVE)
                TaskSetState(self, STATE_SAVE);
            else
                TaskSetState(self, STATE_AUTO_SAVE);
        } else {
            self->succeeded = false;
            TaskSetState(self, STATE_IDLE);
        }
        break;
    case STATE_ASK_OVERWRITE:
        if (!WindowDone(WINDOW))
            break;
        if (WindowAnswer(WINDOW) == 0) {
            SAVE_CHANGED = 0;
            self->save->stamp = PROFILE->stamp;
            TaskSetState(self, STATE_SAVE);
        } else {
            TaskSetState(self, STATE_IDLE);
        }
        break;
    case STATE_ASK_CONTINUE:
        if (!WindowDone(WINDOW))
            break;
        if (WindowAnswer(WINDOW) == 0)
            TaskSetState(self, STATE_CHECK_START);
        else
            TaskSetState(self, STATE_CHECK_SPACE);
        break;
    default:
        DebugPrint(TEXT_UNKNOWN_STATE, self->state);
        break;
    }
    self->frames++;
    self->stateFrames++;
}

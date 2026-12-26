/* What the two pages of the shop share: the racket page (0x002708ac, twin 0x002819a8) and the one of the heads, the
   bodies and the accessories (0x00273284, twin 0x00284380). C++ only. */
#ifndef HST_SHOP_PAGE_H
#define HST_SHOP_PAGE_H

#include "hst/pad_state.h"
#include "hst/shop_room.h"

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the same names have other addresses there. */
#ifdef HST_SHARING_MAIN
#define PAD DAT_003751d4
#define SOUNDS DAT_003eaad8
#define SCENE DAT_003e1a08
#define DIALOG DAT_003ea8ec
#define SAVE DAT_003eb004
#define NOTICE_WAITS DAT_003f48d0
#define UNIT_MATRIX DAT_002cc260
#define LTOP DAT_003a6ef0
#define SHADOWBOXBG DAT_003a6ef8
#define KEYASSIGN DAT_003a6f24
#define ASSIGN_BUY DAT_003a6f70
#define ASSIGN_BUY_OFF DAT_003a6f7c
#define NO_NAME DAT_003a6fb4
#define sprintf FUN_000143b0
#define HideSprite FUN_00105470
#define RankSprite FUN_00105570
#define ColorSprite FUN_001055a4
#define FindSprite FUN_00108124
#define FindPane FUN_00109304
#define UpdateMatrix FUN_00108558
#define UpdateText FUN_00113a50
#define SetCursorCount FUN_001118ac
#define SetCursorPos FUN_00111aa4
#define ShowHelpText FUN_0011988c
#define OpenDialog FUN_0011e940
#define PlaySound FUN_001bfc3c
#define GetText FUN_0020d1e0
#define ShowDigits FUN_0022d6c0
#define AllBought FUN_00280524
#define ChangeState FUN_0027e63c
#define LoadModelTask FUN_00281804
#define ShowGauges FUN_00287d7c
#define ShowPanes FUN_00288828
#define ResetLeftPane FUN_002889e4
#define ShowPrice FUN_0028a0a4
#define GetCursor FUN_0028a41c
#define MoveCursor FUN_0028a4f0
#define PlaceHand FUN_0028a580
#define GetOldCursor FUN_0028a58c
#define SetOldCursor FUN_0028a5f8
#define IsOnTabs FUN_0028a664
#define StepCursor FUN_0028a694
#define GetScroll FUN_0028a8c0
#define SetScroll FUN_0028a92c
#define AddScroll FUN_0028a998
#define GetOldScroll FUN_0028aa60
#define SetOldScroll FUN_0028aacc
#define LeavePage FUN_0028ab38
#define ClearPad FUN_0028ab40
#define HideMarks FUN_0028abcc
#define SelectMark FUN_0028ac8c
#define ShowKeys FUN_0028ad10
#define StartWait FUN_0028ae18
#define CartGrow FUN_0028b880
#define HelpLine FUN_0008f170
#define Lady FUN_0008f108
#define TaskDone FUN_00048e38
#define TaskStart FUN_00048d44
#define ModelBounds FUN_0005625c
#define ModelSetPlace FUN_00055b64
#define ModelSetPosition FUN_00055be8
#define FindNode FUN_0002fea8
#define RigSetNode FUN_00054fb0
#define RotateX FUN_0004d5f0
#define RotateY FUN_0004d644
#define MatrixMultiply FUN_00022598
#else
#define PAD DAT_002cfc8c
#define SOUNDS DAT_0034179c
#define SCENE DAT_003386c8
#define DIALOG DAT_003415ac
#define SAVE DAT_00341ccc
#define NOTICE_WAITS DAT_0034b590
#define UNIT_MATRIX DAT_002bc410
#define LTOP DAT_002fe20c
#define SHADOWBOXBG DAT_002fe214
#define KEYASSIGN DAT_002fe240
#define ASSIGN_BUY DAT_002fe28c
#define ASSIGN_BUY_OFF DAT_002fe298
#define NO_NAME DAT_002fe2d0
#define sprintf FUN_000143b0
#define HideSprite FUN_000ffb3c
#define RankSprite FUN_000ffc3c
#define ColorSprite FUN_000ffc70
#define FindSprite FUN_001026b8
#define FindPane FUN_001039d8
#define UpdateMatrix FUN_00102c54
#define UpdateText FUN_0010d4a8
#define SetCursorCount FUN_0010b6d4
#define SetCursorPos FUN_0010b8cc
#define ShowHelpText FUN_00110a78
#define OpenDialog FUN_00114168
#define PlaySound FUN_001b1c44
#define GetText FUN_001fea10
#define ShowDigits FUN_0021e14c
#define AllBought FUN_0026f4e4
#define ChangeState FUN_0026d5fc
#define LoadModelTask FUN_00270738
#define ShowGauges FUN_00276bcc
#define ShowPanes FUN_00277678
#define ResetLeftPane FUN_00277834
#define ShowPrice FUN_00278dc0
#define GetCursor FUN_00279138
#define MoveCursor FUN_0027920c
#define PlaceHand FUN_0027929c
#define GetOldCursor FUN_002792a8
#define SetOldCursor FUN_00279314
#define IsOnTabs FUN_00279380
#define StepCursor FUN_002793b0
#define GetScroll FUN_002795dc
#define SetScroll FUN_00279648
#define AddScroll FUN_002796b4
#define GetOldScroll FUN_0027977c
#define SetOldScroll FUN_002797e8
#define LeavePage FUN_00279854
#define ClearPad FUN_0027985c
#define HideMarks FUN_002798e8
#define SelectMark FUN_002799a8
#define ShowKeys FUN_00279a2c
#define StartWait FUN_00279b34
#define CartGrow FUN_0027a59c
#define HelpLine FUN_0008d994
#define Lady FUN_0008d970
#define TaskDone FUN_00049094
#define TaskStart FUN_00048fc8
#define ModelBounds FUN_000556b0
#define ModelSetPlace FUN_00055044
#define ModelSetPosition FUN_000550c8
#define FindNode FUN_0002fe80
#define RigSetNode FUN_00054464
#define RotateX FUN_0004d278
#define RotateY FUN_0004d2cc
#define MatrixMultiply FUN_00022570
#endif

enum { ROW_ITEMS = 4, SHOWN_ROWS = 3, SHOWN_ITEMS = ROW_ITEMS * SHOWN_ROWS, ROW_HEIGHT = 53, FIRST_ITEM = 4 };
enum { SOUND_MOVE = 1, SOUND_DECIDE = 3, SOUND_BACK = 4, SOUND_REFUSE = 5, SOUND_PAGE = 6 };
enum { TEXT_RACKETS = 13, TEXT_SHOP = 17, TEXT_HELP = 18 };
enum { HELP_RACKETS = 28, HELP_TOO_DEAR = 29, HELP_SOLD = 30, HELP_ALL_BOUGHT = 7, HELP_NO_GOODS = 2 };
enum { TEXT_BUY = 2 };
#define COLOR_NORMAL 0x80786f40u
#define COLOR_BOX 0x80767468u
#define COLOR_GREY 0x40808080u
#define COLOR_BLACK 0x80000000u
#define DEGREE 0.017453292f

/* Ball around a model. */
struct Bounds {
    Row4 center;
    Row4 extent;            /* w: the square of the radius */
};

struct Skeleton;
struct Rig {
    char pad00[8];
    Skeleton *skeleton;     /* 0x08 */
};
struct ShopModel {
    char pad00[0x8c];
    Rig *rig;               /* 0x8c */
};

struct PaneList {
    ShopPane **data;
};
struct Dialog {
    int unk00;
    PaneList panes;         /* 0x04 */
    char pad08[0x58 - 8];
    PaneList cursors;       /* 0x58 */
    char pad5c[0x74 - 0x5c];
    float width;            /* 0x74 */
    float height;           /* 0x78 */
};

extern "C" {
#ifdef HST_SHARING_MAIN
extern const char DAT_002d1384[];       /* "assertion \"%s\" failed: file \"%s\", line %d" */
extern const char DAT_002d1350[];       /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d1344[];       /* "sprite.h" */
void FUN_00280834(const char *, ...);
#endif
extern PadState *PAD;
extern char SOUNDS[];
extern void *SCENE;
extern Dialog *DIALOG;
extern SaveData *SAVE;
extern int NOTICE_WAITS;
extern const Matrix44 UNIT_MATRIX;
extern const char LTOP[], SHADOWBOXBG[], KEYASSIGN[];
extern const char ASSIGN_BUY[];         /* "assign010_0" */
extern const char ASSIGN_BUY_OFF[];     /* "assign010_1" */
extern const char NO_NAME[];

int sprintf(char *, const char *, ...);
void HideSprite(Sprite *, int);
void RankSprite(Sprite *, int);
void ColorSprite(Sprite *, unsigned);
Sprite *FindSprite(ShopPane *, const char *);
ShopPane *FindPane(ShopStage *, const char *, int);
void UpdateMatrix(ShopPane *);
void UpdateText(ShopPane *);
void SetCursorCount(ShopPane *, int, int);
void SetCursorPos(ShopPane *, int, int);
void ShowHelpText(ShopStage *, const char *, int);
void OpenDialog(Dialog *, int, const char *, int, int);
void PlaySound(char *, int);
const char *GetText(int group, int page, int number);
void ShowDigits(DigitPanel *, int);
int AllBought(SaveData *);
void ChangeState(ShopRoom *, int);
void LoadModelTask(ShopRoom *);
void ShowGauges(ShopRoom *, const ShopEntry *);
void ShowPanes(ShopRoom *);
void ResetLeftPane(ShopRoom *);
void ShowPrice(ShopRoom *, int, unsigned char show);
int GetCursor(ShopRoom *);
void MoveCursor(ShopRoom *, int);
void PlaceHand(ShopRoom *, int);
int GetOldCursor(ShopRoom *);
void SetOldCursor(ShopRoom *, int);
unsigned char IsOnTabs(ShopRoom *);
void StepCursor(ShopRoom *, int);
int GetScroll(ShopRoom *);
void SetScroll(ShopRoom *, int);
void AddScroll(ShopRoom *, int);
int GetOldScroll(ShopRoom *);
void SetOldScroll(ShopRoom *, int);
void LeavePage(ShopRoom *);
void ClearPad(ShopRoom *);
void HideMarks(ShopRoom *);
void SelectMark(ShopRoom *, int);
void ShowKeys(ShopRoom *);
void StartWait(ShopRoom *);
void CartGrow(ShopCart *, ShopEntry *const *, Tag);
ShopStage *HelpLine(void *);
ShopModel *Lady(void *, int);
int TaskDone(int);
void TaskStart(void (*)(ShopRoom *), ShopRoom *);
void ModelBounds(ShopModel *, Bounds *);
void ModelSetPlace(ShopModel *, const Matrix44 *);
void ModelSetPosition(ShopModel *, const Row4 *);
int FindNode(Skeleton *, const char *);
void RigSetNode(Rig *, int, int, int, void *);
void RotateX(Matrix44 *, const Matrix44 *, float);
void RotateY(Matrix44 *, const Matrix44 *, float);
void MatrixMultiply(Matrix44 *, const Matrix44 *, const Matrix44 *);
}

static inline Sprite *GetSprite(ShopRoom *self, const char *group, const char *name)
{
    return FindSprite(FindPane(&self->pane, group, 0), name);
}

/* Sprite of a pane by number; the other module checks the number. */
static inline Sprite *SpriteAt(ShopPane *pane, int sprite_index)
{
#ifdef HST_SHARING_MAIN
    if (!(sprite_index >= 0 && sprite_index < pane->spriteCount)) {
        FUN_00280834(DAT_002d1384, DAT_002d1350, DAT_002d1344, 1014);
        for (;;) {
        }
    }
#endif
    return pane->sprites[sprite_index];
}

static inline void SetFrame(Sprite *sprite, int frame) { sprite->frame = sprite->firstFrame + frame; }

static inline void Help(ShopStage *help, int page, int number)
{
    ShowHelpText(help, GetText(TEXT_HELP, page, number), 0);
}

static inline void SetText(ShopPane *pane, const char *text, int centered)
{
    pane->text = text;
    pane->centered = centered;
    UpdateText(pane);
}

/* Shows whether the button for buying does something. */
static inline void ShowBuyKey(ShopRoom *self, int on)
{
    if (on) {
        HideSprite(GetSprite(self, KEYASSIGN, ASSIGN_BUY), 0);
        HideSprite(GetSprite(self, KEYASSIGN, ASSIGN_BUY_OFF), 1);
    } else {
        HideSprite(GetSprite(self, KEYASSIGN, ASSIGN_BUY), 1);
        HideSprite(GetSprite(self, KEYASSIGN, ASSIGN_BUY_OFF), 0);
    }
}

static inline void SetRows(ShopPane *pane, int all, int shown)
{
    pane->cursor = all;
    pane->pos = shown;
}

static inline void StartScroll(ShopRoom *self, int direction, int button)
{
    if (self->scrolling != direction) {
        self->scrolling = direction;
        self->scrollFrame = 0;
    }
    if (self->repeat[button] > self->fastAfter)
        self->scrollFrames = self->fastScroll;
    else
        self->scrollFrames = self->slowScroll;
    PlaySound(SOUNDS, SOUND_MOVE);
}

static inline void PushBack(ShopCart &cart, ShopEntry *const &entry, Tag)
{
    if (cart.count < cart.capacity) {
        cart.count++;
        cart.back() = entry;
    } else {
        CartGrow(&cart, &entry, Tag());
    }
}

/* Moves a matrix to a place. */
static inline void SetPlace(Matrix44 &matrix, float x, float y, float z)
{
    matrix.r3.x = x;
    matrix.r3.y = y;
    matrix.r3.z = z;
    matrix.r3.w = 1.0f;
}

static inline void CopyMatrix(PaneTransform *pane, const Matrix44 &matrix) { pane->matrix = matrix; }

static inline void SetPosition(float x, float y, float z)
{
    Row4 position(x, y, z, 1.0f);
    ModelSetPosition(Lady(SCENE, 0), &position);
}

static inline void PlaceLady(float x, float y, float z) { SetPosition(x, y, z); }

static inline void MoveDialog(Dialog *dialog, float x, float y)
{
    dialog->panes.data[0]->matrix.r3.x = x;
    dialog->panes.data[0]->matrix.r3.y = y;
}

static inline void SizeDialog(Dialog *dialog, float width, float height)
{
    dialog->width = width;
    dialog->height = height;
}

#endif

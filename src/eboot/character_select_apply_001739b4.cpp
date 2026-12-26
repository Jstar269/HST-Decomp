/* HSTMATCH module=EBOOT.BIN start=0x001739b4 end=0x00173e84 symbol=FUN_001739b4 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Applies the character under the cursor of the select screen: hides or loads the preview, refreshes the card and the
   item page, and puts the shared hint text back to its normal place, or shows the "random" hint. */
enum { ID_RANDOM = 0x7fff, ID_EMPTY = 0x7ffe };

struct Entry {
    char pad00[8];
    unsigned char locked;   /* 0x08 */
    char pad09[2];
    unsigned char hiddenA;  /* 0x0b */
    unsigned char hiddenB;  /* 0x0c */
    bool IsFree() const
    {
        bool free;
        if (locked != 0 || hiddenA != 0 || hiddenB != 0)
            free = false;
        else
            free = true;
        return free;
    }
};

struct EntryRow {
    Entry **items;
    int unk04;
    int unk08;
};

struct EntryList {
    int unk00;
    int column;             /* 0x04 */
    int row;                /* 0x08 */
    char pad0c[0x18 - 0xc];
    EntryRow *rows;         /* 0x18 */
};

struct Placement {
    char pad00[0x60];
    float x;                /* 0x60 */
    float y;                /* 0x64 */
};

struct Sprite {
    char pad00[0xe];
    unsigned short flags;   /* 0x0e */
};

struct SpriteSet {
    char pad00[0x10];
    Sprite **sprites;       /* 0x10 */
    int count;              /* 0x14 */
    Sprite *GetSprite(int index) { return sprites[index]; }
};

struct Hint {
    char pad00[4];
    Placement **placement;  /* 0x04 */
    char pad08[0x54 - 8];
    SpriteSet *set;         /* 0x54 */
    char pad58[0x74 - 0x58];
    float scaleX;           /* 0x74 */
    float scaleY;           /* 0x78 */
    void SetPos(float x, float y)
    {
        (*placement)->x = x;
        (*placement)->y = y;
    }
    void SetScale(float x, float y)
    {
        scaleX = x;
        scaleY = y;
    }
};

struct Preview {
    char pad00[0x40];
    unsigned char unk40;    /* 0x40 */
    char pad41[0x59 - 0x41];
    unsigned char visible;  /* 0x59 */
};

struct SelectView;

struct Game;

extern "C" {
extern Hint *DAT_003415ac;
const char *FUN_001fea10(int group, int table, int index);
void FUN_00114168(Hint *hint, int, const char *text, int, int);
void FUN_00115040(Hint *hint, int, const char *text, int, int);
void FUN_00103628(Hint *hint, int visible);
void FUN_00170658(Game *self, int id);
void FUN_0017358c(Game *self, int id);
void FUN_0017d1f0(Preview *preview);
void FUN_0017d1f8(Preview *preview, int costume, int id, int fast);
void FUN_0017de50(Preview *preview, float value);
void FUN_0017df34(Preview *preview);
void FUN_00183954(SelectView *view, int, int, int, EntryList *list, int id);
void FUN_00184040(SelectView *view, int id, int, int, int, int);
void FUN_00187294(SelectView *view, int visible);
}

struct Game {
    char pad000[0x174];
    SelectView *view;               /* 0x174 */
    Preview *preview;               /* 0x178 */
    char pad17c[0x550 - 0x17c];
    int (*GetCostume)(int id);      /* 0x550 */
    char pad554[0x56c - 0x554];
    int randomCount;                /* 0x56c */

    void HidePreview()
    {
        preview->visible = 0;
        FUN_0017d1f0(preview);
    }
    void LoadPreview(int id)
    {
        int costume = GetCostume(id);
        FUN_0017d1f8(preview, costume, id, 1);
    }
    void ShowRandomHint()
    {
        if (randomCount > 0) {
            DAT_003415ac->SetPos(322.0f, 136.0f);
            DAT_003415ac->SetScale(0.9f, 0.9f);
            const char *text = FUN_001fea10(17, 5, 1);
            FUN_00115040(DAT_003415ac, 0, text, 0, 0);
            FUN_00187294(view, 0);
        } else {
            const char *text = FUN_001fea10(17, 5, 5);
            FUN_00114168(DAT_003415ac, 0, text, 0, 0);
        }
    }
    void RestoreHint()
    {
        if (DAT_003415ac != 0 && (DAT_003415ac->set->GetSprite(0)->flags & 3) == 0) {
            FUN_00103628(DAT_003415ac, 1);
            if (DAT_003415ac != 0) {
                DAT_003415ac->SetScale(1.0f, 1.0f);
                DAT_003415ac->SetPos(240.0f, 136.0f);
            }
            FUN_00187294(view, 1);
        }
    }
    void SelectPreview(EntryList *list, int id)
    {
        Entry *entry = list->rows[list->row].items[list->column];
        if (id == ID_RANDOM) {
            HidePreview();
        } else if (id != ID_EMPTY) {
            if (!entry->IsFree())
                HidePreview();
            else
                LoadPreview(id);
        }
    }
};

extern "C" void FUN_001739b4(Game *self, EntryList *list, int id)
{
    Entry *entry = list->rows[list->row].items[list->column];
    if (id == ID_EMPTY || id == ID_RANDOM) {
        FUN_00183954(self->view, 1, 1, 1, list, id);
        FUN_00184040(self->view, id, 1, 0, 1, 0);
        self->HidePreview();
        if (id == ID_RANDOM) {
            self->ShowRandomHint();
        } else {
            self->SelectPreview(list, id);
            self->RestoreHint();
        }
    } else if (!entry->IsFree()) {
        FUN_00183954(self->view, 1, 1, 1, list, id);
        FUN_00184040(self->view, id, 1, 0, 1, 0);
        self->HidePreview();
        self->RestoreHint();
    } else {
        FUN_0017358c(self, id);
        self->LoadPreview(id);
        FUN_00183954(self->view, 1, 1, 1, list, id);
        FUN_00170658(self, id);
        FUN_00184040(self->view, id, 1, 0, 1, 0);
        FUN_0017de50(self->preview, 0.0f);
        self->preview->unk40 = 0;
        FUN_0017df34(self->preview);
        self->RestoreHint();
    }
}

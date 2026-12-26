/* HSTMATCH module=hstp_trans_main.prx start=0x0017fd40 end=0x001802a0 symbol=FUN_0017fd40 lang=c++ */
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

extern "C" void FUN_00177f38(const char *format, ...);
extern const char DAT_002d0050[];   /* "sprite.h" */
extern const char DAT_002d005c[];   /* "sprite_index >= 0 && sprite_index < GetSpriteNum()" */
extern const char DAT_002d0090[];

#define HST_ASSERT(cond, text, file, line) do { if (!(cond)) { FUN_00177f38(DAT_002d0090, text, file, line); for (;;) {} } } while (0)

struct SpriteSet {
    char pad00[0x10];
    Sprite **sprites;       /* 0x10 */
    int count;              /* 0x14 */
    int GetSpriteNum() const { return count; }
    Sprite *GetSprite(int sprite_index)
    {
        HST_ASSERT(sprite_index >= 0 && sprite_index < GetSpriteNum(), DAT_002d005c, DAT_002d0050, 1019);
        return sprites[sprite_index];
    }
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
extern Hint *DAT_003ea8ec;
const char *FUN_0020d1e0(int group, int table, int index);
void FUN_0011e940(Hint *hint, int, const char *text, int, int);
void FUN_0011fe30(Hint *hint, int, const char *text, int, int);
void FUN_00108f54(Hint *hint, int visible);
void FUN_0017c8a4(Game *self, int id);
void FUN_0017f918(Game *self, int id);
void FUN_001898e4(Preview *preview);
void FUN_001898ec(Preview *preview, int costume, int id, int fast);
void FUN_0018a544(Preview *preview, float value);
void FUN_0018a628(Preview *preview);
void FUN_001900a0(SelectView *view, int, int, int, EntryList *list, int id);
void FUN_0019078c(SelectView *view, int id, int, int, int, int);
void FUN_001939e0(SelectView *view, int visible);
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
        FUN_001898e4(preview);
    }
    void LoadPreview(int id)
    {
        int costume = GetCostume(id);
        FUN_001898ec(preview, costume, id, 1);
    }
    void ShowRandomHint()
    {
        if (randomCount > 0) {
            DAT_003ea8ec->SetPos(322.0f, 136.0f);
            DAT_003ea8ec->SetScale(0.9f, 0.9f);
            const char *text = FUN_0020d1e0(17, 5, 1);
            FUN_0011fe30(DAT_003ea8ec, 0, text, 0, 0);
            FUN_001939e0(view, 0);
        } else {
            const char *text = FUN_0020d1e0(17, 5, 5);
            FUN_0011e940(DAT_003ea8ec, 0, text, 0, 0);
        }
    }
    void RestoreHint()
    {
        if (DAT_003ea8ec != 0 && (DAT_003ea8ec->set->GetSprite(0)->flags & 3) == 0) {
            FUN_00108f54(DAT_003ea8ec, 1);
            if (DAT_003ea8ec != 0) {
                DAT_003ea8ec->SetScale(1.0f, 1.0f);
                DAT_003ea8ec->SetPos(240.0f, 136.0f);
            }
            FUN_001939e0(view, 1);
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

extern "C" void FUN_0017fd40(Game *self, EntryList *list, int id)
{
    Entry *entry = list->rows[list->row].items[list->column];
    if (id == ID_EMPTY || id == ID_RANDOM) {
        FUN_001900a0(self->view, 1, 1, 1, list, id);
        FUN_0019078c(self->view, id, 1, 0, 1, 0);
        self->HidePreview();
        if (id == ID_RANDOM) {
            self->ShowRandomHint();
        } else {
            self->SelectPreview(list, id);
            self->RestoreHint();
        }
    } else if (!entry->IsFree()) {
        FUN_001900a0(self->view, 1, 1, 1, list, id);
        FUN_0019078c(self->view, id, 1, 0, 1, 0);
        self->HidePreview();
        self->RestoreHint();
    } else {
        FUN_0017f918(self, id);
        self->LoadPreview(id);
        FUN_001900a0(self->view, 1, 1, 1, list, id);
        FUN_0017c8a4(self, id);
        FUN_0019078c(self->view, id, 1, 0, 1, 0);
        FUN_0018a544(self->preview, 0.0f);
        self->preview->unk40 = 0;
        FUN_0018a628(self->preview);
        self->RestoreHint();
    }
}

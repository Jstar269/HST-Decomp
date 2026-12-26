/* HSTMATCH module=EBOOT.BIN start=0x00092790 end=0x00092c38 symbol=FUN_00092790 lang=c++ data=0x002d2964 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Puts model `key` into item slot `slot`: nothing happens when the slot already holds it, a negative key empties the
   slot. A new item is created and its file requested; then the parts that belong to the slot are set up (face textures,
   body mesh, bone lookups, the racket and the extra animation). Returns true when a new item was made. */
#include "hst/char_model.h"

struct EntryTable;

extern "C" {
extern EntryTable *DAT_00338b08;
extern char *DAT_002d289c[7];           /* bone names of the body */
extern unsigned char DAT_002d2960;
extern char DAT_002d2930[];
extern char DAT_002d294c[];

int FUN_00095058(ModelItem *, int, int, int, unsigned char);
void FUN_00092c38(CharModel *, int);
void *FUN_00000bcc(unsigned);
ModelItem *FUN_00094fa4(void *);
int FUN_00095104(ModelItem *, int, int, int, unsigned char);
void FUN_00092258(CharModel *);
ItemEntry *FUN_000d8c24(EntryTable *, int, int);
void FUN_000143b0(char *, const char *, ...);
void FUN_00093094(CharModel *, char *, char *, int, int);
void *FUN_0005d638(void *, char *, ModelCtrl *, char *, int, const char *, char *, char *);
void FUN_0005d98c(void *, float);
void FUN_00057034(ModelItem *, ModelMesh *);
int FUN_0002fe80(List *, const char *);
int FUN_000564c4(ModelCtrl *);
void FUN_00054464(ModelCtrl *, int, int, int, int);
void FUN_000573a0(ModelItem *, int, char *, int, int);
int *FUN_0005787c(ModelItem *, int);
void FUN_00057b58(float, ModelItem *, int, int);
void FUN_00058ddc(ModelItem *, int, int);
void FUN_00059084(ModelItem *, int);
void FUN_00057648(ModelItem *, int);
}

inline ModelItem *Item(CharModel *self, int slot)
{
    return self->item[slot];
}

inline int HasItem(CharModel *self, int slot, int key, int kind, unsigned char flag)
{
    if (Item(self, slot) != 0) {
        if (FUN_00095058(Item(self, slot), slot, key, kind, flag))
            return 1;
    } else {
        if ((slot == 3 || slot == 4) && key == 0)
            return 1;
        if (key < 0)
            return 1;
    }
    return 0;
}



inline int Find(List *list, const char *name)
{
    return list != 0 ? FUN_0002fe80(list, name) : -1;
}

inline void ShowRacket(CharModel *self, int show)
{
    if (self->item[5] != 0 && self->item[5]->ctrl != 0) {
        int bone = Find(self->item[5]->ctrl->list, DAT_002d2930);
        if (bone >= 0)
            FUN_00054464(self->item[5]->ctrl, -1, bone, (show != 0) ^ 1, 0);
        bone = Find(self->item[5]->ctrl->list, DAT_002d294c);
        if (bone >= 0)
            FUN_00054464(self->item[5]->ctrl, -1, bone, show, 0);
    }
}

extern "C" bool FUN_00092790(CharModel *self, int slot, int key, int kind, unsigned char flag)
{
    bool made = false;
    if (key >= 0) {
        if (!HasItem(self, slot, key, kind, flag)) {
            FUN_00092c38(self, slot);
            void *mem = FUN_00000bcc(sizeof(ModelItem));
            if (mem != 0)
                mem = FUN_00094fa4(mem);
            self->item[slot] = (ModelItem *)mem;
            if (FUN_00095104(self->item[slot], slot, key, kind, flag)) {
                made = true;
                FUN_00092258(self);
                ItemEntry *entry = FUN_000d8c24(DAT_00338b08, slot, key);
                if (slot == 0 && entry != 0 && self->item[0] != 0 && self->item[0]->ctrl != 0) {
                    char face[256];
                    char front[64];
                    char prefix[64];
                    char dir[256];
                    const char *common = 0;
                    if (entry->ownFace == 0) {
                        FUN_000143b0(face, "data/chara/model/face/%02d/face%02d.tat", key, key);
                    } else {
                        FUN_000143b0(face, "data/chara/model/face/100/face100.tat");
                        common = "100_f_";
                        FUN_00093094(self, front, prefix, key, kind);
                    }
                    FUN_000143b0(dir, "data/chara/model/face/%02d/", key);
                    void *anim = FUN_00000bcc(20);
                    if (anim != 0)
                        anim = FUN_0005d638(anim, face, self->item[0]->ctrl, dir, 0, common, front, prefix);
                    self->unk70 = anim;
                    FUN_0005d98c(self->unk70, 0.0f);
                }
                if (slot == 2 && self->item[2] != 0 && self->mesh != 0)
                    FUN_00057034(self->item[2], self->mesh);
                if (slot == 2) {
                    for (unsigned i = 0; i < 7; i++)
                        self->index[i] = Find(self->item[slot]->ctrl->list, DAT_002d289c[i]);
                }
                if (slot == 2 && DAT_002d2960 && FUN_000564c4(self->item[2]->ctrl))
                    DAT_002d2960 = 0;
                if (slot == 5) {
                    self->unk20 = Find(self->item[slot]->ctrl->list, "node_hit");
                    ShowRacket(self, 1);
                }
                if ((slot == 3 || slot == 4) && entry != 0 && entry->hasMotion != 0) {
                    char path[128];
                    FUN_000143b0(path, "data/chara/model/etc/%02d/etc%02d.i3m", key, key);
                    FUN_000573a0(self->item[slot], 0, path, 0, 0);
                    int *motion = FUN_0005787c(self->item[slot], 0);
                    if (motion != 0 && *motion != 0) {
                        FUN_00057b58(0.0f, self->item[slot], 0, 0);
                        FUN_00058ddc(self->item[slot], 1, -1);
                        FUN_00059084(self->item[slot], -1);
                    } else {
                        FUN_00057648(self->item[slot], 0);
                    }
                }
            } else {
                FUN_00092c38(self, slot);
            }
        }
    } else {
        FUN_00092c38(self, slot);
    }
    return made;
}

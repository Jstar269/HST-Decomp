/* HSTMATCH module=hstp_trans_main.prx start=0x000944c0 end=0x00094a98 symbol=FUN_000944c0 lang=c++ data=0x00378b80 */
/* Reconstruction by an AI agent: port of char_model_set_item_00092790.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Puts model `key` into item slot `slot`: nothing happens when the slot already holds it, a negative key empties the
   slot. A new item is created and its file requested; then the parts that belong to the slot are set up (face textures,
   body mesh, bone lookups, the racket and the extra animation). Returns true when a new item was made. */
#include "hst/char_model.h"

#define PC_ASSERT(cond, text, line) do { if (!(cond)) { FUN_00094494("assertion \"%s\" failed: file \"%s\", line %d\n", text, "PCObject.cpp", line); for (;;) {} } } while (0)

struct EntryTable;

extern "C" {
extern const char DAT_002ceb10[];        /* assertion "%s" failed: file "%s", line %d */
extern const char DAT_002ceaec[];        /* 0 <= part && part < PCP_PART_NUM */
extern const char DAT_002ceae0[];        /* PCObject.h */
void FUN_00094494(const char *, ...);
extern EntryTable *DAT_003e1e48;
extern char *DAT_00378ab8[7];           /* bone names of the body */
extern unsigned char DAT_00378b7c;
extern char DAT_00378b4c[];
extern char DAT_00378b68[];

int FUN_00097064(ModelItem *, int, int, int, unsigned char);
void FUN_00094a98(CharModel *, int);
void *FUN_00000bcc(unsigned);
ModelItem *FUN_00096fb0(void *);
int FUN_00097110(ModelItem *, int, int, int, unsigned char);
void FUN_00093ef0(CharModel *);
ItemEntry *FUN_000dca74(EntryTable *, int, int);
void FUN_000143b0(char *, const char *, ...);
void FUN_00094f28(CharModel *, char *, char *, int, int);
void *FUN_0005e454(void *, char *, ModelCtrl *, char *, int, const char *, char *, char *);
void FUN_0005e7a8(void *, float);
void FUN_00057c88(ModelItem *, ModelMesh *);
int FUN_0002fea8(List *, const char *);
int FUN_000570d8(ModelCtrl *);
void FUN_00054fb0(ModelCtrl *, int, int, int, int);
void FUN_00057ff4(ModelItem *, int, char *, int, int);
int *FUN_000584d0(ModelItem *, int);
void FUN_000587ac(float, ModelItem *, int, int);
void FUN_00059ac0(ModelItem *, int, int);
void FUN_00059d68(ModelItem *, int);
void FUN_0005829c(ModelItem *, int);
}

inline ModelItem *Item(CharModel *self, int slot)
{
    if (!(0 <= slot && slot < CHAR_ITEM_SLOTS)) {
        FUN_00094494(DAT_002ceb10, DAT_002ceaec, DAT_002ceae0, 133);
        for (;;) {}
    }
    return self->item[slot];
}

inline int HasItem(CharModel *self, int slot, int key, int kind, unsigned char flag)
{
    if (Item(self, slot) != 0) {
        if (FUN_00097064(Item(self, slot), slot, key, kind, flag))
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
    return list != 0 ? FUN_0002fea8(list, name) : -1;
}

inline void ShowRacket(CharModel *self, int show)
{
    if (self->item[5] != 0 && self->item[5]->ctrl != 0) {
        int bone = Find(self->item[5]->ctrl->list, DAT_00378b4c);
        if (bone >= 0)
            FUN_00054fb0(self->item[5]->ctrl, -1, bone, (show != 0) ^ 1, 0);
        bone = Find(self->item[5]->ctrl->list, DAT_00378b68);
        if (bone >= 0)
            FUN_00054fb0(self->item[5]->ctrl, -1, bone, show, 0);
    }
}

extern "C" bool FUN_000944c0(CharModel *self, int slot, int key, int kind, unsigned char flag)
{
    bool made = false;
    PC_ASSERT(0 <= slot && slot < CHAR_ITEM_SLOTS, "0 <= part && part < PCP_PART_NUM", 570);
    if (key >= 0) {
        if (!HasItem(self, slot, key, kind, flag)) {
            FUN_00094a98(self, slot);
            void *mem = FUN_00000bcc(sizeof(ModelItem));
            if (mem != 0)
                mem = FUN_00096fb0(mem);
            self->item[slot] = (ModelItem *)mem;
            if (FUN_00097110(self->item[slot], slot, key, kind, flag)) {
                made = true;
                FUN_00093ef0(self);
                ItemEntry *entry = FUN_000dca74(DAT_003e1e48, slot, key);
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
                        FUN_00094f28(self, front, prefix, key, kind);
                    }
                    FUN_000143b0(dir, "data/chara/model/face/%02d/", key);
                    void *anim = FUN_00000bcc(20);
                    if (anim != 0)
                        anim = FUN_0005e454(anim, face, self->item[0]->ctrl, dir, 0, common, front, prefix);
                    self->unk70 = anim;
                    FUN_0005e7a8(self->unk70, 0.0f);
                }
                if (slot == 2 && self->item[2] != 0 && self->mesh != 0)
                    FUN_00057c88(self->item[2], self->mesh);
                if (slot == 2) {
                    for (unsigned i = 0; i < 7; i++) {
                        PC_ASSERT(i < 7, "i < BULK_OF(g_NodeName)", 648);
                        self->index[i] = Find(self->item[slot]->ctrl->list, DAT_00378ab8[i]);
                        PC_ASSERT(self->index[i] >= 0, "m_NodeIndex[i] >= 0", 650);
                    }
                }
                if (slot == 2 && DAT_00378b7c && FUN_000570d8(self->item[2]->ctrl))
                    DAT_00378b7c = 0;
                if (slot == 5) {
                    self->unk20 = Find(self->item[slot]->ctrl->list, "node_hit");
                    PC_ASSERT(self->unk20 >= 0, "m_RacketNodeHitIndex >= 0", 674);
                    ShowRacket(self, 1);
                }
                if ((slot == 3 || slot == 4) && entry != 0 && entry->hasMotion != 0) {
                    char path[128];
                    FUN_000143b0(path, "data/chara/model/etc/%02d/etc%02d.i3m", key, key);
                    FUN_00057ff4(self->item[slot], 0, path, 0, 0);
                    int *motion = FUN_000584d0(self->item[slot], 0);
                    if (motion != 0 && *motion != 0) {
                        FUN_000587ac(0.0f, self->item[slot], 0, 0);
                        FUN_00059ac0(self->item[slot], 1, -1);
                        FUN_00059d68(self->item[slot], -1);
                    } else {
                        FUN_0005829c(self->item[slot], 0);
                    }
                }
            } else {
                FUN_00094a98(self, slot);
            }
        }
    } else {
        FUN_00094a98(self, slot);
    }
    return made;
}

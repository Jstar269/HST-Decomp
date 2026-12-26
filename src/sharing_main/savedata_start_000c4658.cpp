/* HSTMATCH module=hstp_trans_main.prx start=0x000c4658 end=0x000c4a80 symbol=FUN_000c4658 lang=c++ rodata=0x002d0358 data=0x0037c32c */
/* Reconstruction by an AI agent: port of savedata_start_000c0fb8.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Fills the parameter block of the system's savedata dialog for the pack's mode and layout and starts the dialog.
   Returns 0 when it does not start. */
#include "hst/data_pack.h"

enum {
    LAYOUT_FILES = 3,
    LAYOUT_SIZES = 4,
    LAYOUT_DATA = 5,
    LAYOUT_ERASE = 6
};

extern "C" {
extern int DAT_003e1e10;        /* last error */

void FUN_000114c0(void *dst, int value, int size);
void FUN_000149a8(char *dst, const char *src);
void FUN_00011090(void *dst, const void *src, int size);
void FUN_001a5d44(SaveParam *param);
void FUN_000c4bd4(DataPack *self);
int FUN_000c41fc(const char *msg, ...);
int FUN_002c79f0(SaveParam *param);

extern const char DAT_0037c354[]; /* sceUtilitySavedataInitStart Error : 0x%08x */
}


extern "C" int FUN_000c4658(DataPack *self, int layout)
{
    int error;

    self->unk40 = layout;
    FUN_000114c0(&self->param, 0, sizeof(SaveParam));
    self->param.size = sizeof(SaveParam);
    self->param.buttonSwap = 0;
    self->param.graphicsThread = 42;
    self->param.accessThread = 44;
    self->param.fontThread = 43;
    self->param.soundThread = 41;
    FUN_001a5d44(&self->param);
    FUN_00011090(self->param.key, &self->tf.key, sizeof(PackKey));
    self->param.secureVersion = 0;
    FUN_000149a8(self->param.gameName, self->tf.names.game);
    FUN_000149a8(self->param.saveName, self->tf.names.save);
    if (self->entries.size != 0 && self->unk40 != LAYOUT_FILES && self->unk40 != LAYOUT_SIZES) {
        FUN_000149a8(self->param.fileName, self->entries.data->name);
        if (self->mode >= 5 && self->mode < 10)
            self->param.data = self->entries.data->owned;
        else
            self->param.data = self->entries.data->data;
        self->param.dataCapacity = self->entries.data->size;
        self->param.dataSize = self->entries.data->size;
    }
    if (self->mode == 0) {
        FUN_000114c0(&self->msFree, 0, sizeof(SaveMsFree));
        FUN_000114c0(&self->msData, 0, sizeof(SaveMsData));
        FUN_000114c0(&self->utilityData, 0, sizeof(SaveUtilityData));
        FUN_000149a8(self->msData.gameName, self->tf.names.game);
        FUN_000149a8(self->msData.saveName, self->tf.names.save);
        self->param.msFree = &self->msFree;
        self->param.msData = &self->msData;
        self->param.utilityData = &self->utilityData;
    }
    switch (self->mode) {
    case 0:
        self->param.mode = 8;
        break;
    case 5:
        self->param.mode = 0;
        break;
    case 1:
        self->param.mode = 3;
        break;
    case 6:
        self->param.mode = 2;
        break;
    case 2:
        self->param.mode = 1;
        break;
    case 7:
        self->param.mode = 0;
        break;
    case 3:
        self->param.mode = 5;
        break;
    case 8:
        self->param.mode = 4;
        break;
    case 4:
    case 9:
        switch (self->unk40) {
        case LAYOUT_FILES:
            self->param.mode = 12;
            break;
        case LAYOUT_SIZES:
            self->param.mode = 22;
            break;
        case LAYOUT_DATA:
            if (self->unk44)
                self->param.mode = 13;
            else
                self->param.mode = 17;
            break;
        case LAYOUT_ERASE:
            self->param.mode = 15;
            break;
        }
        break;
    case 10:
        self->param.mode = 10;
        break;
    case 11:
        self->param.mode = 9;
        break;
    case 12:
        self->param.mode = 6;
        self->param.nameList = "99999";
        break;
    case 13:
        self->param.mode = 7;
        break;
    }
    if (self->mode == 4 || self->mode == 9) {
        switch (self->unk40) {
        case LAYOUT_FILES:
            FUN_000114c0(&self->fileList, 0, sizeof(SaveFileList));
            self->fileList.maxSecure = self->items.count;
            self->fileList.secure = self->table72c;
            self->param.fileList = &self->fileList;
            break;
        case LAYOUT_SIZES:
            self->unk694 = 2;
            for (int i = 0; i < self->items.count; i++) {
                FUN_000149a8(self->table76c[i].name, self->items[i].name);
                self->table76c[i].size = self->items[i].size;
            }
            FUN_000114c0(&self->sizeInfo, 0, sizeof(SaveSizeInfo));
            self->sizeInfo.numSecure = self->items.count;
            self->sizeInfo.secure = self->table76c;
            self->param.sizeInfo = &self->sizeInfo;
            break;
        case LAYOUT_DATA:
            break;
        case LAYOUT_ERASE:
            break;
        }
    } else {
        self->unk694 = 0;
    }
    self->param.multiStatus = self->unk694;
    if (self->unk44)
        FUN_000c4bd4(self);
    error = FUN_002c79f0(&self->param);
    if (error != 0) {
        DAT_003e1e10 = FUN_000c41fc(DAT_0037c354, error);
        return 0;
    }
    return 1;
}

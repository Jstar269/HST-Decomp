/* HSTMATCH module=EBOOT.BIN start=0x0028f5e4 end=0x0028fb44 symbol=FUN_0028f5e4 lang=c++ helpers=FUN_0028fb44@0x0028fb44-0x0028fb70 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. The local logger is placed by helpers=. */
#include "hst/player_service.h"

extern "C" {
extern unsigned char DAT_0034a80c;
extern const char DAT_002ff030[], DAT_002ff03c[], DAT_002ff060[], DAT_002ff090[], DAT_002ff0b0[];
extern const char DAT_002ff0d8[], DAT_002ff100[], DAT_002ff120[], DAT_002ff14c[], DAT_002ff168[];
extern const char DAT_002ff190[], DAT_002ff1bc[], DAT_002ff1e8[], DAT_002ff1f4[], DAT_002ff220[];
extern const char DAT_002ff238[], DAT_002ff25c[], DAT_002ff27c[], DAT_002ff2a8[], DAT_002ff2d0[];
extern const char DAT_002ff300[], DAT_002ff320[], DAT_002ff34c[], DAT_002ff36c[];
void *FUN_00010184(unsigned, unsigned);
void FUN_000104e0(void *);
void *FUN_000114c0(void *, int, unsigned);
int FUN_000613ec();
int FUN_0006151c(int, unsigned);
int FUN_0006165c();
int FUN_00290288();
void FUN_002903cc();
int FUN_002918f0(ServiceSock *, const char *, PlayerService *, const char *, int, unsigned, int);
int FUN_002b78d0(int);
int FUN_002b7970(const char *, int, int, int, int);
int FUN_002b7990();
int FUN_002b7a00(int, void **, unsigned *);
int FUN_002b7a08(int);
int FUN_002b7c18(int);
int FUN_002b7cc0(int);
int FUN_002b7d48();
int FUN_002b7d50();
int FUN_002b7e80(PlayerService *, int, int);
int FUN_002b7e88(PlayerService *, PsmfCreateData *);
int FUN_002b7e98(PlayerService *, void *, unsigned);
unsigned FUN_002b7ea0(PlayerService *);
int FUN_002b7ec0(PlayerService *);
static void FUN_0028fb44(...);
}

extern "C" int FUN_0028f5e4(PlayerService *self, unsigned char loadModules)
{
    int status;
    void *memory;
    if (DAT_0034a80c != 0) {
        return 0;
    }
    if (self->ready != 0) {
        return 1;
    }
    FUN_0028fb44(DAT_002ff03c);
    self->loadModules = loadModules;
    if (self->loadModules != 0) {
        if (!static_cast<unsigned char>(FUN_00290288())) {
            goto failed;
        }
        if (DAT_0034a80c != 0) {
            FUN_0028fb44(DAT_002ff060);
            goto failed;
        }
    }
    FUN_0006165c();
    status = FUN_000613ec();
    if (status != 0) {
        FUN_0028fb44(DAT_002ff090, status);
        goto unload;
    }
    status = FUN_0006151c(0, 0x800);
    if (status != 0) {
        FUN_0028fb44(DAT_002ff0b0, status);
        goto stop_audio;
    }
    status = FUN_002b7c18(0x303);
    if (status < 0) {
        FUN_0028fb44(DAT_002ff0d8, status);
        goto stop_audio;
    }
    status = FUN_002b7d48();
    if (status != 0) {
        FUN_0028fb44(DAT_002ff100, status);
        goto stop_module;
    }
    if (DAT_0034a80c != 0) {
        FUN_0028fb44(DAT_002ff060);
        goto stop_module;
    }
    self->create.size = 0x300000;
    self->create.priority = FUN_002b7990() + 2;
    status = FUN_002b7a00(0, &memory, &self->create.size);
    if (status < 0) {
        FUN_0028fb44(DAT_002ff120, status);
        goto stop_decoder;
    }
    if (self->create.size < 0x300000) {
        FUN_0028fb44(DAT_002ff14c);
        goto stop_decoder;
    }
    self->create.buffer = memory;
    status = FUN_002b7e88(self, &self->create);
    if (status != 0) {
        FUN_0028fb44(DAT_002ff168, status);
        goto release_memory;
    }
    if (self->unke4 != 0) {
        FUN_000104e0(self->unke4);
        self->unke4 = 0;
    }
    self->unke4 = FUN_00010184(64, 0x10000);
    status = FUN_002b7e98(self, self->unke4, 0x10000);
    if (status < 0) {
        FUN_0028fb44(DAT_002ff190, status);
        goto close_decoder;
    }
    self->unkdc = FUN_002b7ea0(self);
    for (unsigned i = 0; i < 2; ++i) {
        if (self->unkd4[i] != 0) {
            FUN_000104e0(self->unkd4[i]);
            self->unkd4[i] = 0;
        }
        self->unkd4[i] = FUN_00010184(64, self->unkdc);
        FUN_000114c0(self->unkd4[i], 0, self->unkdc);
    }
    status = FUN_002b7e80(self, 0, 1);
    if (status != 0) {
        FUN_0028fb44(DAT_002ff1bc, status);
        goto free_buffers;
    }
    int streamStatus;
    streamStatus = FUN_002b7e80(self, 1, 3);
    if (streamStatus != 0) {
        FUN_0028fb44(DAT_002ff1bc, streamStatus);
        goto free_buffers;
    }
    self->pipe = FUN_002b7970(DAT_002ff1e8, 2, 0, 0x100, 0);
    if (self->pipe < 0) {
        FUN_0028fb44(DAT_002ff1f4, streamStatus);
        goto free_buffers;
    }
    if (!static_cast<unsigned char>(FUN_002918f0(&self->a, DAT_002ff220, self, DAT_002ff030, FUN_002b7990() + 3, 0x800, 0))) {
        FUN_0028fb44(DAT_002ff238);
    } else {
        if (self->unk2c != 0) {
            FUN_000104e0(self->unk2c);
            self->unk2c = 0;
        }
        self->unk2c = FUN_00010184(64, 0x88000);
        if (DAT_0034a80c != 0) {
            FUN_0028fb44(DAT_002ff060);
            goto close_pipe;
        }
        FUN_0028fb44(DAT_002ff25c);
        self->unke8 = 0;
        self->unke0 = 0;
        self->unk29 = 0;
        self->ready = 1;
        self->unk2a = 0;
        return 1;
    }
close_pipe:
    status = FUN_002b78d0(self->pipe);
    if (status != 0) {
        FUN_0028fb44(DAT_002ff27c, status);
    }
free_buffers:
    for (unsigned i = 0; i < 2; ++i) {
        if (self->unkd4[i] != 0) {
            FUN_000104e0(self->unkd4[i]);
            self->unkd4[i] = 0;
        }
    }
    if (self->unke4 != 0) {
        FUN_000104e0(self->unke4);
        self->unke4 = 0;
    }
close_decoder:
    status = FUN_002b7ec0(self);
    if (status != 0) {
        FUN_0028fb44(DAT_002ff2a8, status);
    }
release_memory:
    status = FUN_002b7a08(0);
    if (status < 0) {
        FUN_0028fb44(DAT_002ff2d0, status);
    }
stop_decoder:
    status = FUN_002b7d50();
    if (status != 0) {
        FUN_0028fb44(DAT_002ff300, status);
    }
stop_module:
    status = FUN_002b7cc0(0x303);
    if (status < 0) {
        FUN_0028fb44(DAT_002ff320, status);
    }
stop_audio:
    status = FUN_0006165c();
    if (status != 0) {
        FUN_0028fb44(DAT_002ff34c, status);
    }
unload:
    if (self->loadModules != 0) {
        FUN_002903cc();
    }
failed:
    FUN_0028fb44(DAT_002ff36c);
    self->unke8 = 0;
    self->unke0 = 0;
    self->unk29 = 0;
    self->ready = 0;
    self->unk2a = 0;
    return 0;
}

extern "C" {
static void FUN_0028fb44(...) {}
}



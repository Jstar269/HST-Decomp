/* HSTMATCH module=hstp_trans_main.prx start=0x002a0dac end=0x002a130c symbol=FUN_002a0dac lang=c++ helpers=FUN_002a130c@0x002a130c-0x002a1338 */
/* Reconstruction by an AI agent: port of psmf_initialize_0028f5e4.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
#include "hst/player_service.h"

extern "C" {
extern unsigned char DAT_003f3b3c;
extern const char DAT_003a7f84[], DAT_003a7f90[], DAT_003a7fb4[], DAT_003a7fe4[], DAT_003a8004[];
extern const char DAT_003a802c[], DAT_003a8054[], DAT_003a8074[], DAT_003a80a0[], DAT_003a80bc[];
extern const char DAT_003a80e4[], DAT_003a8110[], DAT_003a813c[], DAT_003a8148[], DAT_003a8174[];
extern const char DAT_003a818c[], DAT_003a81b0[], DAT_003a81d0[], DAT_003a81fc[], DAT_003a8224[];
extern const char DAT_003a8254[], DAT_003a8274[], DAT_003a82a0[], DAT_003a82c0[];
void *FUN_00010184(unsigned, unsigned);
void FUN_000104e0(void *);
void *FUN_000114c0(void *, int, unsigned);
int FUN_00062270();
int FUN_000623a0(int, unsigned);
int FUN_000624e0();
int FUN_002a19e0();
void FUN_002a1b24();
int FUN_002a2efc(ServiceSock *, const char *, PlayerService *, const char *, int, unsigned, int);
int FUN_002c7670(int);
int FUN_002c7710(const char *, int, int, int, int);
int FUN_002c7730();
int FUN_002c77a0(int, void **, unsigned *);
int FUN_002c77a8(int);
int FUN_002c79b8(int);
int FUN_002c7a60(int);
int FUN_002c7ad0();
int FUN_002c7ad8();
int FUN_002c7c08(PlayerService *, int, int);
int FUN_002c7c10(PlayerService *, PsmfCreateData *);
int FUN_002c7c18(PlayerService *, void *, unsigned);
unsigned FUN_002c7c20(PlayerService *);
int FUN_002c7c40(PlayerService *);
static void FUN_002a130c(...);
}

extern "C" int FUN_002a0dac(PlayerService *self, unsigned char loadModules)
{
    int status;
    void *memory;
    if (DAT_003f3b3c != 0) {
        return 0;
    }
    if (self->ready != 0) {
        return 1;
    }
    FUN_002a130c(DAT_003a7f90);
    self->loadModules = loadModules;
    if (self->loadModules != 0) {
        if (!static_cast<unsigned char>(FUN_002a19e0())) {
            goto failed;
        }
        if (DAT_003f3b3c != 0) {
            FUN_002a130c(DAT_003a7fb4);
            goto failed;
        }
    }
    FUN_000624e0();
    status = FUN_00062270();
    if (status != 0) {
        FUN_002a130c(DAT_003a7fe4, status);
        goto unload;
    }
    status = FUN_000623a0(0, 0x800);
    if (status != 0) {
        FUN_002a130c(DAT_003a8004, status);
        goto stop_audio;
    }
    status = FUN_002c79b8(0x303);
    if (status < 0) {
        FUN_002a130c(DAT_003a802c, status);
        goto stop_audio;
    }
    status = FUN_002c7ad0();
    if (status != 0) {
        FUN_002a130c(DAT_003a8054, status);
        goto stop_module;
    }
    if (DAT_003f3b3c != 0) {
        FUN_002a130c(DAT_003a7fb4);
        goto stop_module;
    }
    self->create.size = 0x300000;
    self->create.priority = FUN_002c7730() + 2;
    status = FUN_002c77a0(0, &memory, &self->create.size);
    if (status < 0) {
        FUN_002a130c(DAT_003a8074, status);
        goto stop_decoder;
    }
    if (self->create.size < 0x300000) {
        FUN_002a130c(DAT_003a80a0);
        goto stop_decoder;
    }
    self->create.buffer = memory;
    status = FUN_002c7c10(self, &self->create);
    if (status != 0) {
        FUN_002a130c(DAT_003a80bc, status);
        goto release_memory;
    }
    if (self->unke4 != 0) {
        FUN_000104e0(self->unke4);
        self->unke4 = 0;
    }
    self->unke4 = FUN_00010184(64, 0x10000);
    status = FUN_002c7c18(self, self->unke4, 0x10000);
    if (status < 0) {
        FUN_002a130c(DAT_003a80e4, status);
        goto close_decoder;
    }
    self->unkdc = FUN_002c7c20(self);
    for (unsigned i = 0; i < 2; ++i) {
        if (self->unkd4[i] != 0) {
            FUN_000104e0(self->unkd4[i]);
            self->unkd4[i] = 0;
        }
        self->unkd4[i] = FUN_00010184(64, self->unkdc);
        FUN_000114c0(self->unkd4[i], 0, self->unkdc);
    }
    status = FUN_002c7c08(self, 0, 1);
    if (status != 0) {
        FUN_002a130c(DAT_003a8110, status);
        goto free_buffers;
    }
    int streamStatus;
    streamStatus = FUN_002c7c08(self, 1, 3);
    if (streamStatus != 0) {
        FUN_002a130c(DAT_003a8110, streamStatus);
        goto free_buffers;
    }
    self->pipe = FUN_002c7710(DAT_003a813c, 2, 0, 0x100, 0);
    if (self->pipe < 0) {
        FUN_002a130c(DAT_003a8148, streamStatus);
        goto free_buffers;
    }
    if (!static_cast<unsigned char>(FUN_002a2efc(&self->a, DAT_003a8174, self, DAT_003a7f84, FUN_002c7730() + 3, 0x800, 0))) {
        FUN_002a130c(DAT_003a818c);
    } else {
        if (self->unk2c != 0) {
            FUN_000104e0(self->unk2c);
            self->unk2c = 0;
        }
        self->unk2c = FUN_00010184(64, 0x88000);
        if (DAT_003f3b3c != 0) {
            FUN_002a130c(DAT_003a7fb4);
            goto close_pipe;
        }
        FUN_002a130c(DAT_003a81b0);
        self->unke8 = 0;
        self->unke0 = 0;
        self->unk29 = 0;
        self->ready = 1;
        self->unk2a = 0;
        return 1;
    }
close_pipe:
    status = FUN_002c7670(self->pipe);
    if (status != 0) {
        FUN_002a130c(DAT_003a81d0, status);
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
    status = FUN_002c7c40(self);
    if (status != 0) {
        FUN_002a130c(DAT_003a81fc, status);
    }
release_memory:
    status = FUN_002c77a8(0);
    if (status < 0) {
        FUN_002a130c(DAT_003a8224, status);
    }
stop_decoder:
    status = FUN_002c7ad8();
    if (status != 0) {
        FUN_002a130c(DAT_003a8254, status);
    }
stop_module:
    status = FUN_002c7a60(0x303);
    if (status < 0) {
        FUN_002a130c(DAT_003a8274, status);
    }
stop_audio:
    status = FUN_000624e0();
    if (status != 0) {
        FUN_002a130c(DAT_003a82a0, status);
    }
unload:
    if (self->loadModules != 0) {
        FUN_002a1b24();
    }
failed:
    FUN_002a130c(DAT_003a82c0);
    self->unke8 = 0;
    self->unke0 = 0;
    self->unk29 = 0;
    self->ready = 0;
    self->unk2a = 0;
    return 0;
}

extern "C" {
static void FUN_002a130c(...) {}
}



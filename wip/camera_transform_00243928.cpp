/* HSTMATCH module=EBOOT.BIN start=0x00243928 end=0x00244188 symbol=FUN_00243928 lang=c++ */

struct TransformVector {
    float x, y, z, w;
    TransformVector() {}
    TransformVector(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    TransformVector(const TransformVector &v) : x(v.x), y(v.y), z(v.z), w(v.w) {}
    TransformVector &operator=(const TransformVector &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }
} __attribute__((aligned(16)));

struct TransformMatrix {
    TransformVector axis[3];
    TransformVector translation;
} __attribute__((aligned(16)));

struct TransformController {
    char unknown00[0x48];
    unsigned char updateDirection;
    char unknown49[7];
    int step;
    char unknown54[0xc];
    char transformState[0x160];
    TransformMatrix *transforms;
    char unknown1c4[0x9c];
    int effect;
    char unknown264[0x1c];
    TransformVector position;
    char unknown290[0x10];
    const TransformVector **points;
    char unknown2a4[8];
    int mode;
    char unknown2b0[4];
    int steps;
    float speed;
    float pitch;
    char unknown2c0[0x30];
    TransformVector direction;
    char unknown300[4];
    int transformIndex;
    int secondaryIndex;
};

extern "C" TransformVector FUN_00022434(const TransformVector &, const TransformVector &);
extern "C" TransformVector FUN_00022418(const TransformVector &, const TransformVector &);
extern "C" TransformVector FUN_00022498(const TransformVector &, float);
extern "C" TransformVector FUN_00022518(const TransformVector &);
extern "C" float FUN_000224d8(const TransformVector &, const TransformVector &);
extern "C" float FUN_00022e44(float);
extern "C" TransformMatrix FUN_0001d998(const TransformVector &);
extern "C" void FUN_00022450(TransformVector *, const TransformVector *, const TransformVector *);
extern "C" void FUN_00055044(void *, const TransformMatrix *);
extern "C" void FUN_0005922c(void *);
extern "C" TransformMatrix DAT_002bc410;
extern "C" float DAT_002bc414, DAT_002bc418, DAT_002bc41c;
extern "C" float DAT_002bc420, DAT_002bc424, DAT_002bc428, DAT_002bc42c;
extern "C" float DAT_002bc430, DAT_002bc434, DAT_002bc438, DAT_002bc43c;

extern "C" void FUN_00243928(TransformController *self)
{
    TransformVector delta;
    delta = FUN_00022434(*self->points[1], *self->points[0]);
    float distance = FUN_00022e44(FUN_000224d8(delta, delta));
    TransformVector direction;
    direction = FUN_00022518(delta);
    direction.w = 0.0f;
    if (self->mode == 6) {
        if (self->updateDirection) {
            delta = FUN_00022434(*self->points[0], self->position);
            TransformVector normalized;
            normalized = FUN_00022518(delta);
            normalized.w = 0.0f;
            self->direction = normalized;
        }
        direction = self->direction;
        direction.y = -self->pitch;
    }
    if (self->mode == 1)
        direction.y = -self->pitch;

    direction = FUN_00022518(direction);
    direction.w = 0.0f;
    TransformVector movement = direction;
    TransformMatrix transform;
    transform = FUN_0001d998(movement);

    if (self->mode == 1 || self->mode == 6) {
        if (self->mode == 6) {
            movement = FUN_00022498(movement, distance / self->steps);
            self->position = FUN_00022418(self->position, movement);
        } else {
            movement = FUN_00022498(movement, self->speed);
            TransformVector step;
            step = FUN_00022498(movement, 1.0f);
            TransformVector frameStep;
            frameStep = FUN_00022498(step, 1.0f / 30.0f);
            self->position = FUN_00022418(self->position, frameStep);
        }
    } else {
        TransformVector step;
        step = FUN_00022498(delta, (float)self->step / self->steps);
        self->position = FUN_00022418(*self->points[0], step);
    }
    transform.translation = self->position;
    int effect = self->effect;
    if (effect == 1 || effect == 5 || effect == 15 || effect == 18 ||
        effect == 32 || effect == 21 || effect == 23) {
        FUN_00055044(self->transformState, &DAT_002bc410);
        transform.translation = FUN_00022498(self->position, 100.0f);
        const TransformVector flipX(1.0f, 1.0f, -1.0f, 1.0f);
        FUN_00022450(&transform.axis[0], &transform.axis[0], &flipX);
        const TransformVector flipY(1.0f, 1.0f, -1.0f, 1.0f);
        FUN_00022450(&transform.axis[1], &transform.axis[1], &flipY);
        const TransformVector flipZ(-1.0f, -1.0f, 1.0f, 1.0f);
        FUN_00022450(&transform.axis[2], &transform.axis[2], &flipZ);
        const TransformVector flipTranslation(-1.0f, -1.0f, 1.0f, 1.0f);
        FUN_00022450(&transform.translation, &transform.translation, &flipTranslation);
        self->transforms[self->transformIndex] = transform;

        float xx = DAT_002bc410.axis[0].x;
        float xy = DAT_002bc414;
        float xz = DAT_002bc418;
        float xw = DAT_002bc41c;
        float yx = DAT_002bc420;
        float yy = DAT_002bc424;
        float yz = DAT_002bc428;
        float yw = DAT_002bc42c;
        float zx = DAT_002bc430;
        float zy = DAT_002bc434;
        float zz = DAT_002bc438;
        float zw = DAT_002bc43c;
        TransformVector translated;
        translated = FUN_00022498(self->position, 100.0f);
        TransformMatrix secondary;
        secondary.axis[0] = TransformVector(xx, xy, xz, xw);
        secondary.axis[1] = TransformVector(yx, yy, yz, yw);
        secondary.axis[2] = TransformVector(zx, zy, zz, zw);
        secondary.translation = TransformVector(-translated.x, 10.0f, translated.z, translated.w);
        self->transforms[self->secondaryIndex] = secondary;
        FUN_0005922c(self->transformState);
    } else {
        FUN_00055044(self->transformState, &transform);
    }
}



// The frame and floating-point saves line up. Vector result slots, matrix copies,
// and the mode branches still differ, beginning with the first result slot.
// Const matrix globals let MWCC sink the loads. An inline normalized-vector
// result increases the emitted length but raises the difference count.
// near miss from lane sol62-med-20261208 (unreviewed)

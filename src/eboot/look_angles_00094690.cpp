/* HSTMATCH module=EBOOT.BIN start=0x00094690 end=0x000947d4 symbol=FUN_00094690 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lanes api-hstm and terraflex); exact match verified; names and types await human review. */
/* Gives the yaw, pitch and roll of a view from its forward and up vectors. turned_x and turned_z are not used: the
   original calls the trigonometric functions for them and drops the results. */
struct Vec4 {
    float x, y, z, w;
};
struct Angles {
    float yaw, pitch, roll;
};
struct Camera;
extern "C" {
float FUN_0000bc34(float angle); /* cosf */
float FUN_0000bf34(float angle); /* sinf */
float FUN_0000c6dc(float y, float x); /* atan2f */
}
extern "C" void FUN_00094690(Camera *self, Angles *out, const Vec4 *forward, const Vec4 *up)
{
    float fx;
    float lean;
    float yaw;
    float side;
    float fy;
    float depth;
    float fz;
    float heading;
    float pitch;
    float top;
    float uz;
    float uy;
    float ux;
    ux = up->x;
    uy = up->y;
    uz = up->z;
    fx = forward->x;
    fy = forward->y;
    fz = forward->z;
    yaw = FUN_0000c6dc(fx, fz);
    out->yaw = yaw;
    float turned_x = fx * FUN_0000bc34(yaw) - fz * FUN_0000bf34(yaw);
    depth = fx * FUN_0000bf34(yaw) + fz * FUN_0000bc34(yaw);
    heading = out->yaw;
    side = ux * FUN_0000bc34(heading) - uz * FUN_0000bf34(heading);
    lean = ux * FUN_0000bf34(heading) + uz * FUN_0000bc34(heading);
    pitch = FUN_0000c6dc(fy, depth);
    out->pitch = pitch;
    top = uy * FUN_0000bc34(pitch) - lean * FUN_0000bf34(pitch);
    float turned_z = uy * FUN_0000bf34(pitch) + lean * FUN_0000bc34(pitch);
    out->roll = FUN_0000c6dc(side, top);
}

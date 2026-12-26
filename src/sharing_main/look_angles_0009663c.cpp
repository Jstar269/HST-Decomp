/* HSTMATCH module=hstp_trans_main.prx start=0x0009663c end=0x00096780 symbol=FUN_0009663c lang=c++ */
/* Clone of src/eboot/look_angles_00094690.cpp (hstclone.py tag r28b): addresses substituted; exact match verified; names and types await human review. */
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
float FUN_0000bc4c(float angle); /* cosf */
float FUN_0000bf4c(float angle); /* sinf */
float FUN_0000c6f4(float y, float x); /* atan2f */
}
extern "C" void FUN_0009663c(Camera *self, Angles *out, const Vec4 *forward, const Vec4 *up)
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
    yaw = FUN_0000c6f4(fx, fz);
    out->yaw = yaw;
    float turned_x = fx * FUN_0000bc4c(yaw) - fz * FUN_0000bf4c(yaw);
    depth = fx * FUN_0000bf4c(yaw) + fz * FUN_0000bc4c(yaw);
    heading = out->yaw;
    side = ux * FUN_0000bc4c(heading) - uz * FUN_0000bf4c(heading);
    lean = ux * FUN_0000bf4c(heading) + uz * FUN_0000bc4c(heading);
    pitch = FUN_0000c6f4(fy, depth);
    out->pitch = pitch;
    top = uy * FUN_0000bc4c(pitch) - lean * FUN_0000bf4c(pitch);
    float turned_z = uy * FUN_0000bf4c(pitch) + lean * FUN_0000bc4c(pitch);
    out->roll = FUN_0000c6f4(side, top);
}

/* HSTMATCH module=hstp_trans_main.prx start=0x0001cff8 end=0x0001d1e0 symbol=FUN_0001cff8 lang=c++ */
/* Clone of src/eboot/quat_from_matrix_0001d3ac.cpp: addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s5, Claude Opus 5.6; started from the near-miss wip of lanes fm11 and agy1224s5); exact match verified; names and types await human review. */
/* Turns the rotation part of a matrix into a quaternion, by its trace or by the largest diagonal element. */
extern "C" float sqrtf(float);
struct Quat {
    float x, y, z, w;
};
struct Matrix {
    float m[4][4];
};
extern "C" void FUN_0001cff8(Quat *out, const Matrix *matrix)
{
    float y, x, z, w;
    float m00, m22, sum, m11;
    m11 = matrix->m[1][1];
    m00 = matrix->m[0][0];
    m22 = matrix->m[2][2];
    sum = m00 + m11;
        float trace = m22 + sum;
    if (trace >= 0.0f) {
        float root = sqrtf(trace + 1.0f);
        w = root * 0.5f;
        float scale = 0.5f / root;
        x = scale * (matrix->m[2][1] - matrix->m[1][2]);
        y = scale * (matrix->m[0][2] - matrix->m[2][0]);
        z = scale * (matrix->m[1][0] - matrix->m[0][1]);
    } else {
        float largest;
        const float *last = &matrix->m[2][2];
        if (m00 > m11)
            largest = m00;
        else
            largest = m11;
        largest = largest > *last ? largest : *last;
        if (largest == m00) {
            float root = sqrtf(m00 - (m11 + m22) + 1.0f);
            x = root * 0.5f;
            float scale = 0.5f / root;
            y = scale * (matrix->m[0][1] + matrix->m[1][0]);
            z = scale * (matrix->m[2][0] + matrix->m[0][2]);
            w = scale * (matrix->m[2][1] - matrix->m[1][2]);
        } else if (largest == m11) {
            float root = sqrtf(m11 - (m22 + m00) + 1.0f);
            y = root * 0.5f;
            float scale = 0.5f / root;
            z = scale * (matrix->m[1][2] + matrix->m[2][1]);
            x = scale * (matrix->m[0][1] + matrix->m[1][0]);
            w = scale * (matrix->m[0][2] - matrix->m[2][0]);
        } else {
            float root = sqrtf(m22 - sum + 1.0f);
            z = root * 0.5f;
            float scale = 0.5f / root;
            x = scale * (matrix->m[2][0] + matrix->m[0][2]);
            y = scale * (matrix->m[1][2] + matrix->m[2][1]);
            w = scale * (matrix->m[1][0] - matrix->m[0][1]);
        }
    }
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

/* boblibs math contract (rev 1) — C-side contract test for the GLM adapter.
   Proves the header is usable from C99 and the conventions hold. */
#include "../../boblibs_math.h"
#include <math.h>
#include <stdio.h>

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)
static int feq(float a, float b) { return fabsf(a - b) < 1e-5f; }
static int v3eq(bl_vec3 v, float x, float y, float z) { return feq(v.x, x) && feq(v.y, y) && feq(v.z, z); }

int main(void) {
    bl_vec3 a = {1, 2, 3}, b = {4, 5, 6}, r;
    bl_vec3_add(&r, a, b);            CHECK(v3eq(r, 5, 7, 9));
    bl_vec3_add(&a, a, a);            CHECK(v3eq(a, 2, 4, 6));       /* aliasing */
    CHECK(feq(bl_vec3_dot((bl_vec3){1,0,0}, (bl_vec3){0,1,0}), 0));
    bl_vec3_cross(&r, (bl_vec3){1,0,0}, (bl_vec3){0,1,0}); CHECK(v3eq(r, 0, 0, 1));
    bl_vec3_normalize(&r, (bl_vec3){0,0,0}); CHECK(v3eq(r, 0, 0, 0)); /* zero guard */
    bl_vec3_normalize(&r, (bl_vec3){0,3,0}); CHECK(v3eq(r, 0, 1, 0));

    bl_mat4 I, T, S, M, inv;
    bl_mat4_identity(&I);
    bl_vec4 v = {1, 2, 3, 1}, w;
    bl_mat4_mul_vec4(&w, I, v);       CHECK(feq(w.x,1) && feq(w.y,2) && feq(w.z,3) && feq(w.w,1));
    bl_mat4_translation(&T, (bl_vec3){10, 0, 0});
    bl_mat4_scaling(&S, (bl_vec3){2, 2, 2});
    bl_mat4_mul(&M, T, S);            /* scale first, then translate */
    bl_mat4_mul_vec4(&w, M, v);       CHECK(feq(w.x,12) && feq(w.y,4) && feq(w.z,6));
    CHECK(bl_mat4_inverse(&inv, M) == 0);
    bl_mat4_mul(&M, M, inv);
    bl_mat4_mul_vec4(&w, M, v);       CHECK(feq(w.x,1) && feq(w.y,2) && feq(w.z,3));
    bl_mat4_scaling(&S, (bl_vec3){0, 1, 1});
    CHECK(bl_mat4_inverse(&inv, S) != 0);                            /* singular */

    bl_mat4 P;
    bl_mat4_perspective(&P, 1.0f, 1.0f, 1.0f, 10.0f);
    bl_vec4 ndc;
    bl_mat4_mul_vec4(&ndc, P, (bl_vec4){0, 0, -1, 1});
    CHECK(feq(ndc.z / ndc.w, -1.0f));                                /* near -> -1 */
    bl_mat4_mul_vec4(&ndc, P, (bl_vec4){0, 0, -10, 1});
    CHECK(feq(ndc.z / ndc.w, 1.0f));                                 /* far -> +1 */

    bl_mat4 L;
    bl_mat4_look_at(&L, (bl_vec3){0,0,0}, (bl_vec3){0,0,-1}, (bl_vec3){0,1,0});
    bl_mat4_mul_vec4(&w, L, v);       CHECK(feq(w.x,1) && feq(w.y,2) && feq(w.z,3));

    const float half_pi = 1.5707963f;
    bl_quat q;
    bl_quat_from_axis_angle(&q, (bl_vec3){0, 0, 1}, half_pi);
    bl_vec3 rv;
    bl_quat_rotate_vec3(&rv, q, (bl_vec3){1, 0, 0});
    CHECK(v3eq(rv, 0, 1, 0));                                        /* RH rotation */
    bl_mat4 R1, R2;
    bl_mat4_from_quat(&R1, q);
    bl_mat4_rotation_axis(&R2, (bl_vec3){0, 0, 1}, half_pi);
    int same = 1; for (int i = 0; i < 16; i++) same = same && feq(R1.m[i], R2.m[i]);
    CHECK(same);
    bl_quat id, mid;
    bl_quat_identity(&id);
    bl_quat_slerp(&mid, id, q, 0.5f);
    bl_quat_rotate_vec3(&rv, mid, (bl_vec3){1, 0, 0});
    CHECK(v3eq(rv, 0.7071068f, 0.7071068f, 0));                       /* 45 degrees */

    if (failures == 0) printf("math contract: ALL PASS\n");
    return failures ? 1 : 0;
}

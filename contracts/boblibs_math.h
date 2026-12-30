/***********************************************************************
*
* boblibs — S2 contract: math (slot: math), revision 1.
*
* Status: rev 1 — first provider adapter (GLM) compiled and
* contract-tested Dec 30, 2026 (see adapters/glm/).
* Revision note (Dec 30, 2026, pre-freeze draft fix): output
* parameters are POINTERS to caller-provided storage. The original
* draft declared outputs as by-value structs, which a C function
* cannot write through; the first adapter compile caught it, which
* is what the draft gate is for. Inputs stay by value.
*
* Conventions (contract-level; adapters convert where a provider
* disagrees):
*   - Column-major matrices, column vectors: v' = M * v.
*   - Right-handed coordinate system; rotations are counter-clockwise
*     about the axis by the right-hand rule; angles in radians.
*   - Quaternions stored as (x, y, z, w), w the scalar part.
*   - Perspective projection produces OpenGL-style clip space
*     (NDC z in [-1, 1]).
*   - No allocation: every function writes through an output
*     pointer into caller-provided storage; outputs may alias
*     inputs unless noted.
*   - No hidden state, no globals: the contract is pure functions.
*
***********************************************************************/

#ifndef BOBLIBS_MATH_H
#define BOBLIBS_MATH_H

#include <stdint.h>

#define BOBLIBS_MATH_REVISION 1

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { float x, y; }          bl_vec2;
typedef struct { float x, y, z; }       bl_vec3;
typedef struct { float x, y, z, w; }    bl_vec4;
typedef struct { float x, y, z, w; }    bl_quat;   /* (x,y,z) vector part, w scalar */
typedef struct { float m[16]; }         bl_mat4;   /* column-major: m[col*4 + row] */

/* --- vec3 ---------------------------------------------------------- */
void  bl_vec3_add(bl_vec3* out, const bl_vec3 a, const bl_vec3 b);
void  bl_vec3_sub(bl_vec3* out, const bl_vec3 a, const bl_vec3 b);
void  bl_vec3_scale(bl_vec3* out, const bl_vec3 a, float s);
float bl_vec3_dot(const bl_vec3 a, const bl_vec3 b);
void  bl_vec3_cross(bl_vec3* out, const bl_vec3 a, const bl_vec3 b);
float bl_vec3_length(const bl_vec3 a);
/* Zero-length input yields the zero vector (never NaN). */
void  bl_vec3_normalize(bl_vec3* out, const bl_vec3 a);
void  bl_vec3_lerp(bl_vec3* out, const bl_vec3 a, const bl_vec3 b, float t);

/* --- vec2 / vec4 ---------------------------------------------------- */
void  bl_vec2_add(bl_vec2* out, const bl_vec2 a, const bl_vec2 b);
void  bl_vec2_sub(bl_vec2* out, const bl_vec2 a, const bl_vec2 b);
float bl_vec2_dot(const bl_vec2 a, const bl_vec2 b);
void  bl_vec4_add(bl_vec4* out, const bl_vec4 a, const bl_vec4 b);
void  bl_vec4_scale(bl_vec4* out, const bl_vec4 a, float s);
float bl_vec4_dot(const bl_vec4 a, const bl_vec4 b);

/* --- mat4 ------------------------------------------------------------ */
void bl_mat4_identity(bl_mat4* out);
void bl_mat4_mul(bl_mat4* out, const bl_mat4 a, const bl_mat4 b); /* out = a * b */
void bl_mat4_mul_vec4(bl_vec4* out, const bl_mat4 m, const bl_vec4 v);
void bl_mat4_translation(bl_mat4* out, const bl_vec3 v);
void bl_mat4_scaling(bl_mat4* out, const bl_vec3 v);
void bl_mat4_rotation_axis(bl_mat4* out, const bl_vec3 axis, float radians);
void bl_mat4_from_quat(bl_mat4* out, const bl_quat q);
/* Returns 0 on success, non-zero if the matrix is singular. */
int  bl_mat4_inverse(bl_mat4* out, const bl_mat4 m);
void bl_mat4_transpose(bl_mat4* out, const bl_mat4 m);
/* fovy in radians; z_near < z_far, both positive. */
void bl_mat4_perspective(bl_mat4* out, float fovy, float aspect, float z_near, float z_far);
void bl_mat4_ortho(bl_mat4* out, float left, float right, float bottom, float top, float z_near, float z_far);
void bl_mat4_look_at(bl_mat4* out, const bl_vec3 eye, const bl_vec3 center, const bl_vec3 up);

/* --- quat ------------------------------------------------------------ */
void  bl_quat_identity(bl_quat* out);
void  bl_quat_from_axis_angle(bl_quat* out, const bl_vec3 axis, float radians);
void  bl_quat_mul(bl_quat* out, const bl_quat a, const bl_quat b); /* out = a * b (apply b, then a) */
void  bl_quat_normalize(bl_quat* out, const bl_quat q);
void  bl_quat_rotate_vec3(bl_vec3* out, const bl_quat q, const bl_vec3 v);
/* Shortest-path interpolation; t in [0,1]. */
void  bl_quat_slerp(bl_quat* out, const bl_quat a, const bl_quat b, float t);

#ifdef __cplusplus
}
#endif

#endif /* BOBLIBS_MATH_H */

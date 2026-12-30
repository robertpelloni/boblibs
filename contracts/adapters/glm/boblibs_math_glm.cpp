/***********************************************************************
* boblibs — S2 math contract (rev 1), GLM provider adapter.
*
* Implements contracts/boblibs_math.h over GLM (g-truc/glm, pinned in
* bobmath at libs/glm 6f14f479). Conventions match the contract:
* GLM is column-major, right-handed, and (without
* GLM_FORCE_DEPTH_ZERO_TO_ONE) produces OpenGL-style clip space with
* NDC z in [-1, 1]. Layouts: bl_vec2/3/4 and bl_mat4 are layout-equal
* to their glm counterparts and convert by memcpy; bl_quat stores
* (x, y, z, w) while glm::quat's API is w-first, so quaternions
* convert field by field, never by memcpy.
***********************************************************************/
#include "../../boblibs_math.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <cstring>

namespace {
glm::vec3 V3(const bl_vec3& v) { return {v.x, v.y, v.z}; }
glm::quat Q(const bl_quat& q) { return {q.w, q.x, q.y, q.z}; }
void put(bl_vec3* o, const glm::vec3& v) { o->x = v.x; o->y = v.y; o->z = v.z; }
void put(bl_quat* o, const glm::quat& q) { o->x = q.x; o->y = q.y; o->z = q.z; o->w = q.w; }
glm::mat4 M4(const bl_mat4& m) { glm::mat4 r; std::memcpy(&r, m.m, sizeof(m.m)); return r; }
void put(bl_mat4* o, const glm::mat4& m) { std::memcpy(o->m, &m, sizeof(o->m)); }
}

extern "C" {

void bl_vec3_add(bl_vec3* out, const bl_vec3 a, const bl_vec3 b) { put(out, V3(a) + V3(b)); }
void bl_vec3_sub(bl_vec3* out, const bl_vec3 a, const bl_vec3 b) { put(out, V3(a) - V3(b)); }
void bl_vec3_scale(bl_vec3* out, const bl_vec3 a, float s) { put(out, V3(a) * s); }
float bl_vec3_dot(const bl_vec3 a, const bl_vec3 b) { return glm::dot(V3(a), V3(b)); }
void bl_vec3_cross(bl_vec3* out, const bl_vec3 a, const bl_vec3 b) { put(out, glm::cross(V3(a), V3(b))); }
float bl_vec3_length(const bl_vec3 a) { return glm::length(V3(a)); }
void bl_vec3_normalize(bl_vec3* out, const bl_vec3 a) {
    const glm::vec3 v = V3(a);
    put(out, v == glm::vec3(0.0f) ? glm::vec3(0.0f) : glm::normalize(v));
}
void bl_vec3_lerp(bl_vec3* out, const bl_vec3 a, const bl_vec3 b, float t) { put(out, glm::mix(V3(a), V3(b), t)); }

void bl_vec2_add(bl_vec2* out, const bl_vec2 a, const bl_vec2 b) { out->x = a.x + b.x; out->y = a.y + b.y; }
void bl_vec2_sub(bl_vec2* out, const bl_vec2 a, const bl_vec2 b) { out->x = a.x - b.x; out->y = a.y - b.y; }
float bl_vec2_dot(const bl_vec2 a, const bl_vec2 b) { return a.x * b.x + a.y * b.y; }
void bl_vec4_add(bl_vec4* out, const bl_vec4 a, const bl_vec4 b) { out->x = a.x + b.x; out->y = a.y + b.y; out->z = a.z + b.z; out->w = a.w + b.w; }
void bl_vec4_scale(bl_vec4* out, const bl_vec4 a, float s) { out->x = a.x * s; out->y = a.y * s; out->z = a.z * s; out->w = a.w * s; }
float bl_vec4_dot(const bl_vec4 a, const bl_vec4 b) { return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w; }

void bl_mat4_identity(bl_mat4* out) { put(out, glm::mat4(1.0f)); }
void bl_mat4_mul(bl_mat4* out, const bl_mat4 a, const bl_mat4 b) { put(out, M4(a) * M4(b)); }
void bl_mat4_mul_vec4(bl_vec4* out, const bl_mat4 m, const bl_vec4 v) {
    const glm::vec4 r = M4(m) * glm::vec4(v.x, v.y, v.z, v.w);
    out->x = r.x; out->y = r.y; out->z = r.z; out->w = r.w;
}
void bl_mat4_translation(bl_mat4* out, const bl_vec3 v) { put(out, glm::translate(glm::mat4(1.0f), V3(v))); }
void bl_mat4_scaling(bl_mat4* out, const bl_vec3 v) { put(out, glm::scale(glm::mat4(1.0f), V3(v))); }
void bl_mat4_rotation_axis(bl_mat4* out, const bl_vec3 axis, float radians) { put(out, glm::rotate(glm::mat4(1.0f), radians, V3(axis))); }
void bl_mat4_from_quat(bl_mat4* out, const bl_quat q) { put(out, glm::mat4_cast(Q(q))); }
int bl_mat4_inverse(bl_mat4* out, const bl_mat4 m) {
    const glm::mat4 g = M4(m);
    if (glm::determinant(g) == 0.0f) return 1;
    put(out, glm::inverse(g));
    return 0;
}
void bl_mat4_transpose(bl_mat4* out, const bl_mat4 m) { put(out, glm::transpose(M4(m))); }
void bl_mat4_perspective(bl_mat4* out, float fovy, float aspect, float z_near, float z_far) { put(out, glm::perspective(fovy, aspect, z_near, z_far)); }
void bl_mat4_ortho(bl_mat4* out, float l, float r, float b, float t, float zn, float zf) { put(out, glm::ortho(l, r, b, t, zn, zf)); }
void bl_mat4_look_at(bl_mat4* out, const bl_vec3 eye, const bl_vec3 center, const bl_vec3 up) { put(out, glm::lookAt(V3(eye), V3(center), V3(up))); }

void bl_quat_identity(bl_quat* out) { put(out, glm::quat(1.0f, 0.0f, 0.0f, 0.0f)); }
void bl_quat_from_axis_angle(bl_quat* out, const bl_vec3 axis, float radians) { put(out, glm::angleAxis(radians, V3(axis))); }
void bl_quat_mul(bl_quat* out, const bl_quat a, const bl_quat b) { put(out, Q(a) * Q(b)); }
void bl_quat_normalize(bl_quat* out, const bl_quat q) { put(out, glm::normalize(Q(q))); }
void bl_quat_rotate_vec3(bl_vec3* out, const bl_quat q, const bl_vec3 v) { put(out, Q(q) * V3(v)); }
void bl_quat_slerp(bl_quat* out, const bl_quat a, const bl_quat b, float t) { put(out, glm::slerp(Q(a), Q(b), t)); }

} /* extern "C" */

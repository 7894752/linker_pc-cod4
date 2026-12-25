#ifndef COM_MATH_H
#define COM_MATH_H

typedef float vec_t;
typedef vec_t vec3_t[3];

static inline void Vec3Set(vec3_t v, float x, float y, float z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void Vec3Clear(vec3_t v)
{
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
}

static inline void Vec3Add(const vec3_t a, const vec3_t b, vec3_t out)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

static inline void Vec3Scale(const vec3_t v, float scale, vec3_t out)
{
    out[0] = v[0] * scale;
    out[1] = v[1] * scale;
    out[2] = v[2] * scale;
}

#endif

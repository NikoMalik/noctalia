#pragma once

#define NOCTALIA_PIXEL_STYLE_GLSL R"(
uniform float u_pixel;

vec3 pixel_box_sdf(vec2 q) {
    if (q.x > 0.0 && q.y > 0.0) {
        float l = length(q);
        return vec3(l, q / l);
    }
    if (q.x > q.y) {
        return vec3(q.x, 1.0, 0.0);
    }
    return vec3(q.y, 0.0, 1.0);
}

vec3 pixel_corner_sdf(vec2 q, float radius, float px) {
    vec3 box = pixel_box_sdf(q);
    float steps = floor(radius / px + 0.5);
    vec2 c = -q;
    if (steps < 1.0 || c.x >= steps * px || c.y >= steps * px) {
        return box;
    }
    vec3 stairs = vec3(1e5, 0.0, 0.0);
    for (int i = 0; i <= 64; i++) {
        if (float(i) > steps) {
            break;
        }
        vec3 s = pixel_box_sdf(vec2(float(i), steps - float(i)) * px - c);
        if (s.x < stairs.x) {
            stairs = s;
        }
    }
    return box.x > stairs.x ? box : stairs;
}

vec3 pixel_flare_sdf(float uf, float va, float rad, float px) {
    vec2 p = vec2(uf, va);
    vec3 best = pixel_box_sdf(-p);
    best.yz = -best.yz;
    float steps = floor(rad / px + 0.5);
    for (int i = 1; i <= 64; i++) {
        if (float(i) >= steps) {
            break;
        }
        vec2 half_box = 0.5 * vec2(float(i), steps - float(i)) * px;
        vec2 rel = p - vec2(-half_box.x, half_box.y);
        vec2 s = vec2(rel.x < 0.0 ? -1.0 : 1.0, rel.y < 0.0 ? -1.0 : 1.0);
        vec3 b = pixel_box_sdf(abs(rel) - half_box);
        if (b.x < best.x) {
            best = vec3(b.x, s * b.yz);
        }
    }
    return best;
}

float pixel_shadow_level(float coverage) {
    return 0.5 * (step(0.15, coverage) + step(0.5, coverage));
}
)"

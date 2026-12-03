#pragma once
#include "ray.hpp"
#include "camera3D.hpp"
#include "geometry/Object.hpp"
#include <vector>


vec3 calculate_pixel_cords (const camera3D& camera, const float pixel_x, const float pixel_y);

ray cast_ray (const camera3D& camera, const float x, const float y);

vec3 trace_ray (const std::vector <Object*>& scene, const vec3& env_color, ray& current_ray, const int max_bounces, std::mt19937& gen, std::uniform_real_distribution <float>& dist);

vec3 path_trace_pixel (const camera3D &camera, const float x, const float y, const std::vector <Object*> &scene, const int max_bounces,
                       std::mt19937 &gen, std::uniform_real_distribution <float> &dist);

void init (const camera3D& camera);

void exit ();

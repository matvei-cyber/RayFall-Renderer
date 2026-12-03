#include "geometry/Plane.hpp"
#include "emitter.hpp"
#include "material/Diffuse.hpp"
#include "material/Glossy.hpp"
#include "math/color/sRGB/sRGB.hpp"
#include "math/random.hpp"
#include "raylib.h"
#include "funcs.hpp"
#include "xml/parser.hpp"
#include <iostream>

void render_frame (const int max_samples, const camera3D& camera, const std::vector <Object*>& scene, const int max_bounces, std::mt19937 &gen, std::uniform_real_distribution <float>& dist, std::vector <vec3>& accum_buffer)
{
    vec2 camera_size = camera.get_size ();

    //for (int samples_done = 0; samples_done < max_samples; samples_done++)
    //{
    //    for (int y = 0; y < camera_size.y; y++)
    //    {
    //        for (int x = 0; x < camera_size.x; x++)
    //        {
    //            main_path_tracing (camera, x, y, scene, max_bounces, gen, dist, accum_buffer);
    //        }
    //    }
    //}

    for (int y = 0; y < camera_size.y; y++)
    {
        for (int x = 0; x < camera_size.x; x++)
        {
            vec3 pixel_color = {};

            for (int samples_done = 0; samples_done < max_samples; samples_done++)
            {
                pixel_color.add_rw (path_trace_pixel (camera, x, y, scene, max_bounces, gen, dist));
            }

            pixel_color.div_rw (max_samples);
            accum_buffer [static_cast <std::vector <vec3>::size_type> ((y * camera_size.x) + x)] = pixel_color;
        }
    }
}

int main ()
{
    std::vector <Object*> scene = parse_scene_from_xml ();
    camera3D camera = parse_camera_from_xml ();

    vec2 camera_size = camera.get_size ();
    int pixel_count = camera_size.x * camera_size.y;

    std::mt19937 gen (0);
    std::uniform_real_distribution <float> dist (-1.0f, 1.0f);

    int max_bounces = 4;
    int max_samples = 1;

    std::vector <Color> pixels (static_cast <std::vector <Color>::size_type> (pixel_count), Color {0, 0, 0, 255});
    Image img = GenImageColor (camera_size.x, camera_size.y, BLACK);
    init (camera);
    Texture2D texture = LoadTextureFromImage (img);
    UnloadImage (img);
    std::vector <vec3> accum_buffer (static_cast <std::vector <vec3>::size_type> (pixel_count), vec3 {});

    render_frame (max_samples, camera, scene, max_bounces, gen, dist, accum_buffer);

    for (int y = 0; y < camera_size.y; y++)
    {
        for (int x = 0; x < camera_size.x; x++)
        {
            clamp_color (accum_buffer [static_cast <std::vector <vec3>::size_type> ((y * camera_size.x) + x)], 0.0f, 1.0f);
            convert_linear_RGB_to_sRGB (accum_buffer [static_cast <std::vector <vec3>::size_type> ((y * camera_size.x) + x)]);

            pixels [static_cast <std::vector <Color>::size_type> ((y * camera_size.x) + x)] = Color
            {
                static_cast <unsigned char> (accum_buffer [static_cast <std::vector <vec3>::size_type> ((y * camera_size.x) + x)].x * 255),
                static_cast <unsigned char> (accum_buffer [static_cast <std::vector <vec3>::size_type> ((y * camera_size.x) + x)].y * 255),
                static_cast <unsigned char> (accum_buffer [static_cast <std::vector <vec3>::size_type> ((y * camera_size.x) + x)].z * 255),
                255
            };
        }
    }

    UpdateTexture (texture, pixels.data ());

    while (!WindowShouldClose ())
    {
        BeginDrawing ();
            ClearBackground (BLACK);
            DrawTexture (texture, 0, 0, Color {255, 255, 255, 255});
        EndDrawing ();
    }

    UnloadTexture (texture);
    exit ();
    return 0;
}

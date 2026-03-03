#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include <iostream>
#include <memory>
#include <thread>
#include <vector>

#include "src/camera.hpp"
#include "src/color.hpp"
#include "src/hittable_list.hpp"
#include "src/material.hpp"
#include "src/raytracer.hpp"
#include "src/sphere.hpp"
#include "src/utils.hpp"

// Create random scene
HittableList random_scene() {
  HittableList world;

  auto ground_material = std::make_shared<Lambertian>(Color(0.5, 0.5, 0.5));
  world.add(
      std::make_shared<Sphere>(Point3(0, -1000, 0), 1000, ground_material));

  for (int a = -11; a < 11; a++) {
    for (int b = -11; b < 11; b++) {
      auto choose_mat = random_double();
      Point3 center(a + 0.9 * random_double(), 0.2, b + 0.9 * random_double());

      if ((center - Point3(4, 0.2, 0)).length() > 0.9) {
        std::shared_ptr<Material> sphere_material;

        if (choose_mat < 0.8) {
          // diffuse
          auto albedo = random_vec3() * random_vec3();
          sphere_material = std::make_shared<Lambertian>(albedo);
          world.add(std::make_shared<Sphere>(center, 0.2, sphere_material));
        } else if (choose_mat < 0.95) {
          // metal
          auto albedo = random_vec3(0.5, 1);
          auto fuzz = random_double(0, 0.5);
          sphere_material = std::make_shared<Metal>(albedo, fuzz);
          world.add(std::make_shared<Sphere>(center, 0.2, sphere_material));
        } else {
          // glass
          sphere_material = std::make_shared<Dielectric>(1.5);
          world.add(std::make_shared<Sphere>(center, 0.2, sphere_material));
        }
      }
    }
  }

  auto material1 = std::make_shared<Dielectric>(1.5);
  world.add(std::make_shared<Sphere>(Point3(0, 1, 0), 1.0, material1));

  auto material2 = std::make_shared<Lambertian>(Color(0.4, 0.2, 0.1));
  world.add(std::make_shared<Sphere>(Point3(-4, 1, 0), 1.0, material2));

  auto material3 = std::make_shared<Metal>(Color(0.7, 0.6, 0.5), 0.0);
  world.add(std::make_shared<Sphere>(Point3(4, 1, 0), 1.0, material3));

  return world;
}

// Render a chunk of scanlines
void render_chunk(int start_j, int end_j, int image_width, int image_height,
                  int samples_per_pixel, int max_depth, const Camera& cam,
                  const HittableList& world, std::vector<Color>& pixels) {
  for (int j = start_j; j < end_j; ++j) {
    for (int i = 0; i < image_width; ++i) {
      Color pixel_color(0, 0, 0);
      for (int s = 0; s < samples_per_pixel; ++s) {
        auto u = (i + random_double()) / (image_width - 1);
        auto v = (j + random_double()) / (image_height - 1);
        Ray r = cam.get_ray(u, v);
        pixel_color += ray_color(r, world, max_depth);
      }
      pixels[j * image_width + i] = pixel_color;
    }
  }
}

int main() {
  // Image settings
  const auto aspect_ratio = 3.0 / 2.0;
  const int image_width = 1200;
  const int image_height = static_cast<int>(image_width / aspect_ratio);
  const int samples_per_pixel = 100;
  const int max_depth = 50;

  // World
  auto world = random_scene();

  // Camera
  Point3 lookfrom(13, 2, 3);
  Point3 lookat(0, 0, 0);
  Vec3 vup(0, 1, 0);
  auto dist_to_focus = 10.0;
  auto aperture = 0.1;

  Camera cam(lookfrom, lookat, vup, 20, aspect_ratio, aperture, dist_to_focus);

  // Render
  std::cout << "Rendering " << image_width << "x" << image_height
            << " image with " << samples_per_pixel << " samples per pixel...\n";

  std::vector<Color> pixels(image_width * image_height);

  // Multi-threaded rendering
  unsigned int num_threads = std::thread::hardware_concurrency();
  if (num_threads == 0) num_threads = 4;
  std::vector<std::thread> threads;

  int chunk_size = image_height / num_threads;
  for (unsigned int t = 0; t < num_threads; ++t) {
    int start_j = t * chunk_size;
    int end_j = (t == num_threads - 1) ? image_height : (t + 1) * chunk_size;
    threads.emplace_back(render_chunk, start_j, end_j, image_width,
                         image_height, samples_per_pixel, max_depth,
                         std::cref(cam), std::cref(world), std::ref(pixels));
  }

  for (auto& thread : threads) {
    thread.join();
  }

  std::cout << "Rendering complete. Writing image...\n";

  // Convert to RGB bytes for PNG output
  std::vector<unsigned char> image_data(image_width * image_height * 3);
  for (int j = image_height - 1; j >= 0; --j) {
    for (int i = 0; i < image_width; ++i) {
      Color pixel_color = pixels[j * image_width + i];

      // Apply gamma correction and convert to [0, 255]
      auto scale = 1.0 / samples_per_pixel;
      auto r = std::sqrt(scale * pixel_color.x());
      auto g = std::sqrt(scale * pixel_color.y());
      auto b = std::sqrt(scale * pixel_color.z());

      int idx = ((image_height - 1 - j) * image_width + i) * 3;
      image_data[idx + 0] =
          static_cast<unsigned char>(256 * clamp(r, 0.0, 0.999));
      image_data[idx + 1] =
          static_cast<unsigned char>(256 * clamp(g, 0.0, 0.999));
      image_data[idx + 2] =
          static_cast<unsigned char>(256 * clamp(b, 0.0, 0.999));
    }
  }

  // Write PNG file
  const char* filename = "output.png";
  if (stbi_write_png(filename, image_width, image_height, 3, image_data.data(),
                     image_width * 3)) {
    std::cout << "Image saved to " << filename << "\n";
  } else {
    std::cerr << "Error: Failed to write image file.\n";
    return 1;
  }

  std::cout << "Done.\n";
  return 0;
}

#ifndef CPU_H
#define CPU_H

#include "HitList.h"
#include "Image.h"
#include "Metal.h"
#include "Sphere.h"
#include "Vector.h"
#include "Camera.h"
#include "Ray.h"
#include <algorithm>
#include <iostream>
#include <math.h>
#include "Hittable.h"
#include "Light.h"
#include "Wall.h"
#include <float.h>
#include <memory>
#include "Mate.h"
#include "Scene.h"
Vector ray_color(const Ray& r, HitList& list, std::vector<Light>& light_list, int depth) {
    if (depth <= 0){
        return Vector(0,0,0);
    }
    float t;
    const Hittable* result = list.SendRay(r, t);
    if(!(result)){
        Vector unit_direction = unit_vector(r.getDirection());
        auto a = 0.5*(-unit_direction.getY() + 1.0);
        return (1.0-a) * Vector(1.0, 1.0, 1.0) + a * Vector(0.1, 0.1, 1.0);
    }
    
    auto material = (result->getMaterial());
    if(result->isEmissive()){
        return Vector(1,1,1);
    }

    Vector intersec = r.getOrigin() + t * r.getDirection();
    auto normal = result->getNormal(intersec);
    if (dot(r.getDirection(), normal) > 0 ) {normal = -normal;}
    auto color = material->environment();

    for(const auto& light : light_list){
        auto to_light = light.randomPoint(intersec) - intersec;
        Ray shadow = Ray(intersec, to_light);
        if(dot(normal, unit_vector(to_light)) <=0) {continue;}
        float shadow_t = 0;
        auto block = list.SendRay(shadow, shadow_t);
        if(block && !block->isEmissive()){
            continue;
        }
        color += light.getColor() * light.getIntensity() * material->shading(shadow.getDirection(), normal, -r.getDirection());
    }
    Ray scattered;
    if (material->scatter(r, normal, intersec, scattered)){
        color +=  material->color * ray_color(scattered, list, light_list, depth -1);
    }

    return color;
}

void gen_image(Image& img, Scene& scene, int samples){

    int width = img.getWidth();
    int height = img.getHeight();

    auto list = scene.list;
    auto light_list = scene.getLights();
    Camera Cam = scene.Cam;
    int samples_per_pixel = samples;

    #pragma omp parallel for schedule(dynamic, 4)
    for (int  j = 0 ; j < height ; j++){
        for (int i = 0; i < width; i++){
            auto pixel_color = Vector(0,0,0);
            for (int sample = 0; sample < samples_per_pixel; sample++) {
                auto offset = Vector(random_float() - 0.5, random_float() - 0.5, 0);
                auto pixel_sample = Cam.pixel0()
                                    + ((i + offset.getX()) * Cam.deltaU())
                                    + ((j + offset.getY()) * Cam.deltaV());
                Ray r = Ray(Cam.pos , pixel_sample - Cam.pos);
                pixel_color += ray_color(r, list, light_list, 3);
                            }
            write_color(pixel_color * (1.0/ samples_per_pixel),img, i, j);
        }
    }
}
#endif

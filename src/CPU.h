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
    //Ray shadow = Ray(intersec, light.getPos() - intersec);
    auto final = material->environment();
    for(const auto& light : light_list){
        Ray shadow = Ray(intersec, light.randomPoint(intersec) - intersec);
        final += light.getColor() * light.getIntensity() * material->shading(shadow.getDirection(), normal, -r.getDirection());
        float shadow_t = 0;
        auto block = list.SendRay(shadow, shadow_t);
        if(block && !block->isEmissive()){
                final *= 0.2;
        }
    }
    Ray scattered;
    if (material->scatter(r, normal, intersec, scattered)){
        final += ray_color(scattered, list, light_list, depth -1);
    }
    return final;
}

void gen_image(Image& img, const Camera& Cam, int samples){

    int width = img.getWidth();
    int height = img.getHeight();

    std::vector<Light> light_list;
    Light light1 = Light(Vector(8,5,-18), 1, Vector(1,1,1), 100);
    Light light2 = Light(Vector(-15,4,-8), 2 , Vector(1,1,1), 100);
    light_list.push_back(light1);
    light_list.push_back(light2);

    HitList list = HitList();
    Vector p1 = Vector(0,-1,0);
    int a = std::numeric_limits<int>::max();
    auto mate1 = std::make_shared<Mate>(0.1,Vector(1,1,1), 0.05, 8, Vector(0.8,0.5,0));

    auto cera = std::make_shared<Mate>(0.1, Vector(1, 1, 1), 0.6,96, Vector(0,0,1));
    auto metal1 = std::make_shared<Metal>(2,Vector(0.5,0.5,0.5));
    auto mate2 = std::make_shared<Mate>(0.1,Vector(1,1,1), 0.1, 12, Vector(0.5,1,0.5));
    auto metal2 = std::make_shared<Metal>(4,Vector(0.2,0.2,0.6));


    auto ground = std::make_shared<Wall>(a, a, p1, "floor", mate1.get());
    auto ground_center = ground->getCenter();
    auto sphere1 = std::make_shared<Sphere>(Vector(5, ground_center.getY(), -10), 1, cera.get());
    auto sphere2 = std::make_shared<Sphere>(Vector(-10, ground_center.getY(), -20), 4, metal1.get());
    auto sphere3 = std::make_shared<Sphere>(Vector(-3, ground_center.getY(), -8), 1, mate2.get());
    auto wall1 =  std::make_shared<Wall>(20,15,Vector(5,ground_center.getY() + 10,-15),"front",cera.get());
    auto wall2 = std::make_shared<Wall>(10,50,Vector(20,ground_center.getY() + 5,-20),"side",metal1.get());

    list.Add(ground);
    list.Add(sphere1);
    list.Add(sphere2);
    list.Add(light1.form);
    list.Add(sphere3);
    list.Add(wall1);
    list.Add(light2.form);
    list.Add(wall2);
    int samples_per_pixel = samples;
    #pragma omp parallel for schedule(dynamic, 4)
    for (int  j = 0 ; j < height ; j++){
        for (int i = 0; i < width; i++){
            auto pixel_center = Cam.pixel0() + (i * Cam.deltaU()) + (j * Cam.deltaV());
            auto ray_direction = pixel_center - Cam.pos;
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

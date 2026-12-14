#ifndef LIGHT_H
#define LIGHT_H

#include "Mate.h"
#include "Wall.h"
#include "Sphere.h"
#include "Vector.h"
#include "Hittable.h"
#include <memory>
#include <iostream>
#include <random>
#include <string>


class Light{
    public:
    Vector pos;
    std::shared_ptr<Hittable> form;
    Vector color;
    float intensity;
    inline static int num_lights = 0;
        int number;
    Light(const Vector& _pos, float _intensity):pos(_pos),intensity(_intensity){
        color = Vector(1,1,1); 
        num_lights ++;
        number = num_lights;
    };
    Light(const Vector& _pos, float radius, const Vector& _color, float _intensity):pos(_pos),color(_color), intensity(_intensity){
        auto material = std::make_shared<Mate>(0.1, Vector(1,1,1), 0.05, 8, _color);
        num_lights ++;
        number = num_lights;
        auto name = "Light " + std::to_string(number);
        form = std::make_shared<Sphere>(_pos, radius, material, name);
        form->setEmissive();
        };
    Light(const Vector& _pos, float w, float l, std::string direc, Vector _color, float _intensity):pos(_pos),color(_color), intensity(_intensity){
        auto material = std::make_shared<Mate>(0.1, Vector(1,1,1), 0.05, 8, _color);
        num_lights ++;
        number = num_lights;
        auto name = "Light " + std::to_string(number);
        form = std::make_shared<Wall>(w, l, _pos, direc, material, name);
        form->setEmissive();
    }
    const Vector& getColor() const{
        return color;
    }
    const Vector& getPos() const{
        return form->getCenter();
    }
    float getIntensity() const{
        return intensity;
    }
    const Hittable* getForm() const{
        return form.get();
    }
    Vector randomPoint(const Vector& p) const{
        return form->randomPoint(p);
    }
    bool isEmissive() const{
        return true;
    }
    void setPos(Vector ne){
        pos += ne;
        form.get()->sumPos(ne);
    }
};
#endif

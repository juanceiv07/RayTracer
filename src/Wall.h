#ifndef WALL_H
#define WALL_H

#include "Hittable.h"
#include "Mate.h"
#include "Material.h"
#include "Ray.h"
#include "Vector.h"
#include "Utillities.h"
#include <cstdlib>
#include <cmath>
#include <memory>
#include <string>

class Wall : public Hittable{
    public:
    float width; //ray1
    float height; //ray2
    Vector u;
    Vector v;
    Vector u_og;
    Vector v_og;
    std::string type;
    Vector normal;
    //Center --> vertex;
    Wall(float w, float l, Vector p, std::string pos, const std::shared_ptr<const Material>& material, std::string  _namme): Hittable(p, material, _namme){
        width = w;
        height = l;
        if (pos == "floor"){
            u = Vector(1.0,0.0,0.0);
            v = Vector(0.0, 0.0, 1.0);
        }
        if(pos == "side"){
            u = Vector(0.0, 0.0, 1.0);
            v = Vector(0.0, 1.0 ,0.0);
        }
        if(pos == "front"){
            u = Vector(1.0, 0.0, 0.0);
            v = Vector(0.0, 1.0 ,0.0);
        }
        u_og = u;
        v_og = v;
        normal = cross(u, v);        
    }
    float hit(const Ray& r) const override{
        float den = (dot(r.getDirection(), normal));
        if(std::fabs(den) < 1e-8){
            return -1;
        }
        float d = dot((center - r.getOrigin()), normal)/(den);
        Vector intersec = r.getOrigin() + d * r.getDirection();
        float dis1 = std::abs(dot((intersec - center),u));
        float dis2 = std::abs(dot((intersec - center),v));
        if(dis1 > width/2 || dis2 > height/2){
            return -1;
        }
        return d;
    }
    Vector getNormal(const Vector& hit_point) const override{
        return normal;
    }
    Vector randomPoint(const Vector& p) const override{
        auto r1 = random_float(0, width);
        auto r2 = random_float(0, height);
        auto final = center + (r1) * u + (r2) * v;
        return final;
    }
    void rotate(float _r1, float _r2) override{
        auto deltar1 = _r1 - r1;
        auto deltar2 = _r2 - r2;
        r1 = _r1;
        r2 = _r2;
        u = u * cos(deltar1) + cross(v,u) * sin(deltar1) + v * dot(v, u) * (1 - cos(deltar1));
        v = v * cos(deltar2) + cross(u , v) * sin(deltar2) + u * dot(u, v) * (1 - cos(deltar2));
        normal = unit_vector(cross(u,v));
    }
    void reset_rotation() override{
        r1 = 0.0f;
        r2 = 0.0f;
        u = u_og;
        v = v_og;
        normal = unit_vector(cross(u,v));
    }
};


#endif

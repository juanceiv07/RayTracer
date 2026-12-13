#ifndef HITTABLE_H
#define HITTABLE_H

#include "Mate.h"
#include "Material.h"
#include "Vector.h"
#include "Ray.h"
#include <memory>


class Hittable{
    public:
        Vector center;
        std::shared_ptr<const Material> mater;
        bool is_emissive = false;
        Hittable(Vector _center, const std::shared_ptr<const Material>& _material): center(_center), mater(_material){}
        virtual float hit(const Ray& r) const = 0;
        Vector getCenter(){
            return center;
        }
        virtual Vector getNormal(const Vector& hit_point) const = 0;
        const Material* getMaterial() const{
            return mater.get();
        }
        virtual Vector randomPoint(const Vector& p) const = 0;
        virtual bool isEmissive() const {return is_emissive;}
        virtual void setEmissive() { is_emissive = true;}
        virtual void setPos(Vector n) {center = n;}
        virtual void sumPos(Vector n) {center += n;} 
};

#endif

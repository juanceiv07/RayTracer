#ifndef HIT_LIST_H
#define HIT_LIST_H

#include "Hittable.h"
#include "Ray.h"
#include "Vector.h"
#include <functional>
#include <memory>
#include <vector>

class HitList{
  public:
      std::vector<std::shared_ptr<Hittable>> hittables;

      HitList(){};
      HitList(std::vector<std::shared_ptr<Hittable>> list): hittables(list){};
      void Clear(){
          hittables.clear();
      }
      void Add(std::shared_ptr<Hittable> object){
          hittables.push_back(object);
      }
      
      const Hittable* SendRay(const Ray& r, float& t) const{
          float t_min = std::numeric_limits<double>::infinity();
          const Hittable* nearest = nullptr;
          for(const auto& h : hittables){
            if (!(h->isVisible())){continue;}
              float t = h->hit(r);
              if(t_min > 0.00001 && t > 0.00001 && t < t_min){
                  t_min = t;
                  nearest = h.get();
              }
          }
          t = t_min;
          return nearest;
      }
      std::shared_ptr<Hittable> Find(const Hittable* n){
        for(auto& p: hittables){
            if(n == p.get()){
                return p;
            }
        }
        return nullptr;
      }

};

#endif

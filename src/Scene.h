#ifndef SCENE_H
#define SCENE_H

#include "HitList.h"
#include "Hittable.h"
#include "Light.h"
#include "Camera.h"
#include "Material.h"
#include "Ray.h"
#include <memory>
#include <vector>

class Scene{
    public:
        HitList list;
        std::vector<Light> light_list;
        Camera Cam;
        std::vector<std::unique_ptr<Material>> materials_table;
        std::weak_ptr<Hittable> selected;
        Scene(){
            Cam = Camera(Vector(0,0,0), 2, 720, 405, Vector(0, 0, -1));
            list = HitList();
            light_list = std::vector<Light>();
        };
        Scene(int width_r, int height_r, const Vector& cam_pos, float f_len, const Vector& target){
            Cam = Camera(cam_pos, f_len, width_r, height_r, target);
            list = HitList();
            light_list = std::vector<Light>();
            
        }
        void addHittable(std::shared_ptr<Hittable> object){
            list.Add(object);
            materials_table.push_back((object->getMaterial())->clone());
        }
        void addLight(Light& light){
            light_list.push_back(light);
            addHittable(light.form);
        }
        std::vector<Light>& getLights(){
            return light_list;
        }
        Light& getLights(int i){
            return light_list[i];
        }
        void search(float u, float v){
            auto viewport_point = Cam.pixel0() + u * Cam.deltaU() * Cam.image_width + v * Cam.deltaV() * Cam.image_height;
            auto direction = Ray(Cam.pos, viewport_point - Cam.pos);
            float t;
            auto pre = list.SendRay(direction, t);
            selected.reset();
            selected = list.Find(pre);
        }
        std::shared_ptr<Hittable> getSelected() const {
            return selected.lock();
        }
        void select(std::shared_ptr<Hittable> p){
            selected.reset();
            for(auto& h: list.hittables){
                if(h == p){ 
                    selected = p;
                    break;
                    }
            }
        }
        bool search_name(std::string name){
            for(auto& h : list.hittables){
                if(name == h->name){
                    selected = h;
                    return true;
                }
            }
            return false;
        }

};

#endif

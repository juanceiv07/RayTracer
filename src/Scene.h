#ifndef SCENE_H
#define SCENE_H

#include "HitList.h"
#include "Light.h"
#include "Camera.h"
#include "Material.h"
#include <memory>
#include <vector>

class Scene{
    public:
        HitList list;
        std::vector<Light> light_list;
        Camera Cam;
        std::vector<std::unique_ptr<Material>> materials_table;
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
};
#endif

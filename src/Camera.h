#ifndef CAMERA_H
#define CAMERA_H

#include "Vector.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Camera{
    private:
        float focal_len;
        Vector viewport_u;
        Vector viewport_v;
        Vector px_delta_u;
        Vector px_delta_v;
        Vector px00;
    public:
        float image_width;
        float image_height;
        Vector cameraTarget;
        Vector pos;
        Vector cameraDirection;
        Vector cameraUp;
        Camera() : pos(Vector(0,0,0)), focal_len(1), image_width(800), image_height(600), cameraTarget(Vector(0,0,-1)){
            update();
        }
        Camera(const Vector& _pos, float f_len, float imw, float imh, const Vector& target){
            pos = _pos;
            focal_len = f_len;
            image_height = imh;
            image_width = imw;
            cameraTarget = target;
            update();

        }
        void update(){
            cameraDirection = unit_vector(pos - cameraTarget);

            auto cameraRight = unit_vector(cross(Vector(0, 1, 0), cameraDirection));

            cameraUp = cross(cameraDirection, cameraRight);
            auto viewport_height = 2.0;
            auto viewport_width  = viewport_height * (double(image_width) / image_height);

            viewport_u = viewport_width * cameraRight;
            viewport_v = viewport_height * (-cameraUp);

            px_delta_u = viewport_u / image_width;
            px_delta_v = viewport_v / image_height;
            auto viewport_upper_left = pos -  focal_len * cameraDirection - viewport_u/2 - viewport_v/2;
            px00 = viewport_upper_left + 0.5 * (px_delta_u + px_delta_v);

        }
        Vector setTarget(Vector& n){
            if((pos - n).length_squared() > 0){
                cameraTarget = n;
            }
        }
        Vector pixel0() const{
            return px00;
        }
        Vector deltaU() const{
            return px_delta_u;
        }
        Vector deltaV() const{
            return px_delta_v;
        }
};

#endif

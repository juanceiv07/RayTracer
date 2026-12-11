#include "Scene.h"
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
#include "Render.h"



 void default_scene(Scene& current){
   auto aspect_ratio = 16.0 / 9.0;
   int width_i = 720; //max resolution for 1 sample per frame in move is 720
   int height_i= std::max(int(width_i/aspect_ratio),1);
   Camera Cam = Camera(Vector(0,0,0), 2, 720, height_i, Vector(0, 0, -1));
   std::vector<Light> light_list;
   Light light1 = Light(Vector(8,5,-18), 1, Vector(1,1,1), 100);
   Light light2 = Light(Vector(-15,4,-8), 2 , Vector(1,1,1), 100);
   current.addLight(light1);
   current.addLight(light2);

   HitList list = HitList();
   Vector p1 = Vector(0,-1,0);
   int a = std::numeric_limits<int>::max();
   auto mate1 = std::make_shared<Mate>(0.1,Vector(1,1,1), 0.05, 8, Vector(0.8,0.5,0));
   auto cera = std::make_shared<Mate>(0.1, Vector(1, 1, 1), 0.6,96, Vector(0,0,1));
   auto metal1 = std::make_shared<Metal>(2,Vector(0.5,0.5,0.5));
   auto mate2 = std::make_shared<Mate>(0.1,Vector(1,1,1), 0.1, 12, Vector(0.5,1,0.5));
   auto metal2 = std::make_shared<Metal>(4,Vector(0.2,0.2,0.6));


   auto ground = std::make_shared<Wall>(a, a, p1, "floor", mate1);
   auto ground_center = ground->getCenter();
   auto sphere1 = std::make_shared<Sphere>(Vector(5, ground_center.getY(), -10), 1, cera);
   auto sphere2 = std::make_shared<Sphere>(Vector(-10, ground_center.getY(), -20), 4, metal1);
   auto sphere3 = std::make_shared<Sphere>(Vector(-3, ground_center.getY(), -8), 1, mate2);
   auto wall1 =  std::make_shared<Wall>(20,15,Vector(5,ground_center.getY() + 10,-15),"front",cera);
   auto wall2 = std::make_shared<Wall>(10,50,Vector(20,ground_center.getY() + 5,-20),"side",metal1);

   current.addHittable(ground);
   current.addHittable(sphere1);
   current.addHittable(sphere2);
   current.addHittable(sphere3);
   current.addHittable(wall1);
   current.addHittable(wall2);
 }
 
 int main(){
    Scene current_scene;
    default_scene(current_scene);
    render(current_scene);
    return 0;
 }

 //clean and encapsule classes. Default materials. Clean unnecessary headers. But mostly, clean this whole code - 
 //- before further dev.
 //if possible try to fix error messages in vscode.
 //read plan.txt in linux.
 // deactivate AI.
 // Why vscode does not show errors? Why vscode does not show parameters or fuctions?.
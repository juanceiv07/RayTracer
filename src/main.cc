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

inline std::shared_ptr<Material> genMaterial(int i){
  switch (i) {
    case 0: {return std::make_shared<Mate>(0.1,Vector(1,1,1), 0.05, 8, Vector(0.8,0.5,0));} // Mate 1
    case 1: {return std::make_shared<Mate>(0.1, Vector(1, 1, 1), 0.6,96, Vector(0,0,1));} // Cera
    case 2: {return std::make_shared<Metal>(2,Vector(0.6,0.6,0.6));} // Mirror
    case 3: {return std::make_shared<Metal>(2,Vector(1.0,0.78,0.34));} // Metal 2
    case 4: {return std::make_shared<Mate>(0.2,Vector(1,1,1), 0.09, 8, Vector(1.0,0.0,0.0));}
    default: return std::make_shared<Mate>(0.1,Vector(0.5,1,1), 0.1, 12, Vector(0.5,1,0.5)); // Mate 2
  }
}

void default_scene(Scene& current){
  Light light1 = Light(Vector(-15,5,-12), 1, Vector(1,1,1), 50);
  Light light2 = Light(Vector(15,12,5), 2 , Vector(1,1,1), 200);
  current.addLight(light1);
  current.addLight(light2);

  Vector p1 = Vector(0,-1,0);
  int a = std::numeric_limits<int>::max();

  auto ground = std::make_shared<Wall>(100, 100, p1, "floor", genMaterial(-1), "Ground");
  auto ground_center = ground->getCenter();
  auto sphere1 = std::make_shared<Sphere>(Vector(5, ground_center.getY(), -10), 1, genMaterial(0), "Sphere 1");
  auto sphere2 = std::make_shared<Sphere>(Vector(-10, ground_center.getY(), -20), 4, genMaterial(3), "Sphere 2");
  auto sphere3 = std::make_shared<Sphere>(Vector(-3, ground_center.getY(), -8), 1, genMaterial(1), "Sphere 3");
  auto wall1 =  std::make_shared<Wall>(20,10,Vector(5,ground_center.getY() + 5,-40),"front",genMaterial(1), "Wall 1");
  auto wall2 = std::make_shared<Wall>(30,10,Vector(20,ground_center.getY() + 5,-20),"side",genMaterial(2), "Wall 2");
  auto wall3 = std::make_shared<Wall>(10,20,Vector(5,ground_center.getY() + 10,-25),"floor",genMaterial(0), "Wall 3");
  auto wall4 = std::make_shared<Wall>(100,50,Vector(0,ground_center.getY() + 25,-50),"front",genMaterial(4), "Wall 4");
  auto wall5 = std::make_shared<Wall>(100,50,Vector(50,ground_center.getY() + 25,0),"side",genMaterial(0), "Wall 5");

  current.addHittable(ground);
  current.addHittable(sphere1);
  current.addHittable(sphere2);
  current.addHittable(sphere3);
  current.addHittable(wall1);
  current.addHittable(wall2);
  current.addHittable(wall3);
  current.addHittable(wall4);
  current.addHittable(wall5);
}
 
 int main(){
    Scene current_scene;
    default_scene(current_scene);
    render(current_scene);
    return 0;
 }
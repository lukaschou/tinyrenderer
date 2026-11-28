#include "obj.h"
#include "tga.h"

#include <iostream>


constexpr TGAColor white { 255, 255, 255 };
constexpr TGAColor red { 255, 0, 0 };
constexpr TGAColor blue { 0, 0, 255 };
constexpr TGAColor green { 0, 255, 0 };
constexpr TGAColor yellow { 255, 255, 0 };

int main()
{
    Model model { "test.obj" };

    TGAImage image{ 1080, 1080 };
    const std::vector<Vec3> vertices{model.getVertices()};
    const std::vector<int> faces{model.getFaces()};

    for (int i{}; i < faces.size(); i += 3)
    {
        Vec3 v1{vertices[faces[i]]};
        Vec3 v2{vertices[faces[i+1]]};
        Vec3 v3{vertices[faces[i+2]]};
    }

    image.writeTgaFile();
}

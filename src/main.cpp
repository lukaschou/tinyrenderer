#include "obj.h"
#include "tga.h"


constexpr TGAColor white { 255, 255, 255 };
constexpr TGAColor red { 255, 0, 0 };
constexpr TGAColor blue { 0, 0, 255 };
constexpr TGAColor green { 0, 255, 0 };
constexpr TGAColor yellow { 255, 255, 0 };
constexpr int width {1080};
constexpr int height {1020};

Point viewportTransform(Vec3 vertex, int width, int height)
{
    // Naive (for now) viewport transform from -1, 1 => 0, width/height
    vertex.x += 1;
    vertex.y += 1;

    vertex.x *= (static_cast<float>(width - 1) / 2);
    vertex.y *= (static_cast<float>(height - 1) / 2);

    return Point{static_cast<int>(vertex.x), static_cast<int>(vertex.y)};
}

int main(int argc, char *argv[])
{
    std::string modelPath{ "test.obj" };
    if (argc >= 2)
    {
        modelPath = argv[1];
    }

    Model model { modelPath };

    TGAImage image{ width, width };
    const std::vector<Vec3> vertices{model.getVertices()};
    const std::vector<int> faces{model.getFaces()};

    for (int i{}; i < faces.size(); i += 3)
    {
        Vec3 v1{vertices[faces[i]]};
        Vec3 v2{vertices[faces[i+1]]};
        Vec3 v3{vertices[faces[i+2]]};

        Point p1{viewportTransform(v1, width, width)};
        Point p2{viewportTransform(v2, width, width)};
        Point p3{viewportTransform(v3, width, width)};

        image.triangle(p1, p2, p3, red);
    }

    image.writeTgaFile();
}

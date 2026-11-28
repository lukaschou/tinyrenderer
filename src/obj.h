#ifndef OBJ_HPP
#define OBJ_HPP

#include "render_math.h"

#include <fstream>
#include <string>
#include <vector>


class Model
{
public:
    Model(const std::string &path);
    const std::vector<Vec3> &getVertices() const;
    const std::vector<int> &getFaces() const;

private:
    std::ifstream m_inf{};
    std::vector<Vec3> m_vertices{};
    std::vector<int> m_faces{};

    void parse();
};

#endif

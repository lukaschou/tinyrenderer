#include "obj.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

Model::Model(const std::string &path) : m_inf { path } 
{
    if (!m_inf)
    {
        std::cerr << "Uh oh, " << path << "could not be opened for reading!\n";
        throw std::runtime_error("Error opening OBJ file");
    }

    parse();
}

void Model::parse()
{
    // Simple/naive parsing of only face/vertex data
    std::string line{};
    while (std::getline(m_inf, line))
    {
        std::istringstream iss{line};
        std::getline(iss, line, '#'); // Cleave comments

        std::istringstream ss{line};
        if (line.empty())
            continue;

        std::string token{};
        if (!(ss >> token)) { 
            throw std::runtime_error("Error parsing OBJ file");
        }

        if (token == "v")
        {
            float x{}, y{}, z{};
            if (!(ss >> x >> y >> z)) { 
                throw std::runtime_error("Error parsing vertex data");
            }

            Vec3 vert {x, y, z};
            m_vertices.push_back(vert);
        }
        else if (token == "f")
        {
            std::string e1{}, e2{}, e3{};
            if (!(ss >> e1 >> e2 >> e3)) { 
                throw std::runtime_error("Error parsing face element data");
            }

            for (const std::string &e : {e1, e2, e3})
            {
                std::istringstream ess{e};
                std::string index{};
                std::getline(ess, index, '/');
                m_faces.push_back(std::stoi(index) - 1);
            }
        }
        else
        {
            // throw std::runtime_error("Error parsing OBJ file: unrecognized token");
        }
    }
}

const std::vector<Vec3> &Model::getVertices() const
{
    return m_vertices;
}

const std::vector<int> &Model::getFaces() const
{
    return m_faces;
}


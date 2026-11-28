#ifndef TGA_HPP
#define TGA_HPP

#include <cstdint>
#include <iostream>
#include <vector>

struct TGAColor
{
    int r{};
    int g{};
    int b{};
};

struct Point
{
    int x{};
    int y{};
};

void print(Point p);

class TGAImage
{
public:
    TGAImage(std::uint16_t width, std::uint16_t height);
    void writeTgaFile();
    void set(Point p, TGAColor color);
    void line(Point p1, Point p2, TGAColor color);
    void triangle(Point p1, Point p2, Point p3, TGAColor color);

private:
    std::uint16_t m_width{};
    std::uint16_t m_height{};
    std::vector<std::uint8_t> m_framebuffer;
};

#endif

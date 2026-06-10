#include <iostream>
#include "pixeltoaster/PixelToaster.h"
#include "OBJ_Loader.h"
#include "camera.h"
#include <Eigen/Dense>
#include <X11/Xlib.h>
#include <cmath>
#include <algorithm>
#include <vector>
#include <chrono>
#define PIXEL_WIDTH 1


void DrawLine(
    std::vector<PixelToaster::FloatingPointPixel>& pixels, 
    int width, 
    int height, 
    Eigen::Vector2i start, 
    Eigen::Vector2i end)
{
    int dx = abs(end.x() - start.x());
    int sx = start.x() < end.x() ? 1 : -1;
    int dy = -abs(end.y() - start.y());
    int sy = start.y() < end.y() ? 1 : -1;

    int err = dx + dy;

    Eigen::Vector2i cur = start; 
    while (cur != end)
    {
        int x = cur.x();
        int y = cur.y();
        
        if (x >= 0 && x < width && y >= 0 && y < height)
        {
            int end = width * height;
            int pixel = y * width + x; 
            float prog = pixel / (float)end;
            pixels[pixel].r = 0.1f + (0.2f - 0.1f) * prog;
            pixels[pixel].g = 0.5f + (0.3f - 0.5f) * prog;
            pixels[pixel].b = 0.1f + (0.9f - 0.1f) * prog;
        }
        
        int e2 = 2 * err;
        if (e2 >= dy)
        {
            err += dy;
            cur += Eigen::Vector2i(sx, 0);
        }
        
        if (e2 <= dx)
        {
            err += dx;
            cur += Eigen::Vector2i(0, sy);
        }
    }
}

int main(int argc, char **argv)
{
    // Start inital program
    std::cout << "Argument Count: " << argc << std::endl;

    for (int i = 0; i < argc; i++)
    {
        std::cout << "    : " << argv[i] << std::endl;
    }

    if (argc < 2)
    {
        std::cout << "Please input a directory!" << std::endl;
        return 1;
    }

    // Load and initalize geometry data
    objl::Loader loader = objl::Loader();
    if (!loader.LoadFile(argv[1]))
    {
        std::cout << "Failed to load model." << std::endl;
        return 1;
    }

    std::cout
        << "Loaded "
        << (loader.LoadedIndices.end() - loader.LoadedIndices.begin())
        << " indices" << std::endl;

    int vertexCount = loader.LoadedVertices.end() - loader.LoadedVertices.begin();
    int indiceCount = loader.LoadedIndices.end() - loader.LoadedIndices.begin();
    Eigen::Vector3f *points = new Eigen::Vector3f[vertexCount];

    Eigen::Affine3f t = Eigen::Affine3f::Identity();
    t.rotate(Eigen::AngleAxisf(M_PI, Eigen::Vector3f::UnitZ()));
    t.rotate(Eigen::AngleAxisf((15 * 0.0174533), Eigen::Vector3f::UnitX()));

    for (int i = 0; i < vertexCount; i++)
    {
        objl::Vertex vert = loader.LoadedVertices[i];
        points[i] = Eigen::Vector3f(
            vert.Position.X, 
            vert.Position.Y, 
            vert.Position.Z);
    }

    // Initalize window data
    const int width = 1280;
    const int height = 720;
    const Eigen::Vector3f halfWindow = Eigen::Vector3f(width / 2, height / 2, 0);

    // Initalize camera data
    Camera camera = Camera();
    camera.SetProjection(0.1f, 100, height / width, 80);

    PixelToaster::Display display("Floating Point Example", width, height);

    std::vector<PixelToaster::Pixel> pixels(width * height);

    using Clock = std::chrono::high_resolution_clock;
    auto lastTime = Clock::now();

    while (display.open())
    {
        auto currentTime = Clock::now();
        std::chrono::duration<float> delta = currentTime - lastTime;
        lastTime = currentTime;

        float deltaTime = delta.count();
        
        t.rotate(Eigen::AngleAxisf((25 * 0.0174533) * deltaTime, Eigen::Vector3f::UnitY()));


        unsigned int index = 0;

        for (int y = 0; y < height; ++y)
        {
            for (int x = 0; x < width; ++x)
            {
                
                pixels[index].r = 0;
                pixels[index].g = 0;
                pixels[index].b = 0;

                ++index;
            }
        }

        for (int i = 0; i < indiceCount; i += 3)
        {
            Eigen::Vector3f start3f = points[loader.LoadedIndices[i]];
            Eigen::Vector3f middle3f = points[loader.LoadedIndices[(i + 1) % indiceCount]];
            Eigen::Vector3f end3f = points[loader.LoadedIndices[(i + 2) % indiceCount]];

            start3f = t * start3f;
            middle3f = t * middle3f;
            end3f = t * end3f;

            

            start3f *= 300;
            middle3f *= 300;
            end3f *= 300;
            start3f += halfWindow;
            middle3f += halfWindow;
            end3f += halfWindow;

            Eigen::Vector2i start = Eigen::Vector2i(start3f.x(), start3f.y());
            Eigen::Vector2i middle = Eigen::Vector2i(middle3f.x(), middle3f.y());
            Eigen::Vector2i end = Eigen::Vector2i(end3f.x(), end3f.y());

            DrawLine(pixels, width, height, start, middle);
            DrawLine(pixels, width, height, middle, end);
            DrawLine(pixels, width, height, end, start);
        }

        display.update(pixels);
    }

    return 0;
}
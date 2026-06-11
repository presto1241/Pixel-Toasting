#include <iostream>
#include "pixeltoaster/PixelToaster.h"
#include "OBJ_Loader.h"
#include "camera.h"
#include "inputListener.h"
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
    //t.rotate(Eigen::AngleAxisf((15 * 0.0174533), Eigen::Vector3f::UnitX()));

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
    camera.SetProjection(0.1f, 100, (float)width / height, 80);
    camera.SetPosition(Eigen::Vector3f(0,-1, 4));
    //camera.SetRotation(Eigen::Quaternionf(Eigen::AngleAxisf(-25.0 * (M_PI / 180.0F), Eigen::Vector3f::UnitX())));

    CameraMovement listener(camera);
    
    PixelToaster::Display display("Floating Point Example", width, height);
    display.listener(&listener);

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
        
        // Clear the buffer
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

        // Update camera
        Eigen::Matrix4f camProjection = camera.MVPTransform(t.matrix());

        // Render mesh
        for (int i = 0; i < indiceCount; i += 3)
        {
            Eigen::Vector3f start3f = points[loader.LoadedIndices[i]];
            Eigen::Vector3f middle3f = points[loader.LoadedIndices[(i + 1) % indiceCount]];
            Eigen::Vector3f end3f = points[loader.LoadedIndices[(i + 2) % indiceCount]];

            Eigen::Vector4f start4f = camProjection * start3f.homogeneous();
            Eigen::Vector4f middle4f = camProjection * middle3f.homogeneous();
            Eigen::Vector4f end4f = camProjection * end3f.homogeneous();
            
            if (start4f.w() <= 0 || middle4f.w() <= 0 || end4f.w() <= 0) continue;
            //std::cout << std::endl << camProjection << std::endl;

            start3f = start4f.head<3>() / start4f.w();
            middle3f = middle4f.head<3>() / middle4f.w();
            end3f = end4f.head<3>() / end4f.w();
            

            start3f = camera.NDCToScreen(start3f, width, height);
            middle3f = camera.NDCToScreen(middle3f, width, height);
            end3f = camera.NDCToScreen(end3f, width, height);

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
#include "pixeltoaster/PixelToaster.h"
#include "camera.h"
#define MOVE_SPEED 0.25
#define MOUSE_SENS 0.25

class CameraMovement : public PixelToaster::Listener
{
    public:
        CameraMovement(Camera& camera_);
        void onMouseMove(PixelToaster::DisplayInterface& display, PixelToaster::Mouse mouse) override; 
        void onKeyPressed(PixelToaster::DisplayInterface& display, PixelToaster::Key key) override;

    private:
        Camera& _camera;
        float _mouseX;
        float _mouseY;
        float _xRotation = 0;
        float _yRotation = 0;
};
#include "inputListener.h"
#include <Eigen/Dense>


CameraMovement::CameraMovement(Camera& camera_) : _camera(camera_)
{
}

void CameraMovement::onMouseMove(PixelToaster::DisplayInterface& display, PixelToaster::Mouse mouse)
{
    float _deltaX = mouse.x - _mouseX;
    float _deltaY = mouse.y - _mouseY;
    
    if (_mouseX == 0 || _mouseY == 0)
    {
        _mouseX = mouse.x;
        _mouseY = mouse.y;
        return;
    }

    _mouseX = mouse.x;
    _mouseY = mouse.y;

    _xRotation += -_deltaX * MOUSE_SENS;
    _yRotation += _deltaY * MOUSE_SENS;
    _yRotation = std::clamp(_yRotation, 
        -89.0F,
        89.0F);

    Eigen::Quaternionf rotation = Eigen::Quaternionf(Eigen::AngleAxisf(_xRotation  * (M_PI / 180), Eigen::Vector3f::UnitY()));
    rotation *= Eigen::Quaternionf(Eigen::AngleAxisf(_yRotation * (M_PI / 180), Eigen::Vector3f::UnitX()));
    //rotation *= Eigen::Quaternionf(Eigen::AngleAxisf(_xRotation  * (M_PI / 180), Eigen::Vector3f::UnitY()));
    _camera.SetRotation(rotation.normalized());
}

void CameraMovement::onKeyPressed(PixelToaster::DisplayInterface& display, PixelToaster::Key key)
{
    switch (key)
    {
        case PixelToaster::Key::W:
            _camera.TranslateLocal(Eigen::Vector3f::UnitZ() * -MOVE_SPEED);
            break;

        case PixelToaster::Key::S:
            _camera.TranslateLocal(Eigen::Vector3f::UnitZ() * MOVE_SPEED);
            break;

        case PixelToaster::Key::A:
            _camera.TranslateLocal(Eigen::Vector3f::UnitX() * -MOVE_SPEED);
            break;

        case PixelToaster::Key::D:
            _camera.TranslateLocal(Eigen::Vector3f::UnitX() * MOVE_SPEED);
            break;
    }
}
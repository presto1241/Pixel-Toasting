#include "camera.h"

Eigen::Matrix4f Camera::InverseTransform(const Eigen::Matrix4f input)
{
    return input * _view.inverse();
}

Eigen::Matrix4f Camera::MVPTransform(const Eigen::Matrix4f input)
{
    return _projection * _view * input;
}


Eigen::Vector3f Camera::NDCToScreen(const Eigen::Vector3f input, float width, float height)
{
    Eigen::Vector3f result = Eigen::Vector3f(input);

    result += Eigen::Vector3f(1.0F, 1.0F, 0.0F);
    result = result.cwiseProduct(Eigen::Vector3f(0.5F, 0.5F, 1.0F));
    result =  result.cwiseProduct(Eigen::Vector3f(width, height, 1.0F));

    return result;
}

void Camera::SetProjection(float zNear, float zFar, float aspectRatio, float fov)
{
    if (fov <= 0.0F || aspectRatio <= 0.0F || (zFar - zNear) == 0.0F) {
        _projection = Eigen::Matrix4f::Identity();
        return;
    }

    Eigen::Matrix4f newProjection = Eigen::Matrix4f::Identity();

    fov = fov * (M_PI / 180.0F);

    newProjection(0, 0) = 1 / (aspectRatio * tanf(fov / 2));
    newProjection(1, 1) = 1 / (tanf(fov / 2));
    newProjection(2, 2) = -((zFar + zNear) / (zFar - zNear));
    newProjection(2, 3) = -((2 * zFar * zNear) / (zFar - zNear));
    newProjection(3, 2) = -1;
    newProjection(3, 3) = 0;

    _projection = newProjection;
}

void Camera::SetPosition(Eigen::Vector3f position)
{
    _position = position;
    CalculateTransform();
}

void Camera::TranslateLocal(Eigen::Vector3f localOffset)
{
    Eigen::Vector3f worldOffset = _rotation * localOffset;
    SetPosition(_position + worldOffset);
}

void Camera::SetRotation(Eigen::Quaternionf rotation)
{
    _rotation = rotation;
    CalculateTransform();
}

Eigen::Vector3f Camera::GetPosition()
{
    return _position;
}

Eigen::Quaternionf Camera::GetRotation()
{
    return _rotation;
}

void Camera::CalculateTransform()
{
    Eigen::Affine3f world = Eigen::Affine3f::Identity();
    world.translate(_position);
    world.rotate(_rotation);
    _view = world.inverse().matrix();
}
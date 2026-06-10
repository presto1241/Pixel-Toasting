#include "camera.h"

Eigen::Matrix4f Camera::InverseTransform(const Eigen::Matrix4f input)
{
    return input * _transform.inverse();
}

Eigen::Matrix4f Camera::MVPTransform(const Eigen::Matrix4f input)
{
    return input * _transform.inverse() * _projection.inverse();
}

void Camera::SetProjection(float zNear, float zFar, float aspectRatio, float fov)
{
    Eigen::Matrix4f newProjection = Eigen::Matrix4f::Identity();

    newProjection(0, 0) = 1 / (aspectRatio * tanf(fov / 2));
    newProjection(1, 1) = 1 / (tanf(fov / 2));
    newProjection(2, 2) = -((zFar + zNear) / (zFar - zNear));
    newProjection(2, 3) = -((2 * zFar * zNear) / (zFar - zNear));
    newProjection(4, 2) = -1;

    _projection = newProjection;
}

void Camera::SetPosition(Eigen::Vector3f position)
{
    _position = position;
    CalculateTransform();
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
    Eigen::Affine3f t = Eigen::Affine3f::Identity();
    t.translate(_position);
    t.rotate(_rotation);
    _transform = t.matrix();
}
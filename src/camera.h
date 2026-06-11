#pragma once
#include <Eigen/Dense>

class Camera
{
    public:
        /// @brief Inverse a transform matrix with the camera.
        /// @param input 
        /// @return 
        Eigen::Matrix4f InverseTransform(const Eigen::Matrix4f input);

        /// @brief Convert the object into projection space.
        /// @param input 
        /// @return 
        Eigen::Matrix4f MVPTransform(const Eigen::Matrix4f input);

        Eigen::Vector3f NDCToScreen(const Eigen::Vector3f input, float width, float height);

        void SetProjection(float zNear, float zFar, float aspectRatio, float fov);

        void SetPosition(Eigen::Vector3f position);
        void TranslateLocal(Eigen::Vector3f localOffset);
        void SetRotation(Eigen::Quaternionf rotation);

        Eigen::Vector3f GetPosition();
        Eigen::Quaternionf GetRotation();

    private:
        Eigen::Matrix4f _view = Eigen::Matrix4f::Identity();
        Eigen::Matrix4f _projection = Eigen::Matrix4f::Identity();
        Eigen::Vector3f _position;
        Eigen::Quaternionf _rotation;

        void CalculateTransform();
};
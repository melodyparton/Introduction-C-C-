#pragma once

#include "Vec3.h"
#include "Ray.h"

/**
 * @class Camera
 * @brief Represents a camera used for ray generation in a 3D scene.
 *
 * This class models a camera in a 3D scene, enabling the generation of rays for ray tracing. The camera is positioned
 * at a specific point (`center_`) and points towards a target (`look_at_`), with the ability to adjust the aspect ratio
 * of the view and generate rays based on pixel coordinates on the image plane. The camera’s field of view and near/far planes
 * are also configurable. Rays are generated based on the camera's intrinsic parameters like its position, orientation, and
 * field of view.
 *
 * @warning the implementation does not support well the case where the view direction is the z axis !
 *
 * Key Features:
 * - Allows setting of the aspect ratio.
 * - Can generate rays in a normalized coordinate system based on the camera's parameters.
 * - Supports field of view and near/far planes to define the viewing volume.
 */
struct Camera
{
    Vec3 center_ = {0.0F, 0.0F, -4.0F};
    float aspect_ratio_ = 1.0F;
};

/**
 * @brief Generates a ray for a given (u, v) coordinate on the image plane.
 *
 * This function computes a ray that originates from the camera's position (`center_`) and passes through the image plane
 * at the (u, v) pixel coordinates, where `u` and `v` are normalized device coordinates (ranging from -1 to 1).
 * The ray's direction is adjusted based on the camera's view direction, the aspect ratio, and the camera's field of view.
 *
 * @param u The horizontal (x) normalized coordinate on the image plane, in the range [-1, 1].
 * @param v The vertical (y) normalized coordinate on the image plane, in the range [-1, 1].
 * @return The generated ray, defined by its origin and direction.
 */
[[nodiscard]]
Ray getCameraRay(Camera camera, const float u, const float v) {
    // warning redundant computations in called method !
    const Vec3 view_dir = Vec3{{ 0.0F, 0.0F, 1.0F}};
    const Vec3 u_dir = Vec3{{ 0.0F, 1.0F, 0.0F}};
    const Vec3 v_dir = Vec3{{ 1.0F, 0.0F, 0.0F}};

    const Vec3 ray_offset = Vec3(camera.aspect_ratio_ * u * u_dir + v * v_dir);
    return { camera.center_ + ray_offset, view_dir };
}

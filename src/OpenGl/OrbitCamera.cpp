#include "OpenGl/OrbitCamera.h"
#include <cmath>

constexpr double rotateSens = 0.4;
constexpr double zoomSens = 0.6;
constexpr double minDistance = 1.5;
constexpr double maxDistance = 40.0;

OrbitCamera::OrbitCamera(double distance, double yawDeg, double pitchDeg)
    : distance(distance), yaw(yawDeg), pitch(pitchDeg) {}

void OrbitCamera::onMouseDown(double x, double y) {
    drag = true;
    lastMouseX = x;
    lastMouseY = y;
}

void OrbitCamera::onMouseUp() {
    drag = false;
}

void OrbitCamera::onMouseMove(double x, double y) {
    if (!drag) return;

    const double dx = x - lastMouseX;
    const double dy = y - lastMouseY;

    lastMouseX = x;
    lastMouseY = y;

    yaw += dx * rotateSens;
    pitch += dy * rotateSens;

}

void OrbitCamera::onScroll(double deltaY) {
    distance -= deltaY * zoomSens;
    if (distance < minDistance) distance = minDistance;
    else if (distance > maxDistance) distance = maxDistance;
}


Vec3 OrbitCamera::getPosition() const {
    const double yawRad = yaw * M_PI / 180;
    const double pitchRad = pitch * M_PI / 180;

    const double x = distance * std::cos(pitchRad) * std::sin(yawRad);
    const double y = distance * std::sin(pitchRad);
    const double z = distance * std::cos(pitchRad) * std::cos(yawRad);
    return {x, y, z};
}

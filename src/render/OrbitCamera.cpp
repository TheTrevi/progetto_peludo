#include "render/OrbitCamera.h"
#include <cmath>

namespace {
constexpr double rotateSens = 0.4;   // gradi per pixel
constexpr double zoomSens = 0.6;
constexpr double minDistance = 1.5;
constexpr double maxDistance = 40.0;
constexpr double maxPitch = 89.0;    // a 90 la vista degenera

double limit(double value, double low, double high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}
}

OrbitCamera::OrbitCamera(double distance, double yawDeg, double pitchDeg):
    distance(limit(distance, minDistance, maxDistance)),
    yaw(yawDeg),
    pitch(limit(pitchDeg, -maxPitch, maxPitch)) {}

void OrbitCamera::orbit(double dx, double dy) {
    yaw +=  dx * rotateSens;
    if (yaw <0) yaw += 360;

    int turns = static_cast<int>(yaw / 360);
    yaw -= turns * 360;


    pitch = limit(pitch + dy * rotateSens, -maxPitch, maxPitch);
}

void OrbitCamera::zoom(double delta) {
    distance = limit(distance - delta * zoomSens, minDistance, maxDistance);
}

// z è l'asse verticale
Vec3 OrbitCamera::getPosition() const {
    const double yawRad = yaw * 3.1415926 / 180.0;
    const double pitchRad = pitch * 3.1415926 / 180.0;

    const double x = distance * std::cos(pitchRad) * std::cos(yawRad);
    const double y = distance * std::cos(pitchRad) * std::sin(yawRad);
    const double z = distance * std::sin(pitchRad);
    return {x, y, z};
}

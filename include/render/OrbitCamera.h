#include "math/Vec3.h"

class OrbitCamera {
public:
    OrbitCamera(double distance = 8.0, double yawDeg = 45.0, double pitchDeg = 30.0);

    void orbit(double dx, double dy);
    void zoom(double delta);

    Vec3 getPosition() const;
    Vec3 getTarget() const { return {0.0, 0.0, 0.0}; }
    double getDistance() const { return distance; }
    double getYaw() const { return yaw; }
    double getPitch() const { return pitch; }

private:
    double distance;
    double yaw;
    double pitch;
    bool moving = false;
};

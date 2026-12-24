struct Vec3 {
    double x, y, z;
};

class OrbitCamera {
public:
    OrbitCamera(double distance = 8.0, double yawDeg = 45.0, double pitchDeg = 30.0);

    // Eventi Chill
    void onMouseDown(double x, double y);
    void onMouseUp();
    void onMouseMove(double x, double y);
    void onScroll(double deltaY);

    // Calcolo della posizione
    Vec3 getPosition() const;
    Vec3 getTarget() const { return {0.0, 0.0, 0.0}; }
    double getDistance() const {return distance;};
    double getYaw() const {return yaw;};
    double getPitch() const {return pitch;};

private:
    double distance;
    double yaw;
    double pitch;

    bool drag = false;
    double lastMouseX = 0.0;
    double lastMouseY = 0.0;
};

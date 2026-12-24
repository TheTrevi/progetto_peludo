#include "math/Rect.h"

class OrbitCamera;

class Render3D {
public:
    void draw(const OrbitCamera& camera, const Rect& viewport) const;

private:
    void applyCameraProj(const OrbitCamera& camera, const Rect& viewport) const;
    void applyCameraOrtho(const OrbitCamera& camera, const Rect& viewport) const;
    void drawGrid(int len) const;
    void drawAxes(int len) const;

};

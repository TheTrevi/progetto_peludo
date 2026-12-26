#include "math/Rect.h"
#include "graph/Mesh.h"

class OrbitCamera;

class Render3D {
public:
    void draw(const OrbitCamera& camera, const Rect& viewport, float prog) const;
    void setMesh(Mesh mesh) {
        mesh_ = mesh;
    }

private:
    void applyCameraProj(const OrbitCamera& camera, const Rect& viewport) const;
    void applyCameraOrtho(const OrbitCamera& camera, const Rect& viewport) const;
    void drawSurfaceWire(float progress) const;
    void drawSurface() const;
    void drawGrid(int len) const;
    void drawAxes(int len) const;

    Mesh mesh_;
};

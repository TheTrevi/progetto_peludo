#include "render/Render3D.h"
#include "render/Color.h"
#include "render/OrbitCamera.h"

#include <GL/gl.h>
#include <GLFW/glfw3.h>


// Convenzione: z è l'asse verticale.
void Render3D::draw(const OrbitCamera& camera, const Rect& viewport, float prog=1.0f) const {
    if (viewport.w <= 0 || viewport.h <= 0) {
        return;
    }

    glViewport(static_cast<int>(viewport.x), static_cast<int>(viewport.y),
               static_cast<int>(viewport.w), static_cast<int>(viewport.h));
    glEnable(GL_DEPTH_TEST);

    applyCameraOrtho(camera, viewport);
    drawGrid(6);
    drawAxes(7);
    drawSurfaceWire(prog);
    // per il 2D serve quello di Ortho senno fa BOOM e no good
    glDisable(GL_DEPTH_TEST);
}

void Render3D::applyCameraProj(const OrbitCamera& /*camera*/, const Rect& /*viewport*/) const {
    return;
}

void Render3D::applyCameraOrtho(const OrbitCamera& camera, const Rect& viewport) const {
    const double aspect = viewport.w / viewport.h;
    const double d = camera.getDistance();

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-d * aspect, d * aspect, -d, d, -100.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslated(0.0, 0.0, -d);
    glRotated(-90 + camera.getPitch(), 1.0, 0.0, 0.0);
    glRotated(camera.getYaw(), 0.0, 0.0, 1.0);
}


void Render3D::drawGrid(int len) const {
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_LINES);
    for (int i = -len; i <= len; ++i) {
        glVertex3i(i, -len, 0);
        glVertex3i(i, len, 0);
        glVertex3i(-len, i, 0);
        glVertex3i(len, i, 0);
    }
    glEnd();
}

void Render3D::drawAxes(int len) const {
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3f(0.9f, 0.2f, 0.2f); glVertex3i(-len, 0, 0); glVertex3i(len, 0, 0);   // x
    glColor3f(0.2f, 0.7f, 0.2f); glVertex3i(0, -len, 0); glVertex3i(0, len, 0);   // y
    glColor3f(0.2f, 0.3f, 0.9f); glVertex3i(0, 0, -len); glVertex3i(0, 0, len);   // z
    glEnd();
    glLineWidth(1.0f);
}

Color getColorFromHeight(double z) {
    double t = (z + 1.0) * 0.2;
    if (t < 0.0) t = 0.0;
    if (t > 1.0) t = 1.0;

    return Color(t, 0.0, 1.0 - t);
}

void Render3D::drawSurfaceWire(float progress) const { // progress in [0.0f, 1.0f]
    std::size_t totalTriangles = mesh_.indices.size() / 3;
    std::size_t trianglesToDraw = totalTriangles * progress;
    std::size_t maxIndex = trianglesToDraw * 3;

    glBegin(GL_LINES);
    for (std::size_t i = 0; i + 2 < maxIndex; i += 3) {
        const Vertex* tri[3] = {
            &mesh_.vertices[mesh_.indices[i]],
            &mesh_.vertices[mesh_.indices[i + 1]],
            &mesh_.vertices[mesh_.indices[i + 2]]
        };

        Color c = getColorFromHeight(tri[0]->position.z);
        glColor3d(c.r, c.g, c.b);
        glVertex3d(tri[0]->position.x, tri[0]->position.y, tri[0]->position.z);


        c = getColorFromHeight(tri[1]->position.z);
        glColor3d(c.r, c.g, c.b);
        glVertex3d(tri[1]->position.x, tri[1]->position.y, tri[1]->position.z);
        glVertex3d(tri[1]->position.x, tri[1]->position.y, tri[1]->position.z);

        c = getColorFromHeight(tri[2]->position.z);
        glColor3d(c.r, c.g, c.b);
        glVertex3d(tri[2]->position.x, tri[2]->position.y, tri[2]->position.z);
        glVertex3d(tri[2]->position.x, tri[2]->position.y, tri[2]->position.z);

        c = getColorFromHeight(tri[0]->position.z);
        glColor3d(c.r, c.g, c.b);
        glVertex3d(tri[0]->position.x, tri[0]->position.y, tri[0]->position.z);
    }
    glEnd();
}


void Render3D::drawSurface() const {
    glBegin(GL_TRIANGLES);
    for (std::size_t i = 0; i + 2 < mesh_.indices.size(); i += 3) {
        const Vertex* tri[3] = {
            &mesh_.vertices[mesh_.indices[i]],
            &mesh_.vertices[mesh_.indices[i + 1]],
            &mesh_.vertices[mesh_.indices[i + 2]]
        };

        for (const Vertex* v : tri) {
            Color c = getColorFromHeight(v->position.z);
            glColor3d(c.r,c.g,c.b);
            glVertex3d(v->position.x, v->position.y, v->position.z);
        }
    }
    glEnd();
}

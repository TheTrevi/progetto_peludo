#include "render/Render3D.h"
#include "render/OrbitCamera.h"

#include <GLFW/glfw3.h>


// Convenzione: z è l'asse verticale.
void Render3D::draw(const OrbitCamera& camera, const Rect& viewport) const {
    if (viewport.w <= 0 || viewport.h <= 0) {
        return;
    }

    glViewport(static_cast<int>(viewport.x), static_cast<int>(viewport.y),
               static_cast<int>(viewport.w), static_cast<int>(viewport.h));
    glEnable(GL_DEPTH_TEST);

    applyCameraOrtho(camera, viewport);
    drawGrid(6);
    drawAxes(7);

    // per il 2D serve quello di Ortho senno fa BOOM e no good
    glDisable(GL_DEPTH_TEST);
}

void Render3D::applyCameraProj(const OrbitCamera& camera, const Rect& viewport) const {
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
    glRotated(-90.0 + camera.getPitch(), 1.0, 0.0, 0.0);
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

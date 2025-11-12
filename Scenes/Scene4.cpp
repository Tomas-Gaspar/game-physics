#include "Scene4.h"

#include <imgui.h>
#include "Point.h"
#include "Spring.h"
#include <memory>

void Scene4::init()
{
    // Sphenocorona
    const float k = 0.85273f;
    const float term1 = std::sqrt(1.0f - k * k);
    const float term2 = 0.5f + std::sqrt(3.0f - 4.0f * k * k) / (2.0f * term1);
    const float term3 = (1.0f - 2.0f * k * k) / (2.0f * term1);
    const float term4 = std::sqrt(0.5f + k - k * k);
    
    points = {
        Point(glm::vec3(0.0f, 0.5f, term1)),
        Point(glm::vec3(0.0f, -0.5f, term1)),
        Point(glm::vec3(k, 0.5f, 0.0f)),
        Point(glm::vec3(k, -0.5f, 0.0f)),
        Point(glm::vec3(-k, 0.5f, 0.0f)),
        Point(glm::vec3(-k, -0.5f, 0.0)),
        Point(glm::vec3(0.0f, term2, term3)),
        Point(glm::vec3(0.0f, -term2, term3)),
        Point(glm::vec3(0.5f, 0, -term4)),
        Point(glm::vec3(-0.5f, 0, -term4)),
    };

    springs = {
        Spring(&points[0], &points[1], 40.0f, 1.0f),
        Spring(&points[0], &points[2], 40.0f, 1.0f),
        Spring(&points[2], &points[3], 40.0f, 1.0f),
        Spring(&points[1], &points[3], 40.0f, 1.0f),
        Spring(&points[0], &points[4], 40.0f, 1.0f),
        Spring(&points[1], &points[5], 40.0f, 1.0f),
        Spring(&points[4], &points[5], 40.0f, 1.0f),
        Spring(&points[6], &points[2], 40.0f, 1.0f),
        Spring(&points[6], &points[0], 40.0f, 1.0f),
        Spring(&points[6], &points[4], 40.0f, 1.0f),
        Spring(&points[6], &points[8], 40.0f, 1.0f),
        Spring(&points[6], &points[9], 40.0f, 1.0f),
        Spring(&points[7], &points[1], 40.0f, 1.0f),
        Spring(&points[7], &points[3], 40.0f, 1.0f),
        Spring(&points[7], &points[5], 40.0f, 1.0f),
        Spring(&points[7], &points[8], 40.0f, 1.0f),
        Spring(&points[7], &points[9], 40.0f, 1.0f),
        Spring(&points[8], &points[9], 40.0f, 1.0f),
        Spring(&points[8], &points[2], 40.0f, 1.0f),
        Spring(&points[8], &points[3], 40.0f, 1.0f),
        Spring(&points[9], &points[4], 40.0f, 1.0f),
        Spring(&points[9], &points[5], 40.0f, 1.0f)
    };

    for (Point& p : points) p.enableGravity();

    pause = true;
}

void Scene4::simulateStep()
{
    if (pause) return;

    if (integrator == 0) {
        for (Point& p : points) p.clearForce();
        for (Spring& s : springs) s.apply();
        for (Point& p : points) p.integrateEuler(timestep);
    } else if (integrator == 1) {
        integrateMidpoint(points, springs, timestep);
    }

    for (Point& p : points) {
        glm::vec3 pos = p.getPosition();
        glm::vec3 vel = p.getVelocity();
        bool changed = false;

        float half = roomSize / 2.0f;
        if (pos.z < -half) {
            pos.z = -half;
            vel.z = -vel.z;
            changed = true;
        } else if (pos.z > half) {
            pos.z = half;
            vel.z = -vel.z;
            changed = true;
        }

        if (pos.x < -half) {
            pos.x = -half;
            vel.x = -vel.x;
            changed = true;
        } else if (pos.x > half) {
            pos.x = half;
            vel.x = -vel.x;
            changed = true;
        }

        if (pos.y < -half) {
            pos.y = -half;
            vel.y = -vel.y;
            changed = true;
        } else if (pos.y > half) {
            pos.y = half;
            vel.y = -vel.y;
            changed = true;
        }

        if (changed) {
            p.setPosition(pos);
            p.setVelocity(vel);
        }
    }
}

void Scene4::onDraw(Renderer &renderer)
{
    renderer.drawWireCube(glm::vec3(0), glm::vec3(roomSize), glm::vec3(1));

    for (int i = 0; i < points.size(); i++) {
        if (i == selectedPoint - 1)
            renderer.drawSphere(points[i].getPosition(), 0.1f, glm::vec4(1, 0, 0, 1));
        else
            renderer.drawSphere(points[i].getPosition(), 0.1f, glm::vec4(0, 1, 0, 1));
    }

    for (const auto& s : springs)
        renderer.drawLine(s.getPoint1()->getPosition(), s.getPoint2()->getPosition(), glm::vec3(1, 1, 1));
    
    camMatrix = renderer.camera.viewMatrix;
}

void Scene4::onGUI()
{
    ImGui::SliderInt("Room Size", &roomSize, 2, 20);

    if (ImGui::Combo("Integration Method", &integrator, "Euler\0Midpoint\0"))
        init();
    
    ImGui::SliderFloat("Timestep", &timestep, 0.001f, 0.02f);

    ImGui::Text("Select a point to modify its position:");
    ImGui::Combo("Point", &selectedPoint, " \0 1\0 2\0 3\0 4\0 5\0 6\0 7\0 8\0 9\0 10\0");
    if (selectedPoint > 0) {
        glm::vec3 pos = points[selectedPoint - 1].getPosition();
        if (ImGui::DragFloat3("Position", &pos.x, 0.1f, -roomSize / 2.0f, roomSize / 2.0f))
        {
            pause = true;
            points[selectedPoint - 1].setPosition(pos);
        }
    }

    if (ImGui::IsMouseDown(ImGuiMouseButton_Right)){
        auto drag = ImGui::GetMouseDragDelta(1);
        if(!(drag.x == 0 && drag.y == 0)){
            auto dx = drag.x * glm::vec3(inverse(camMatrix) * glm::vec4(1, 0, 0, 0));
            auto dy = -drag.y * glm::vec3(inverse(camMatrix) * glm::vec4(0, 1, 0, 0));
            for (Point& p : points){
                p.setVelocity(p.getVelocity() + (dx + dy) * 0.01f);
            }
        }

        ImGui::ResetMouseDragDelta(1);
    }

    ImGui::Checkbox("Pause (Space to toggle)", &pause);
    ImGui::IsKeyReleased(ImGuiKey_Space) && (pause = !pause);

    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("Right click and drag to apply a global force to all points.");
    ImGui::PopStyleColor();
}

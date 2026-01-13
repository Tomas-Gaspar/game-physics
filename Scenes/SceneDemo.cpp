#include "SceneDemo.h"
#include "Inertia.h"
#include "imgui.h"

void SceneDemo::init() {
    pause = true;
    net = Net(netInfo.width, netInfo.length, netInfo.spacing);

    spheres = { 
        RigidBody(glm::vec3(0, 0, 4), glm::vec3(0), glm::vec3(0.5),
            glm::vec3(0), glm::vec3(0), 0.8f, 
            Inertia::getInertiaTensor(Inertia::SOLID_SPHERE, 0.8f, 0.5f))
    };
}

void SceneDemo::simulateStep() {
    if (pause) return;

    if (integrator == 0) net.integrateEuler(timestep);
    else net.integrateMidpoint(timestep);

    for (RigidBody &sphere : spheres)
    {
        sphere.integrate(timestep);
        sphere.clearForces();
        sphere.applyForce({glm::vec3(0, 0, -9.81f) * sphere.getMass(), sphere.getPosition()});

    }

    for (size_t i = 0; i < spheres.size(); i++)
    {
        for (size_t j = i + 1; j < spheres.size(); j++)
        {
            glm::vec3 dir = spheres[j].getPosition() - spheres[i].getPosition();
            float dist = glm::length(dir);
            if (dist < (spheres[i].getScale().x + spheres[j].getScale().x))
            {
                dir = glm::normalize(dir);
                CollisionInfo info = {
                    true,
                    spheres[i].getPosition() + dir * spheres[i].getScale().x,
                    dir,
                    spheres[i].getScale().x + spheres[j].getScale().x - dist
                };

                spheres[j].collideWith(spheres[i], info);
                spheres[j].setPosition(spheres[j].getPosition() + dir * (info.depth + 0.001f));
            }
        }
        net.checkSphereCollision(spheres[i]);
    }
}

void SceneDemo::onDraw(Renderer &renderer) {
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));

    for (const RigidBody &sphere : spheres)
        renderer.drawSphere(sphere.getPosition(), sphere.getScale().x, glm::vec4(1, 0, 0, 1));

    net.draw(renderer);
}

void SceneDemo::onGUI() {
    if (ImGui::CollapsingHeader("Net Settings", ImGuiTreeNodeFlags_DefaultOpen)){
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.8f, 0.0f, 1.0f));
        ImGui::TextWrapped("Warning: Large net sizes may lead to high memory usage and crashes.");
        ImGui::PopStyleColor();
        
        bool reloadNet = false;
        reloadNet |= ImGui::Combo("Integration Method", &integrator, "Euler\0Midpoint\0");
        reloadNet |= ImGui::SliderInt2("Net Size", &netInfo.width, 1, 100);
        reloadNet |= ImGui::SliderFloat("MassPoint Spacing", &netInfo.spacing, 0.05f, 1.0f);
            
        if (reloadNet) init();
        
        ImGui::Separator();
    }
    
    ImGui::SliderFloat("Timestep", &timestep, 0.001f, 0.02f);

    ImGui::Checkbox("Pause (Space to toggle)", &pause);

    if (ImGui::Button("Drop Sphere") && !pause) {
        spheres.push_back(
            RigidBody(glm::vec3(0, 0, 4), glm::vec3(0), glm::vec3(0.5),
                glm::vec3(0), glm::vec3(0), 0.8f,
                Inertia::getInertiaTensor(Inertia::SOLID_SPHERE, 0.8f, 0.5f))
        );
    }

    ImGui::IsKeyReleased(ImGuiKey_Space) && (pause = !pause);
}

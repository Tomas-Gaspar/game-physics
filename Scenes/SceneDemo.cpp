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

        CollisionInfo info = { false };
        if (spheres[i].getPosition().x - spheres[i].getScale().x < -netInfo.length / 2.0f
            || spheres[i].getPosition().x + spheres[i].getScale().x > netInfo.length / 2.0f)
        {
            info.isColliding = true;
            info.normalWorld = glm::vec3(spheres[i].getPosition().x < 0 ? 1 : -1, 0, 0);
            info.collisionPointWorld = spheres[i].getPosition() - info.normalWorld * spheres[i].getScale().x;
            info.depth = spheres[i].getScale().x - std::abs(spheres[i].getPosition().x - (spheres[i].getPosition().x < 0 ? -netInfo.length / 2.0f : netInfo.length / 2.0f));
        }
        if (spheres[i].getPosition().y - spheres[i].getScale().x < -netInfo.width / 2.0f
            || spheres[i].getPosition().y + spheres[i].getScale().x > netInfo.width / 2.0f)
        {
            info.isColliding = true;
            info.normalWorld = glm::vec3(0, spheres[i].getPosition().y < 0 ? 1 : -1, 0);
            info.collisionPointWorld = spheres[i].getPosition() - info.normalWorld * spheres[i].getScale().x;
            info.depth = spheres[i].getScale().x - std::abs(spheres[i].getPosition().y - (spheres[i].getPosition().y < 0 ? -netInfo.width / 2.0f : netInfo.width / 2.0f));
        }

        if (info.isColliding) {
            spheres[i].collideWithStatic(info);
            spheres[i].setPosition(spheres[i].getPosition() + info.normalWorld * (info.depth + 0.001f));
        }

    }
    net.checkSphereCollisions(spheres);
}

void SceneDemo::onDraw(Renderer &renderer) {
    renderer.drawWireCube(glm::vec3(0), glm::vec3(netInfo.length, netInfo.width, 5), glm::vec3(1));

    static glm::vec4 colors[4] = { glm::vec4(1,0,0,1), glm::vec4(0,1,0,1), glm::vec4(0,0,1,1), glm::vec4(1,1,0,1) };
    for (size_t i = 0; i < spheres.size(); i++) {
        if (selectedSphere == i + 1)
            renderer.drawSphere(spheres[i].getPosition(), spheres[i].getScale().x, glm::vec4(1));
        else 
            renderer.drawSphere(spheres[i].getPosition(), spheres[i].getScale().x, colors[i % 4]);
    }

    net.draw(renderer);

    camMatrix = renderer.camera.viewMatrix;
}

void SceneDemo::onGUI() {
    if (ImGui::CollapsingHeader("Net Settings", ImGuiTreeNodeFlags_DefaultOpen)){
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.8f, 0.0f, 1.0f));
        ImGui::TextWrapped("Warning: Large net sizes may lead to high memory usage and crashes.");
        ImGui::PopStyleColor();
        
        bool reloadNet = false;
        reloadNet |= ImGui::Combo("Integration Method", &integrator, "Euler\0Midpoint\0");
        reloadNet |= ImGui::SliderInt2("Net Size", &netInfo.width, 1, 50);
        reloadNet |= ImGui::SliderFloat("MassPoint Spacing", &netInfo.spacing, 0.05f, 1.0f);
            
        if (reloadNet) init();
        
        ImGui::Separator();
    }
    
    ImGui::SliderFloat("Timestep", &timestep, 0.001f, 0.02f);

    if (ImGui::Button("Drop Sphere") && !pause) {
        glm::vec2 offset = glm::vec2((static_cast <float> (rand()) / static_cast <float> (RAND_MAX) - 0.5f) * (netInfo.length - sphereRadius),
                                     (static_cast <float> (rand()) / static_cast <float> (RAND_MAX) - 0.5f) * netInfo.width - sphereRadius);
        spheres.push_back(
            RigidBody(glm::vec3(offset[0], offset[1], 5), glm::vec3(0), glm::vec3(sphereRadius),
                glm::vec3(0), glm::vec3(0), 0.8f*sphereRadius/0.5f,
                Inertia::getInertiaTensor(Inertia::SOLID_SPHERE, 0.8f*sphereRadius/0.5f, sphereRadius))
        );
    }
    
    ImGui::SameLine();

    ImGui::SetNextItemWidth(140);
    ImGui::SliderFloat("Radius", &sphereRadius, 0.1f, 2.0f);
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Small spheres may fit through the net!");
    }

    static std::vector<std::string> sphereLabels;
    sphereLabels.clear();
    sphereLabels.push_back("##");

    for (size_t i = 0; i < spheres.size(); i++) {
        sphereLabels.push_back(std::to_string(i));
    }

    if (ImGui::BeginCombo("Sphere to Apply Force", sphereLabels[selectedSphere].c_str())) {
        for (size_t i = 0; i < sphereLabels.size(); i++) {
            bool isSelected = (selectedSphere == i);
            if (ImGui::Selectable(sphereLabels[i].c_str(), isSelected))
                selectedSphere = i;
            if (isSelected)
                ImGui::SetItemDefaultFocus();
        }

        ImGui::EndCombo();
    }

    if (selectedSphere > 0)
    {
        RigidBody &body = spheres[selectedSphere - 1];
        if (ImGui::IsMouseDown(ImGuiMouseButton_Right))
        {
            auto drag = ImGui::GetMouseDragDelta(1);
            if (!(drag.x == 0 && drag.y == 0))
            {
                auto dx = drag.x * glm::vec3(inverse(camMatrix) * glm::vec4(1, 0, 0, 0));
                auto dy = -drag.y * glm::vec3(inverse(camMatrix) * glm::vec4(0, 1, 0, 0));

                body.applyForce({(dx + dy), body.getPosition()});
            }

            ImGui::ResetMouseDragDelta(1);
        }
    }

    ImGui::Checkbox("Pause (Space to toggle)", &pause);
    ImGui::IsKeyReleased(ImGuiKey_Space) && (pause = !pause);
}

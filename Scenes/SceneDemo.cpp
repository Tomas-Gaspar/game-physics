#include "SceneDemo.h"
#include "Inertia.h"
#include "imgui.h"

void SceneDemo::init() {
    pause = true;
    cloth = Cloth(clothInfo.width, clothInfo.length, clothInfo.spacing);

    sphere = RigidBody(glm::vec3(0, 0, 4), glm::vec3(0), glm::vec3(0.5),
        glm::vec3(0), glm::vec3(0), 10.0f, 
        Inertia::getInertiaTensor(Inertia::SOLID_SPHERE, 10.0f, 0.5f));
}

void SceneDemo::simulateStep() {
    if (pause) return;

    if (integrator == 0) cloth.integrateEuler(timestep);
    else cloth.integrateMidpoint(timestep);

    sphere.integrate(timestep);
    sphere.clearForces();
    sphere.applyForce({glm::vec3(0, 0, -9.81f) * sphere.getMass(), sphere.getPosition()});

    cloth.checkSphereCollision(sphere);
}

void SceneDemo::onDraw(Renderer &renderer) {
    renderer.drawWireCube(glm::vec3(0), glm::vec3(5), glm::vec3(1));

    renderer.drawSphere(sphere.getPosition(), sphere.getScale().x, glm::vec4(1, 0, 0, 1));

    cloth.draw(renderer);
}

void SceneDemo::onGUI() {
    if (ImGui::CollapsingHeader("Cloth Settings", ImGuiTreeNodeFlags_DefaultOpen)){
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.8f, 0.0f, 1.0f));
        ImGui::TextWrapped("Warning: Large cloth sizes may lead to high memory usage and crashes.");
        ImGui::PopStyleColor();
        
        bool reloadCloth = false;
        reloadCloth |= ImGui::Combo("Integration Method", &integrator, "Euler\0Midpoint\0");
        reloadCloth |= ImGui::SliderInt2("Cloth Size", &clothInfo.width, 1, 100);
        reloadCloth |= ImGui::SliderFloat("MassPoint Spacing", &clothInfo.spacing, 0.05f, 1.0f);
            
        if (reloadCloth) init();
        
        ImGui::Separator();
    }
    
    ImGui::SliderFloat("Timestep", &timestep, 0.001f, 0.02f);

    ImGui::Checkbox("Pause (Space to toggle)", &pause);
    ImGui::IsKeyReleased(ImGuiKey_Space) && (pause = !pause);
}

#include "Scene.h"
#include "RigidBody.h"

class Scene4 : public Scene
{
public:
    void init() override;
    void simulateStep() override;
    void onDraw(Renderer &renderer) override;
    void onGUI() override;

private:
    std::vector<RigidBody> bodies;
    std::vector<glm::mat4> walls;

    float timestep = 0.01f;
    int selectedObject = -1;
    glm::mat4 camMatrix = glm::mat4(1);
};
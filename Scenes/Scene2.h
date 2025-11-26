#include "Scene.h"
#include "RigidBody.h"

class Scene2 : public Scene
{
public:
    void init() override;
    void simulateStep() override;
    void onDraw(Renderer &renderer) override;
    void onGUI() override;

private:
    RigidBody body;
    std::vector<Force> forces;

    float timestep = 0.01f;
    glm::mat4 camMatrix;
};
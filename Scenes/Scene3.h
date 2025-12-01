#include "Scene.h"
#include "RigidBody.h"

class Scene3 : public Scene
{
public:
    void init() override;
    void simulateStep() override;
    void onDraw(Renderer &renderer) override;
    void onGUI() override;

private:
    RigidBody bodyA, bodyB;

    float timestep = 0.01f;
};
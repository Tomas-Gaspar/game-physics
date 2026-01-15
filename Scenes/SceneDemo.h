#include "Scene.h"
#include "Net.h"
#include "RigidBody.h"

class SceneDemo : public Scene
{
public:
    void init() override;
    void simulateStep() override;
    void onDraw(Renderer &renderer) override;
    void onGUI() override;

private:
    float timestep = 0.005f;
    int integrator = 1;
    bool pause = true;
    float sphereRadius = 0.5f;
    size_t selectedSphere = 0;
    struct NetInfo {
        int width = 5;
        int length = 5;
        float spacing = 0.1f;
    } netInfo;
    glm::mat4 camMatrix = glm::mat4(1);

    Net net = Net(netInfo.width, netInfo.length, netInfo.spacing);
    std::vector<RigidBody> spheres;
};
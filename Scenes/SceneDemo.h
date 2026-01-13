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
    struct NetInfo {
        int width = 5;
        int length = 5;
        float spacing = 0.1f;
    } netInfo;

    Net net = Net(netInfo.width, netInfo.length, netInfo.spacing);
    std::vector<RigidBody> spheres;
};
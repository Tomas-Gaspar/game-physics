#include "Scene.h"
#include "Cloth.h"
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
    struct ClothInfo {
        int width = 5;
        int length = 5;
        float spacing = 0.1f;
    } clothInfo;

    Cloth cloth = Cloth(clothInfo.width, clothInfo.length, clothInfo.spacing);
    RigidBody sphere;
};
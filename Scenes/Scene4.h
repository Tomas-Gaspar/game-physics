#include "Scene.h"
#include "TemperatureGrid.h"

class Scene4 : public Scene
{
private:
    TemperatureGrid grid = TemperatureGrid(0, 0, {{}});

    int useImplicitEuler = false;
    float timestep = 0.01f;
    float diffusionCoefficient = 0.1f;
    bool pause = true;
    std::pair<int, int> resolution = {16, 16};
    std::pair<int, int> domain = {1, 1};
    float tempClickValue = 50.0f;

public:
    void init() override;
    void simulateStep() override;
    void onDraw(Renderer &renderer) override;
    void onGUI() override;
};
#include "Scene.h"
#include "TemperatureGrid.h"

class Scene2 : public Scene
{
private:
    TemperatureGrid grid = TemperatureGrid(0, 0, {{}});

    float timestep = 0.01f;
    float diffusionCoefficient = 0.1f;
    bool pause = true;

public:
    void init() override;
    void simulateStep() override;
    void onDraw(Renderer &renderer) override;
    void onGUI() override;
};
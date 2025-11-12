#include "Scene.h"
#include <memory>
#include "Point.h"
#include "Spring.h"

class Scene4 : public Scene
{
public:

    virtual void init() override;
    virtual void simulateStep() override;
    virtual void onDraw(Renderer &renderer) override;
    virtual void onGUI() override;

private:
    float timestep = 0.005f;
    int integrator = 0;
    bool pause = true;
    int selectedPoint = -1;
    glm::mat4 camMatrix = glm::mat4(1);
    int roomSize = 5;

    std::vector<Point> points;
    std::vector<Spring> springs;
};
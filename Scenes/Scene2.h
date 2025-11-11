#include "Scene.h"
#include <memory>
#include "Point.h"
#include "Spring.h"

class Scene2 : public Scene
{
public:

    virtual void init() override;
    virtual void simulateStep() override;
    virtual void onDraw(Renderer &renderer) override;
    virtual void onGUI() override;

private:
    float timestep = 0.005f;

    Point p0, p1;
    std::unique_ptr<Spring> spring;
};
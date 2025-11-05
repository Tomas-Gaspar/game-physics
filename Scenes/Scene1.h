#include "Scene.h"
#include "Point.h"

class Scene1 : public Scene
{
public:
    void init() override;

    void printPoint(const Point point, const std::string label);
};
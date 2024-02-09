
#include <vector>

#include <rdr/renderer.h>
#include <scn/scene.h>

struct rdrImpl;

struct scnImpl
{
    scnImpl();
    ~scnImpl();
    void update(float deltaTime, rdrImpl* renderer);

    void showImGuiControls();

private:
    double time = 0.0;
    std::vector<rdrVertex> vertices;
    float scale = 1.f;

    float _translation = 0.f;
    float _rotation = 0.f;
    float _scaling = 0.5f;

    bool proportional = false;

    float3 translation = { 0.f , 0.f , 2.f };
    float3 rotation = { 0.f, 0.f, 0.f };
    float3 scaling = { 0.5f, 0.5f, 0.5f };
};
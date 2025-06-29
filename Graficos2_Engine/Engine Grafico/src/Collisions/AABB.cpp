#include "AABB.h"

using namespace Engine;

AABB::AABB() : BoundingVolume()
{
}

AABB::AABB(glm::vec3& min, glm::vec3& max) : BoundingVolume()
{
    UpdateAABB(min, max);
    //this->min = min;
    //this->max = max;
    //_center = (max + min) * 0.5f;
    //_extents = glm::vec3(max.x - _center.x, max.y - _center.y, max.z - _center.z);
}

AABB::AABB(glm::vec3& inCenter, float iI, float iJ, float iK) : BoundingVolume()
{
    _center = inCenter;
    _extents = glm::vec3(iI, iJ, iK);
}

AABB::~AABB()
{
    if (_globalAABB != NULL)
    {
        delete _globalAABB;
        _globalAABB = NULL;
    }
}

bool AABB::IsOnFrustum(Frustrum& camFrustum, Entity2D* mesh)
{
    glm::vec3 globalCenter{mesh->model.trs * glm::vec4(_center, 1.0f)};

    glm::vec3 right = mesh->transform.right * _extents.x;
    glm::vec3 up = mesh->transform.up * _extents.y;
    glm::vec3 forward = mesh->transform.forward * _extents.z;

    float newIi = std::abs(glm::dot(glm::vec3{1.f, 0.f, 0.f}, right)) +
        std::abs(glm::dot(glm::vec3{1.f, 0.f, 0.f}, up)) +
        std::abs(glm::dot(glm::vec3{1.f, 0.f, 0.f}, forward));

    float newIj = std::abs(glm::dot(glm::vec3{0.f, 1.f, 0.f}, right)) +
        std::abs(glm::dot(glm::vec3{0.f, 1.f, 0.f}, up)) +
        std::abs(glm::dot(glm::vec3{0.f, 1.f, 0.f}, forward));

    float newIk = std::abs(glm::dot(glm::vec3{0.f, 0.f, 1.f}, right)) +
        std::abs(glm::dot(glm::vec3{0.f, 0.f, 1.f}, up)) +
        std::abs(glm::dot(glm::vec3{0.f, 0.f, 1.f}, forward));

    AABB globalAABB(globalCenter, newIi, newIj, newIk);

    return (globalAABB.IsOnOrForwardPlan(&camFrustum.leftFace) &&
        globalAABB.IsOnOrForwardPlan(&camFrustum.rightFace) &&
        globalAABB.IsOnOrForwardPlan(&camFrustum.topFace) &&
        globalAABB.IsOnOrForwardPlan(&camFrustum.bottomFace) &&
        globalAABB.IsOnOrForwardPlan(&camFrustum.nearFace) &&
        globalAABB.IsOnOrForwardPlan(&camFrustum.farFace));
}

bool AABB::IsOnFrustum(Frustrum& camFrustum, glm::mat4 worldModel)
{
    AABB actualVolume = GetGlobalAABBWithMatrix(worldModel);

    return (actualVolume.IsOnOrForwardPlan(&camFrustum.leftFace) &&
        actualVolume.IsOnOrForwardPlan(&camFrustum.rightFace) &&
        actualVolume.IsOnOrForwardPlan(&camFrustum.topFace) &&
        actualVolume.IsOnOrForwardPlan(&camFrustum.bottomFace) &&
        actualVolume.IsOnOrForwardPlan(&camFrustum.nearFace) &&
        actualVolume.IsOnOrForwardPlan(&camFrustum.farFace));
}

bool AABB::IsOnBSP(std::vector<Plane*> planes, Entity2D* mesh)
{
    glm::vec3 globalCenter{mesh->model.trs * glm::vec4(_center, 1.0f)};

    glm::vec3 right = mesh->transform.right * _extents.x;
    glm::vec3 up = mesh->transform.up * _extents.y;
    glm::vec3 forward = mesh->transform.forward * _extents.z;

    float newIi = std::abs(glm::dot(glm::vec3{1.f, 0.f, 0.f}, right)) +
        std::abs(glm::dot(glm::vec3{1.f, 0.f, 0.f}, up)) +
        std::abs(glm::dot(glm::vec3{1.f, 0.f, 0.f}, forward));

    float newIj = std::abs(glm::dot(glm::vec3{0.f, 1.f, 0.f}, right)) +
        std::abs(glm::dot(glm::vec3{0.f, 1.f, 0.f}, up)) +
        std::abs(glm::dot(glm::vec3{0.f, 1.f, 0.f}, forward));

    float newIk = std::abs(glm::dot(glm::vec3{0.f, 0.f, 1.f}, right)) +
        std::abs(glm::dot(glm::vec3{0.f, 0.f, 1.f}, up)) +
        std::abs(glm::dot(glm::vec3{0.f, 0.f, 1.f}, forward));

    AABB globalAABB(globalCenter, newIi, newIj, newIk);

    return (globalAABB.IsOnOrForwardPlan(planes[0]) /* &&
		globalAABB.IsOnOrForwardPlan(planes[1]) &&
		globalAABB.IsOnOrForwardPlan(planes[2])*/);
}

void AABB::GenerateGlobalAABB(Entity2D* mesh)
{
    glm::vec3 globalCenter{mesh->model.trs * glm::vec4(_center, 1.0f)};

    glm::vec3 right = mesh->transform.right * _extents.x;
    glm::vec3 up = mesh->transform.up * _extents.y;
    glm::vec3 forward = mesh->transform.forward * _extents.z;

    float newIi = std::abs(glm::dot(glm::vec3{1.f, 0.f, 0.f}, right)) +
        std::abs(glm::dot(glm::vec3{1.f, 0.f, 0.f}, up)) +
        std::abs(glm::dot(glm::vec3{1.f, 0.f, 0.f}, forward));

    float newIj = std::abs(glm::dot(glm::vec3{0.f, 1.f, 0.f}, right)) +
        std::abs(glm::dot(glm::vec3{0.f, 1.f, 0.f}, up)) +
        std::abs(glm::dot(glm::vec3{0.f, 1.f, 0.f}, forward));

    float newIk = std::abs(glm::dot(glm::vec3{0.f, 0.f, 1.f}, right)) +
        std::abs(glm::dot(glm::vec3{0.f, 0.f, 1.f}, up)) +
        std::abs(glm::dot(glm::vec3{0.f, 0.f, 1.f}, forward));

    _globalAABB = new AABB(globalCenter, newIi, newIj, newIk);

    //AABB globalAABB(globalCenter, newIi, newIj, newIk);
}

AABB* AABB::GetGlobalAABB()
{
    return _globalAABB;
}

AABB AABB::GetGlobalAABBWithMatrix(glm::mat4 matrix)
{
    glm::vec3 globalCenter{matrix * glm::vec4(_center, 1.f)};

    glm::vec3 right = matrix[0] * _extents.x;
    glm::vec3 up = matrix[1] * _extents.y;
    glm::vec3 forward = matrix[2] * _extents.z;

    float newIi = std::abs(glm::dot(glm::vec3{1.f, 0.f, 0.f}, right)) +
        std::abs(glm::dot(glm::vec3{1.f, 0.f, 0.f}, up)) +
        std::abs(glm::dot(glm::vec3{1.f, 0.f, 0.f}, forward));

    float newIj = std::abs(glm::dot(glm::vec3{0.f, 1.f, 0.f}, right)) +
        std::abs(glm::dot(glm::vec3{0.f, 1.f, 0.f}, up)) +
        std::abs(glm::dot(glm::vec3{0.f, 1.f, 0.f}, forward));

    float newIk = std::abs(glm::dot(glm::vec3{0.f, 0.f, 1.f}, right)) +
        std::abs(glm::dot(glm::vec3{0.f, 0.f, 1.f}, up)) +
        std::abs(glm::dot(glm::vec3{0.f, 0.f, 1.f}, forward));

    _globalAABB = new AABB(globalCenter, newIi, newIj, newIk);

    AABB globalAABB(globalCenter, newIi, newIj, newIk);

    return globalAABB;
}

bool AABB::IsOnOrForwardPlan(Plane& plane)
{
    float r = _extents.x * std::abs(plane.GetNormal().x) + _extents.y * std::abs(plane.GetNormal().y) + _extents.z *
        std::abs(plane.GetNormal().z);

    return -r <= plane.GetDistanceToPoint(_center);
}

bool AABB::IsOnOrForwardPlan(Plane* plane)
{
    //Add each extent, normalized by plane
    float radius =
        _extents.x * std::abs(plane->GetNormal().x) + //add x if normal has X
        _extents.y * std::abs(plane->GetNormal().y) + //add y if normal has Y
        _extents.z * std::abs(plane->GetNormal().z); //add z if normal has Z

    //This is the same as dist - radius <= 0
    //Which means, if dist from plane to AABB center is less than radius,
    //then the AABB is on or forward of the plane
    return -radius <= plane->GetDistanceToPoint(_center);
    return plane->GetDistanceToPoint(_center) - radius <= 0;
}

bool AABB::IsOnOrForwardPlan(Plane plane)
{
    float r = _extents.x * std::abs(plane.GetNormal().x) + _extents.y * std::abs(plane.GetNormal().y) + _extents.z *
        std::abs(plane.GetNormal().z);

    return -r <= plane.GetDistanceToPoint(_center);
}

bool AABB::IsOnOrBackwardPlan(Plane* plane)
{
    float r = _extents.x * std::abs(plane->GetNormal().x) + _extents.y * std::abs(plane->GetNormal().y) + _extents.z *
        std::abs(plane->GetNormal().z);

    return -r >= plane->GetSignedDistanceToPlane(_center);
}

glm::vec3 AABB::GetCenter()
{
    return _center;
}

glm::vec3 AABB::GetExtents()
{
    return _extents;
}

void AABB::UpdateAABB(glm::vec3 min, glm::vec3 max)
{
    this->min = min;
    this->max = max;
    _center = glm::vec3((max + min) * .5f);
    _extents = glm::vec3(max.x - _center.x, max.y - _center.y, max.z - _center.z);
}

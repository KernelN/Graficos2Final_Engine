#include "BSPAlgorithm.h"

using namespace Engine;

BSPAlgorithm::BSPAlgorithm()
{
    _isSameSign = false;
}

BSPAlgorithm::~BSPAlgorithm()
{
    if (!_planes.empty())
    {
        for (auto* plane : _planes)
        {
            if (plane != NULL)
            {
                delete plane;
                plane = NULL;
            }
        }
        _planes.clear();
    }

    if (!_nodes.empty())
    {
        for (auto* model : _nodes)
        {
            if (model != NULL)
            {
                delete model;
                model = NULL;
            }
        }
        _nodes.clear();
    }

    if (!_planeModel.empty())
    {
        for (auto* planeM : _planeModel)
        {
            if (planeM != NULL)
            {
                delete planeM;
                planeM = NULL;
            }
        }
        _planeModel.clear();
    }

    if (_aabb != NULL)
    {
        delete _aabb;
        _aabb = NULL;
    }
}

void BSPAlgorithm::BSP()
{
    for (int i = 0; i < _nodes.size(); i++)
    {
        CheckBSP(_nodes[i]);
    }
}

//Recursive method
void BSPAlgorithm::CheckBSP(Node* node)
{
    node->SetCanDraw(true);

    //Check every plane
    //If the node is NOT on the forward of the plane, stop drawing it and stop checking
    for (int i = 0; i < _planes.size(); i++)
    {
        //bool objOnForw = _planes[i]->GetSide(node->GetPosFromTransformMatrix());
        bool objOnForw = node->GetVolume()->GetGlobalAABBWithMatrix(node->GetModel())
                                                        .IsOnOrForwardPlan(_planes[i]);
        bool camOnForw = _planes[i]->GetSide(_camera->transform.position); 
        if (objOnForw != camOnForw)
        {
            node->SetCanDraw(false);
            break;
        }
    }
}

void BSPAlgorithm::CheckCameraWithPlanes()
{
    //Flip each plane to always look at camera
    //This is made to make sure objects only stop drawing once ALL AABB is in the other side
    //Without flip, it would always check the extent, regardless of camera pos
    for (int i = 0; i < _planes.size(); i++)
    {
        if (!_planes[i]->GetSide(_camera->transform.position))
            _planes[i]->Flip();
    }
}

void BSPAlgorithm::AddPlane(std::vector<Node*> planes)
{
    _planeModel = planes;
    for (int i = 0; i < planes.size(); i++)
    {
        glm::vec3 planeNormal = glm::normalize(_planeModel[i]->GetForwardConst());
        Plane* bspPlane = new Plane(_planeModel[i]->GetPos(), planeNormal);
        _planes.push_back(bspPlane);
    }
}

void BSPAlgorithm::InitPlanes(Renderer* renderer)
{
    for (int i = 0; i < _planeModel.size(); i++)
    {
        _planeModel[i]->Init(renderer);
    }
}

void BSPAlgorithm::AddNode(Node* node)
{
    //Add node and all its children to node list
    _nodes.push_back(node);
    if (!node->GetChildrens().empty())
    {
        vector<Node*> children = node->GetChildrens();
        for (int i = 0; i < children.size(); i++)
            _nodes.push_back(children[i]);
    }
}

void BSPAlgorithm::AddCamera(Camera* camera)
{
    _camera = camera;
}

void BSPAlgorithm::DrawPlanes(Shader& shader)
{
    for (int i = 0; i < _planeModel.size(); i++)
    {
        _planeModel[i]->DrawPlane(shader);
    }
}

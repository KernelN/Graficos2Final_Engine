#include "game.h"

float speed = 10.0f;
float rotSpeed = 80.0f;
float movementSpeed = 5.0f;

using namespace std;
using namespace Engine;

glm::vec3 pointLightPositions[4] = {
    glm::vec3(15, 0, 15),
    glm::vec3(15, 0, -15),
    glm::vec3(-15, 0, 15),
    glm::vec3(-15, 0, -15),
};

glm::vec3 direction = glm::vec3(0.0f);
glm::vec3 scale = glm::vec3(0.0f);
glm::vec3 rot = glm::vec3(0.0f);

Game::Game()
{
}

Game::~Game()
{
    if (_floor != NULL)
    {
        delete _floor;
        _floor = NULL;
    }
    if (_cube != NULL)
    {
        delete _cube;
        _cube = NULL;
    }
    for (int i = 0; i < 4; i++)
    {
        if (_light[i] != NULL)
        {
            delete _light[i];
            _light[i] = NULL;
        }
    }
    if (_scene != NULL)
    {
        delete _scene;
        _scene = NULL;
    }
    if (_dirLight != NULL)
    {
        delete _dirLight;
        _dirLight = NULL;
    }
    if (_spotLight != NULL)
    {
        delete _spotLight;
        _spotLight = NULL;
    }
    if (_model1 != NULL)
    {
        delete _model1;
        _model1 = NULL;
    }

    for (int i = 0; i < 3; i++)
    {
        if (_bspPlanes[i] != NULL)
        {
            delete _bspPlanes[i];
            _bspPlanes[i] = NULL;
        }
    }

    if (_bsp != NULL)
    {
        delete _bsp;
        _bsp = NULL;
    }
}

void Game::InitGame()
{
    _camera->SetCameraMode(CamMode::firstPerson);
    input.SetMouseLock(true);
    
    _floor = new Shape(Type::cube, GetRenderer(), basicShader, MaterialType::white_plastic);
    _cube = new Shape(Type::cube, GetRenderer(), basicShader, MaterialType::esmerald);

    _dirLight = new Light(GetRenderer(), basicShader, LightType::directional);
    _spotLight = new Light(GetRenderer(), basicShader, LightType::spot);

    for (int i = 0; i < 4; i++)
    {
        _light[i] = new Light(GetRenderer(), basicShader, LightType::point);
        _light[i]->Init();
        _light[i]->SetPosition(pointLightPositions[i]);
    }

    string modelpath = "res/models/bspScene.fbx";
    _scene = new ModelInstance(modelpath, basicShader, GetRenderer());

    modelpath = "res/KayKit_HalloweenBits_1.0_FREE/Assets/fbx/coffin.fbx";
    _model1 = new ModelInstance(modelpath, basicShader, GetRenderer());
    _Model1Node = _model1->GetRootNode()->GetChildrenWithName("coffin");
    _Model1Node->Init(GetRenderer(), basicShader);
    _floor->Init();
    _cube->Init();

    _dirLight->Init();

    _spotLight->Init();
    _spotLight->transform.position = glm::vec3(0, 5, 0);
    _spotLight->SetDirection(glm::vec3(0, -1, -.1f));
    _spotLight->SetColor(2, 0, 0);

    _floor->Color(0, 0, 0);
    _floor->transform.position = glm::vec3(0, -5, 0);
    _floor->transform.scale = glm::vec3(30, .5f, 30);

    _cube->Color(0, 0, 0);
    _cube->transform.position = glm::vec3(0, 0, 0);
    _cube->transform.scale = glm::vec3(2.5f, 2.5f, 2.5f);

    //BSP
    _bsp = new BSPAlgorithm();
    _bsp->AddNode(_Model1Node);

    //Add camera to bsp
    _bsp->AddCamera(_camera);

    //Add planes to bsp
    std::cout << "Get planes loaded: " << _scene->GetPlanesLoaded().size() << std::endl;
    _bsp->AddPlane(_scene->GetPlanesLoaded());

    _bsp->InitPlanes(GetRenderer());
}

void Game::PlayerInputs()
{
    float cSpeed = speed * time.GetDeltaTime();

    // Mouse lock/unlock
    if (input.GetMouseButton(MouseButtons::LEFT_MOUSE_BUTTON))
        input.SetMouseLock(true);
    if (input.GetKey(KeyCode::ESCAPE))
        input.SetMouseLock(false);

    if (!input.IsMouseLocked()) return;

    //Rotate camera
    float cRotSpeed = rotSpeed * time.GetDeltaTime();
    glm::vec2 mouseDelta = input.GetMouseDelta();
    if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f)
    {
        if (_camera->GetCameraMode() == CamMode::firstPerson)
        {
            _camera->RotateYaw(mouseDelta.x * cRotSpeed);
            _camera->RotatePitch(-mouseDelta.y * cRotSpeed);
        }
        else
            _camera->RotateAroundTarget(mouseDelta.x * cRotSpeed);
        _camera->UpdateRotation();
    }    

    //Move camera
    if (input.GetKey(KeyCode::W))
        _camera->transform.position += cSpeed * _camera->GetCameraFront();
    if (input.GetKey(KeyCode::S))
        _camera->transform.position -= cSpeed * _camera->GetCameraFront();
    if (input.GetKey(KeyCode::A))
        _camera->transform.position -= cSpeed *
            normalize(glm::cross(_camera->GetCameraFront(), _camera->GetCameraUp()));
    if (input.GetKey(KeyCode::D))
        _camera->transform.position += cSpeed *
            normalize(glm::cross(_camera->GetCameraFront(), _camera->GetCameraUp()));

    //Move Staff
    float cMoveSpeed = movementSpeed * time.GetDeltaTime();
    if (input.GetKey(KeyCode::UP))
        //_spotLight->transform.position += cMoveSpeed * glm::vec3(0.0f, 0.0f, 1.0f);
        _Model1Node->Translate(cMoveSpeed * _Model1Node->GetForwardConst());
    if (input.GetKey(KeyCode::DOWN))
        //_spotLight->transform.position -= cMoveSpeed * glm::vec3(0.0f, 0.0f, 1.0f);
        _Model1Node->Translate(-cMoveSpeed * _Model1Node->GetForwardConst());
    if (input.GetKey(KeyCode::LEFT))
        //_spotLight->transform.position -= cMoveSpeed * glm::vec3(1.0f, 0.0f, 0.0f);
        _Model1Node->Translate(-cMoveSpeed * glm::cross(_Model1Node->GetForwardConst(), _Model1Node->GetUpConst()));
    if (input.GetKey(KeyCode::RIGHT))
        //_spotLight->transform.position += cMoveSpeed * glm::vec3(1.0f, 0.0f, 0.0f);
        _Model1Node->Translate(cMoveSpeed * glm::cross(_Model1Node->GetForwardConst(), _Model1Node->GetUpConst()));
    if (input.GetKey(KeyCode::Q))
        _Model1Node->Rotate(0.0f, glm::radians(cRotSpeed), 0.0f);
    if (input.GetKey(KeyCode::E))
        _Model1Node->Rotate(0.0f, glm::radians(-cRotSpeed), 0.0f);
}

void Game::UpdateGame()
{
    PlayerInputs();

    camFrustum = _camera->CreateFrustumFromCamera(1280.0f / 720.0f, glm::radians(43.0f), 0.1f, 100.0f);

    _camera->SetLookAt();
    _camera->UpdateVectors();
    //_camera->UpdateRotation();
    //_camera->FollowTarget(_Model1Node->GetPos());
    //_camera->SetLookAt(_camera->GetCameraFront());

    _bsp->CheckCameraWithPlanes();
    _bsp->BSP();

    _Model1Node->UpdateNode(camFrustum);
    _Model1Node->Draw(camFrustum);

    _camera->Draw(basicShader);

    _floor->Draw();
    //_cube->Draw();

    _dirLight->DrawDirectionalLight();
    _spotLight->DrawSpotLight();

    for (int i = 0; i < 4; i++)
        _light[i]->DrawPointLight(i);

    _bsp->DrawPlanes(basicShader);
}

void Game::UnloadGame()
{
    if (_floor != NULL)
    {
        delete _floor;
        _floor = NULL;
    }
    if (_cube != NULL)
    {
        delete _cube;
        _cube = NULL;
    }
    for (int i = 0; i < 4; i++)
    {
        if (_light[i] != NULL)
        {
            delete _light[i];
            _light[i] = NULL;
        }
    }

    if (_dirLight != NULL)
    {
        delete _dirLight;
        _dirLight = NULL;
    }
    if (_spotLight != NULL)
    {
        delete _spotLight;
        _spotLight = NULL;
    }
    if (_scene != NULL)
    {
        delete _scene;
        _scene = NULL;
    }
    if (_bsp != NULL)
    {
        delete _bsp;
        _bsp = NULL;
    }
}
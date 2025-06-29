#ifndef GAME_H
#define GAME_H

#include "../../Engine Grafico/src/BaseGame/BaseGame.h"
#include <string>
#include <vector>

using namespace Engine;

class Vector2 {
	int x;
	int y;
};

class Game : public BaseGame {
private:
	float _time = 0;

	Vector2 shapePos;
	Shape* _floor = NULL;
	Shape* _cube = NULL;

	Light* _light[4] = { NULL, NULL, NULL, NULL };
	Light* _dirLight = NULL;
	Light* _spotLight = NULL;

	ModelInstance* _scene = NULL;
	ModelInstance* _model1 = NULL;
	Node* _Model1Node;
	Node* _bspPlanes[4] = { NULL, NULL, NULL, NULL };
	BSPAlgorithm* _bsp = NULL;
	Frustrum camFrustum;
	//Plane _planes[3];

public:

	Game();
	~Game();

	void PlayerInputs();

	void HandleThirdPersonModelMovement();
	void HandleThirdPersonCameraMovement();
	void HandleFirstPersonCameraMovement();
	void HandleLightState();
	void HandleCamModeSwap();

	void InitGame() override;
	void UpdateGame() override;
	void UnloadGame() override;
};
#endif // !GAME_H
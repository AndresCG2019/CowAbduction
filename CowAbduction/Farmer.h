#pragma once
#include"SFML\Graphics.hpp"

using namespace sf;

class Farmer : public RectangleShape
{
public:
	float initPosX = 0.f;
	float initPosY = 0.f;
	int shootCoolDownSeconds = 1;

	Clock shootTimer;

	bool movingRight = true;

	Farmer(Vector2f sizeParam);

	void SetInitialPosition(float x, float y);

	void Roam(float dt);
};

#pragma once
#include"SFML\Graphics.hpp"

using namespace sf;

class Farmer : public RectangleShape
{
public:
	float initPosX = 0.f;
	float initPosY = 0.f;

	int abductionMeter = 0;
	int abductionMeterMax = 100;

	bool movingRight = true;

	Farmer(Vector2f sizeParam);

	void SetInitialPosition(float x, float y);

	void Roam(float dt);
};

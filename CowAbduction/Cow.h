#pragma once
#include"SFML\Graphics.hpp"

using namespace sf;

class Cow : public RectangleShape
{
public:
	float initPosX = 0.f;
	float initPosY = 0.f;
	
	int abductionMeter = 0;
	int abductionMeterMax = 100;

	bool movingRight = true;
	bool isMetalCow = true;

	Cow(Vector2f sizeParam);

	void SetInitialPosition(float x, float y);

	void Roam(float dt);
};

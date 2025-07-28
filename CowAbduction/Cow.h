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
	bool hidden = false;

	//Constructor simple de la clase Cow
	Cow(Vector2f sizeParam);

	//Constructor mas completo que permite especificar la textura y si es MetalCow o no
	Cow(Vector2f sizeParam, bool isMetalCow, Texture& texture);

	void SetInitialPosition(float x, float y);

	void Roam(float dt);
};

#pragma once
#include"SFML\Graphics.hpp"

using namespace sf;

// Clase utilizada para representar elementos genericos del mapa como arboles, arbustos, casas, etc.
class Prop : public RectangleShape
{
public:
	float initPosX = 0.f;
	float initPosY = 0.f;

	Prop(Vector2f sizeParam, Texture& texture);

	void SetInitialPosition(float x, float y);
};

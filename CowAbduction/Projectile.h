#pragma once
#include"SFML\Graphics.hpp"

using namespace sf;

class Projectile : public RectangleShape
{
public:
	Vector2f direction;

	Projectile(Vector2f sizeParam);
};

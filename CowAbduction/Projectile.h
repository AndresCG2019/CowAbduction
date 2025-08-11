#pragma once
#include"SFML\Graphics.hpp"

using namespace sf;

class Projectile : public Sprite
{
public:
	Vector2f direction;

	Projectile(Vector2f scale);
};

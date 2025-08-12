#pragma once
#include"SFML\Graphics.hpp"

using namespace sf;

class Projectile : public Sprite
{
public:
	Vector2f direction;
	float damage = 1;

	Projectile(Vector2f scale);
};

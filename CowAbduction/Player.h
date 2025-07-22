#pragma once
#include"SFML\Graphics.hpp"

using namespace sf;

class Player : public RectangleShape
{
public:
	int hp = 10;
	int shootCoolDownSeconds = 1;

	Clock shootTimer;

	Player(Vector2f sizeParam);
};

#pragma once
#include"SFML\Graphics.hpp"

using namespace sf;

class Player : public RectangleShape
{
public:
	int maxHp = 10;
	int hp = maxHp;
	int shootCoolDownSeconds = 1;

	Clock shootTimer;

	Player(Vector2f sizeParam);
};

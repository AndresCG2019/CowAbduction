#pragma once
#include"SFML\Graphics.hpp"

using namespace sf;

class Player : public RectangleShape
{
public:
	int hp = 10;
	Player(Vector2f sizeParam);
};

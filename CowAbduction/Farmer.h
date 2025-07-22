#pragma once
#include"SFML\Graphics.hpp"
#include"Projectile.h"

using namespace sf;

class Farmer : public RectangleShape
{
public:
	float initPosX = 0.f;
	float initPosY = 0.f;
	
	int shootCoolDownSeconds = 1;
	int maxHp = 2;
	int hp = maxHp;

	Clock shootTimer;

	bool movingRight = true;

	Farmer(Vector2f sizeParam);

	void SetInitialPosition(float x, float y);

	void Shoot(Vector2f& playerCenter, Texture& bulletUpTex, Texture& bulletDownTex, std::vector<Projectile>& projectiles);
	void Roam(float dt);
};

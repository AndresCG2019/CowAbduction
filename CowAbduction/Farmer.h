#pragma once
#include"SFML\Graphics.hpp"
#include"Projectile.h"

using namespace sf;

class Farmer : public RectangleShape
{
public:
	float initPosX = 0.f;
	float initPosY = 0.f;
	
	int shootCoolDownSeconds = 3;
	int maxHp = 1;
	int hp = maxHp;

	Clock shootTimer;

	bool movingRight = true;
	bool isSoldier = false;
	bool isMetalSoldier = false;

	//Constructor simple de la clase Farmer
	Farmer(Vector2f sizeParam);
	
	//Constructor mas completo que permite especificar la textura y si es soldier o no
	Farmer(Vector2f sizeParam, bool isSoldier, Texture& texture);

	void SetInitialPosition(float x, float y);

	void Shoot(Vector2f& playerCenter, Texture& bulletUpTex, Texture& bulletDownTex, std::vector<Projectile>& projectiles);
	void Roam(float dt);
};

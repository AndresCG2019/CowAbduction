#pragma once
#include"SFML\Graphics.hpp"
#include"Projectile.h"

using namespace sf;

enum FARMER_TYPES { NORMAL = 0, SOLDIER, METAL_SOLDIER };

class Farmer : public RectangleShape
{
public:
	short type;

	float initPosX = 0.f;
	float initPosY = 0.f;
	
	int shootCoolDownSeconds = 0;
	int maxHp = 0;
	int hp = maxHp;

	bool movingRight = true;
	bool isSoldier = false;
	bool isMetalSoldier = false;
	
	Farmer(Vector2f sizeParam, short type);

	void SetInitialPosition(float x, float y);

	void Shoot(Vector2f& playerCenter, Texture& bulletUpTex, Texture& bulletDownTex, std::vector<Projectile>& projectiles);
	void Roam(float dt);
private:
	Clock shootTimer;

	static Texture farmerTexture;
	static Texture soldierTexture;
	static Texture metalSoldierTexture;

	static bool texturesLoaded;

	static void LoadTexturesOnce();
};

#pragma once
#include"Creature.h"
#include"Projectile.h"

using namespace sf;

enum FARMER_TYPES { NORMAL = 0, SOLDIER, METAL_SOLDIER };

class Farmer : public Creature
{
public:
	short type;
	
	int shootCoolDownSeconds = 0;
	int maxHp = 0;
	int hp = maxHp;

	bool isSoldier = false;
	bool isMetalSoldier = false;
	
	Farmer(Vector2f sizeParam, short type);

	void Shoot(Vector2f& playerCenter, std::vector<Projectile>& projectiles);

	void MakeDamageSound();
private:
	Clock shootTimer;

	void HandleAnimation() override;

	static Texture farmerTexture;
	static Texture soldierTexture;
	static Texture metalSoldierTexture;
	static Texture bulletTexture;

	static SoundBuffer farmerDmgBuffer;
	static Sound farmerDmgSound;

	static bool texturesLoaded;
	static bool bufferLoaded;

	static void LoadTexturesOnce();
	static void LoadBufferOnce();
};

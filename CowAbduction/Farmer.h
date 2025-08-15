#pragma once
#include"Creature.h"
#include"Projectile.h"

using namespace sf;

enum FARMER_TYPES { NORMAL = 0, SOLDIER, METAL_SOLDIER };

class Farmer : public Creature
{
public:
	short type;
	
	float shootCoolDownSeconds = 0;
	float maxHp = 0;
	float hp = maxHp;

	bool isSoldier = false;
	bool isMetalSoldier = false;
	bool fourDirectionShooting = false;
	bool hidden = false;
	
	Farmer(short type, int wavesPassed);

	void Shoot(Vector2f& playerCenter, std::vector<Projectile>& projectiles, int wavesPassed);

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

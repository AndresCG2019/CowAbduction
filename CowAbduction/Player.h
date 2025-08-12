#pragma once
#include"SFML\Graphics.hpp"
#include"SFML\Audio.hpp"
#include"Projectile.h"
#include"Farmer.h"
#include"Cow.h"
#include"Constants.h"

using namespace sf;

class Player : public Sprite
{
public:
	float maxHp = 10;
	float hp = maxHp;

	bool abducting = false;

	Sprite beam;

	Clock shootTimer;
	Clock damageReceivedClock;
	Clock hpRestoredClock;

	std::vector<Projectile> projectiles;

	Texture projectileTexture;

	Sound damageSound;

	Player(Vector2f sizeParam);

	void HandleMovement(View& view, const float& dt);
	
	void HandleAttack(float dt);

	void HandleProjectiles(const float& dt, std::vector<Farmer>& farmers, std::vector<Farmer>& soldiers, Sound& enemyDmgSound);

	int HandleAbduction(std::vector<Cow>& cows, float dt);
private:
	int shootCoolDownSeconds = 1;

	Texture playerTexture;
	Texture beamTexture;

	SoundBuffer damageBuffer;

	SoundBuffer abductionBuffer;
	Sound abductionSound;

	SoundBuffer attackBuffer;
	Sound attackSound;

	SoundBuffer healBuffer;
	Sound healSound;
};

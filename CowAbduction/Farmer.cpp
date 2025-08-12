#include "Farmer.h"
#include "Projectile.h"


// Inicialización de la textura estática (necesario por ser estaticas)
Texture Farmer::farmerTexture;
Texture Farmer::soldierTexture;
Texture Farmer::metalSoldierTexture;
Texture Farmer::bulletTexture;

SoundBuffer Farmer::farmerDmgBuffer;
Sound Farmer::farmerDmgSound;

bool Farmer::texturesLoaded = false;
bool Farmer::bufferLoaded = false;

void Farmer::LoadTexturesOnce()
{
	if (!texturesLoaded)
	{
		farmerTexture.loadFromFile("Textures/farmer.png");
		soldierTexture.loadFromFile("Textures/soldier.png");
		metalSoldierTexture.loadFromFile("Textures/metal-soldier.png");
		bulletTexture.loadFromFile("Textures/bullet_enemy.png");

		texturesLoaded = true;
	}
}

void Farmer::LoadBufferOnce()
{
	if (!bufferLoaded)
	{
		farmerDmgBuffer.loadFromFile("SoundEffects/enemy_hurt.wav");
		farmerDmgSound.setBuffer(farmerDmgBuffer);

		bufferLoaded = true;
	}
}

Farmer::Farmer(short type)
{
	this->setScale(2.f, 2.f);
	
	LoadTexturesOnce();
	LoadBufferOnce();

	switch (type)
	{
	case FARMER_TYPES::NORMAL:
		this->shootCoolDownSeconds = 4;
		this->maxHp = 1;
		this->setTexture(farmerTexture);
		break;
	case FARMER_TYPES::SOLDIER:
		this->shootCoolDownSeconds = 2;
		this->maxHp = 2;
		this->setTexture(soldierTexture);
		break;
	case FARMER_TYPES::METAL_SOLDIER:
		this->shootCoolDownSeconds = 2;
		this->maxHp = 3;
		this->isMetalSoldier = true;
		this->setTexture(metalSoldierTexture);
		break;
	default:
		break;
	}

	this->type = type;
	this->hp = this->maxHp;

	this->currentFrame.left = 0;
	this->currentFrame.top = 0;
	this->currentFrame.height = 32;
	this->currentFrame.width = 32;

	setTextureRect(this->currentFrame);
}


void Farmer::HandleAnimation()
{
	if (this->animationTimer.getElapsedTime().asSeconds() >= 0.5f)
	{
		this->currentFrame.left += 32;
		this->currentFrame.top = 0;

		if (this->currentFrame.left >= 96)
		{
			this->currentFrame.left = 32;
		}

		this->animationTimer.restart();
		this->setTextureRect(this->currentFrame);
	}
}

void Farmer::Shoot(Vector2f& playerCenter, std::vector<Projectile>& projectiles, int wavesPassed)
{
	Vector2f farmerCenter = Vector2f(this->getPosition().x,
		this->getPosition().y + (this->getGlobalBounds().height / 2));

	if (this->shootTimer.getElapsedTime().asSeconds() > this->shootCoolDownSeconds)
	{
		Projectile projectile(Vector2f(2.f, 2.f));

		projectile.setPosition(farmerCenter);

		projectile.setTexture(this->bulletTexture);

		if (this->type == FARMER_TYPES::SOLDIER || this->type == FARMER_TYPES::METAL_SOLDIER)
			projectile.damage = projectile.damage + (wavesPassed * 0.3);

		// se cambia la posicion de la bala dependiendo si el jugador esta arriba del granjero
		if (playerCenter.y <= farmerCenter.y)
			projectile.rotate(180);

		// Dirección hacia el jugador en el eje Y (disparan hacia arriba o abajo dependiendo de la posicion del jugador)
		projectile.direction = (playerCenter.y <= farmerCenter.y) ? sf::Vector2f(0.f, -1.f) : sf::Vector2f(0.f, 1.f);

		projectiles.push_back(projectile);

		this->shootTimer.restart();
	}
}

void Farmer::MakeDamageSound()
{
	farmerDmgSound.play();
}

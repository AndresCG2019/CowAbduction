#include"SFML\Graphics.hpp"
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

Farmer::Farmer(Vector2f sizeParam, short type)
{
	this->setSize(sizeParam);
	
	LoadTexturesOnce();
	LoadBufferOnce();

	switch (type)
	{
	case FARMER_TYPES::NORMAL:
		this->shootCoolDownSeconds = 3;
		this->maxHp = 1;
		this->setTexture(&farmerTexture);
		break;
	case FARMER_TYPES::SOLDIER:
		this->shootCoolDownSeconds = 2;
		this->maxHp = 2;
		this->setTexture(&soldierTexture);
		break;
	case FARMER_TYPES::METAL_SOLDIER:
		this->shootCoolDownSeconds = 2;
		this->maxHp = 3;
		this->isMetalSoldier = true;
		this->setTexture(&metalSoldierTexture);
		break;
	default:
		break;
	}

	this->hp = this->maxHp;

	this->currentFrame.left = 0;
	this->currentFrame.top = 0;
	this->currentFrame.height = 32;
	this->currentFrame.width = 32;

	setTextureRect(this->currentFrame);
}

void Farmer::SetInitialPosition(float x, float y)
{
	this->initPosX = x;
	this->initPosY = y;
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

void Farmer::Shoot(Vector2f& playerCenter, std::vector<Projectile>& projectiles)
{
	Vector2f farmerCenter = Vector2f(this->getPosition().x,
		this->getPosition().y + (this->getGlobalBounds().height / 2));

	if (this->shootTimer.getElapsedTime().asSeconds() > this->shootCoolDownSeconds)
	{
		Projectile projectile(Vector2f(14.f, 14.f));

		projectile.setPosition(farmerCenter);

		projectile.setTexture(&this->bulletTexture);

		// se cambia la posicion de la bala dependiendo si el jugador esta arriba del granjero
		if (playerCenter.y <= farmerCenter.y)
			projectile.rotate(180);

		// Dirección hacia el jugador en el eje Y (disparan hacia arriba o abajo dependiendo de la posicion del jugador)
		projectile.direction = (playerCenter.y <= farmerCenter.y) ? sf::Vector2f(0.f, -1.f) : sf::Vector2f(0.f, 1.f);

		projectiles.push_back(projectile);

		this->shootTimer.restart();
	}
}

void Farmer::Roam(float dt)
{
	// en cada frame se checa si cada granjero esta a cierta distancia de su posicion inicial. si estan a menos de 100 de distancia
	// hacia la derecha, entonces se moveran hacia la derecha. si no, se moveran hacia la izquierda hasta que lleguen a su posicion inicial
	// logrando que tengan un movimiento de izquierda a derecha constante.

	if (this->movingRight)
	{
		this->move(0.5f * dt * 60.f, 0.f);
		if (this->getPosition().x >= this->initPosX + 100.f)
			this->movingRight = false;
	}
	else
	{
		this->move(-0.5f * dt * 60.f, 0.f);
		if (this->getPosition().x <= this->initPosX - 100.f)
			this->movingRight = true;
	}
	this->HandleAnimation();
}

void Farmer::MakeDamageSound()
{
	farmerDmgSound.play();
}

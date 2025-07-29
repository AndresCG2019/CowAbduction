#include"SFML\Graphics.hpp"
#include "Farmer.h"
#include "Projectile.h"

Farmer::Farmer(Vector2f sizeParam)
{	
	this->setSize(sizeParam);
}

Farmer::Farmer(Vector2f sizeParam, bool isSoldier, Texture& texture)
{
	this->setSize(sizeParam);
	this->setTexture(&texture);

	if (isSoldier)
	{
		this->shootCoolDownSeconds = 1;
		this->maxHp = 2;
		this->hp = this->maxHp;
	}
}

void Farmer::SetInitialPosition(float x, float y)
{
	this->initPosX = x;
	this->initPosY = y;
}

void Farmer::Shoot(Vector2f& playerCenter, Texture& bulletUpTex, Texture& bulletDownTex, std::vector<Projectile>& projectiles)
{
	Vector2f farmerCenter = Vector2f(this->getPosition().x,
		this->getPosition().y + (this->getGlobalBounds().height / 2));

	if (this->shootTimer.getElapsedTime().asSeconds() > this->shootCoolDownSeconds)
	{
		Projectile projectile(Vector2f(14.f, 14.f));

		projectile.setPosition(farmerCenter);

		// se cambia la textura de la bala dependiendo si el jugador esta arriba o abajo del granjero
		projectile.setTexture(playerCenter.y <= farmerCenter.y ? &bulletUpTex : &bulletDownTex);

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
}
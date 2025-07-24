#include"SFML\Graphics.hpp"
#include "Cow.h"

Cow::Cow(Vector2f sizeParam)
{
	this->setSize(sizeParam);
}

Cow::Cow(Vector2f sizeParam, bool isMetalCow, Texture& texture)
{
	this->setSize(sizeParam);
	this->isMetalCow = isMetalCow;
	this->setTexture(&texture);
}

void Cow::SetInitialPosition(float x, float y)
{
	this->initPosX = x;
	this->initPosY = y;
}

void Cow::Roam(float dt)
{
	// en cada frame se checa si cada vaca esta a cierta distancia de su posicion inicial. si estan a menos de 100 de distancia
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
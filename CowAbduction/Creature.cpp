#include"Creature.h"
#include"Globals.h"

void Creature::SetInitialPosition(float x, float y)
{
	this->initPosX = x;
	this->initPosY = y;
}

void Creature::Roam(float dt)
{
	// en cada frame se checa si cada creatura esta a cierta distancia de su posicion inicial. si estan a menos de 100 de distancia
	// hacia la derecha, entonces se moveran hacia la derecha. si no, se moveran hacia la izquierda hasta que lleguen a su posicion inicial
	// logrando que tengan un movimiento de izquierda a derecha constante.

	if (this->movingRight)
	{
		this->move(0.5f * dt * 60.f * scaleX, 0.f);

		if (this->getPosition().x >= this->initPosX + (100.f * scaleX))
			this->movingRight = false;
	}
	else
	{
		this->move(-0.5f * dt * 60.f * scaleX, 0.f);

		if (this->getPosition().x <= this->initPosX - (100.f * scaleY))
			this->movingRight = true;

	}
	this->HandleAnimation();
}
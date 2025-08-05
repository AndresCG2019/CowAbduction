#include"SFML\Graphics.hpp"
#include "Cow.h"

// Inicialización de la textura estática (necesario por ser estaticas)
Texture Cow::cowTexture;
Texture Cow::metalCowTexture;

bool Cow::textureLoaded = false;

void Cow::LoadTextureOnce()
{
	// no se usa this para apuntar a textureLoaded y cowTexture precisamente porque son estaticas y se busca que tengan un valor por clase y no
	// por instancia
	if (!textureLoaded)
	{
		cowTexture.loadFromFile("Textures/cow.png");
		metalCowTexture.loadFromFile("Textures/metal_cow.png");
		textureLoaded = true;
	}
}

Cow::Cow(Vector2f sizeParam)
{
	this->setSize(sizeParam);
	LoadTextureOnce();
	setTexture(&cowTexture);
}

Cow::Cow(Vector2f sizeParam, bool isMetalCow)
{
	this->setSize(sizeParam);
	this->isMetalCow = isMetalCow;

	LoadTextureOnce();
	
	if (isMetalCow)
		setTexture(&metalCowTexture);
	else
		setTexture(&cowTexture);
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
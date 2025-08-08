#include"SFML\Graphics.hpp"
#include "Cow.h"
#include"Utils.h";

// Inicialización de la textura estática (necesario por ser estaticas)
Texture Cow::cowTexture;
Texture Cow::metalCowTexture;

SoundBuffer Cow::mooBuffer;
Sound Cow::mooSound;

bool Cow::textureLoaded = false;
bool Cow::bufferLoaded = false;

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

void Cow::LoadBufferOnce()
{
	if (!bufferLoaded)
	{
		mooBuffer.loadFromFile("SoundEffects/moo.wav");
		mooSound.setBuffer(mooBuffer);

		bufferLoaded = true;
	}
}

Cow::Cow(Vector2f sizeParam)
{
	float posX = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));
	float posY = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));

	this->setSize(sizeParam);
	this->setPosition(posX, posY);
	this->SetInitialPosition(posX, posY);

	this->isMetalCow = getRandomInt(0, 9) == 1 ? true : false;
	this->movingRight = getRandomInt(0, 1) == 1 ? true : false;

	LoadTextureOnce();
	LoadBufferOnce();
	
	if (isMetalCow)
		setTexture(&metalCowTexture);
	else
		setTexture(&cowTexture);

	this->currentFrame.left = 0;
	this->currentFrame.top = 0;
	this->currentFrame.height = 32;
	this->currentFrame.width = 48;

	setTextureRect(this->currentFrame);
}

void Cow::SetInitialPosition(float x, float y)
{
	this->initPosX = x;
	this->initPosY = y;
}

void Cow::HandleAnimation()
{
	if (!this->movingRight)
	{
		if (this->animationTimer.getElapsedTime().asSeconds() >= 0.5f)
		{
			this->currentFrame.left += 48;
			this->currentFrame.top = 0;

			if (this->currentFrame.left >= 96)
			{
				this->currentFrame.left = 0;
			}

			this->animationTimer.restart();
			this->setTextureRect(this->currentFrame);
		}
	}
	else
	{
		if (this->animationTimer.getElapsedTime().asSeconds() >= 0.5f)
		{
			this->currentFrame.left += 48;
			this->currentFrame.top = 32;

			if (this->currentFrame.left >= 96)
			{
				this->currentFrame.left = 0;
			}

			this->animationTimer.restart();
			this->setTextureRect(this->currentFrame);
		}
	}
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
	this->HandleAnimation();
}

void Cow::Moo()
{
	// Aleatoriamente se le da al sonido un timbre alto o normal
	mooSound.setPitch(getRandomInt(0, 1) == 1 ? 1.0f : 1.5f);

	mooSound.play();
}

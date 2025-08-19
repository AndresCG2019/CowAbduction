#include "Cow.h"
#include"Utils.h";
#include"Globals.h"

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

Cow::Cow()
{

	float posX = getRandomInt(0, (GRID_SIZE_F * MAP_SIZE * scaleX) - (GRID_SIZE_F * 2 * scaleX));
	float posY = getRandomInt(0, (GRID_SIZE_F * MAP_SIZE * scaleY) - (GRID_SIZE_F * 2 * scaleY));

	this->setScale(2.f * scaleX, 2.f * scaleY);
	this->setPosition(posX, posY);
	this->SetInitialPosition(posX, posY);

	this->isMetalCow = getRandomInt(0, 9) == 1 ? true : false;
	this->movingRight = getRandomInt(0, 1) == 1 ? true : false;

	LoadTextureOnce();
	LoadBufferOnce();
	
	if (isMetalCow)
		this->setTexture(metalCowTexture);
	else
		this->setTexture(cowTexture);

	this->currentFrame.left = 0;
	this->currentFrame.top = 0;
	this->currentFrame.height = 32;
	this->currentFrame.width = 48;

	this->setTextureRect(this->currentFrame);

	return;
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

void Cow::Moo()
{
	// Aleatoriamente se le da al sonido un timbre alto o normal
	mooSound.setPitch(getRandomInt(0, 1) == 1 ? 1.0f : 1.5f);

	mooSound.play();
}

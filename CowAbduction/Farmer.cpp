#include "Farmer.h"
#include "Projectile.h"
#include"utils.h"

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

Farmer::Farmer(short type, int wavesPassed)
{
	this->setScale(2.f, 2.f);

	LoadTexturesOnce();
	LoadBufferOnce();

	if (type == FARMER_TYPES::SOLDIER)
	{
		// cada soldier tiene una probabilidad del x% (1 de x opciones) de ser metal soldier (le restaura el 50% de vida
		// al jugador al ser eliminado)
		if (getRandomInt(0, 6) == 1)
			type = FARMER_TYPES::METAL_SOLDIER;
	}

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

	float posX = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));
	float posY = (float)getRandomInt(0, (GRID_SIZE_F * MAP_SIZE) - (GRID_SIZE_F * 2));

	this->setPosition(posX, posY);
	this->SetInitialPosition(posX, posY);

	this->type = type;
	this->hp = this->maxHp;

	// por cada oleada se aumenta la velocidad de ataque hasta llegar al limite de 0.5 segundos
	this->shootCoolDownSeconds = this->shootCoolDownSeconds == 0.5 ? this->shootCoolDownSeconds :
		this->shootCoolDownSeconds - (wavesPassed * 0.3);

	// se le da una direccion de movimiento aleatoria a cada farmer
	this->movingRight = getRandomInt(0, 1) == 1 ? true : false;

	this->currentFrame.left = 0;
	this->currentFrame.top = 0;
	this->currentFrame.height = 32;
	this->currentFrame.width = 32;

	setTextureRect(this->currentFrame);

	return;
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
	if (this->hidden)
		return;

	Vector2f farmerCenter = Vector2f(this->getPosition().x,
		this->getPosition().y + (this->getGlobalBounds().height / 2));

	if (this->shootTimer.getElapsedTime().asSeconds() > this->shootCoolDownSeconds)
	{
		Projectile projectile(Vector2f(2.f, 2.f));

		projectile.setPosition(farmerCenter);

		projectile.setTexture(this->bulletTexture);

		//por cada oleada se aumenta el daño de los ataques de los soldier hasta llegar al limite de 8 de daño
		if (this->type == FARMER_TYPES::SOLDIER || this->type == FARMER_TYPES::METAL_SOLDIER)
			projectile.damage = projectile.damage >= 8 ? projectile.damage : projectile.damage + (wavesPassed * 0.3);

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

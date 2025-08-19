#include"SFML\Graphics.hpp"
#include"Player.h"
#include"Utils.h"
#include"Globals.h"

Player::Player()
{
	this->setScale(0.8f, 0.8f);
	this->projectileTexture.loadFromFile("Textures/bullet_player.png");

	this->playerTexture.loadFromFile("Textures/player.png");
	this->setTexture(this->playerTexture);

	this->beamTexture.loadFromFile("Textures/beam.png");
	this->beam.setTexture(this->beamTexture);
	this->beam.setScale(3.f, 2.f);

	this->abductionBuffer.loadFromFile("SoundEffects/abduction.wav");
	this->abductionSound.setBuffer(this->abductionBuffer);
	this->abductionSound.setLoop(true);
	this->abductionSound.setVolume(10);

	this->attackBuffer.loadFromFile("SoundEffects/laser.wav");
	this->attackSound.setBuffer(this->attackBuffer);

	this->healBuffer.loadFromFile("SoundEffects/heal.wav");
	this->healSound.setBuffer(this->healBuffer);
	this->healSound.setVolume(50);

	this->damageBuffer.loadFromFile("SoundEffects/player_damage.wav");
	this->damageSound.setBuffer(this->damageBuffer);
}

void Player::HandleMovement(View& view, const float& dt)
{

	float scaledSpeed = VIEW_SPEED * ((scaleX + scaleY) / 2.f);

	if (Keyboard::isKeyPressed(Keyboard::A))
	{
		this->move(-scaledSpeed * dt, 0.f);
	}
	else if (Keyboard::isKeyPressed(Keyboard::D))
	{
		this->move(scaledSpeed * dt, 0.f);
	}
	if (Keyboard::isKeyPressed(Keyboard::W))
	{
		this->move(0.f, -scaledSpeed * dt);
	}
	else if (Keyboard::isKeyPressed(Keyboard::S))
	{
		this->move(0.f, scaledSpeed * dt);
	}

	// Mover view (camara) cuando el jugador se acerca a los bordes
	if (this->getPosition().x > view.getCenter().x)
	{
		view.move(scaledSpeed * dt, 0.f);
	}
	else if (this->getPosition().x < view.getCenter().x)
	{
		view.move(-scaledSpeed * dt, 0.f);
	}
	if (this->getPosition().y > view.getCenter().y)
	{
		view.move(0.f, scaledSpeed * dt);
	}
	else if (this->getPosition().y < view.getCenter().y)
	{
		view.move(0.f, -scaledSpeed * dt);
	}
}

int Player::HandleAbduction(std::vector<Cow>& cows, float dt)
{
	if (Keyboard::isKeyPressed(Keyboard::Space))
	{
		this->abducting = true;
		this->beam.setPosition(this->getPosition().x + 8.f * scaleX, this->getPosition().y + 100.f * scaleY);

		if (this->abductionSound.getStatus() != Sound::Playing) {
			this->abductionSound.play();
		}

		for (size_t i = 0; i < cows.size(); i++)
		{
			if (cows[i].hidden) continue;

			if (this->beam.getGlobalBounds().intersects(cows[i].getGlobalBounds()))
			{
				cows[i].abductionMeter += 10 * (dt * 12);

				if (cows[i].abductionMeter >= cows[i].abductionMeterMax)
				{
					if (cows[i].isMetalCow)
					{
						// se le da al jugador un contorno verde por haber sido curado
						this->hpRestoredClock.restart();
						this->setColor(Color::Green);

						this->healSound.play();

						// se le cura al jugador la mitad de su vida maxima
						this->hp = this->hp + this->maxHp / 2;
						// si la vida de jugador excede la vida maxima entonces se sobrescribe su vida para que sea igual a la vida maxima
						this->hp = this->hp >= this->maxHp ? this->maxHp : this->hp;

					}

					cows.erase(cows.begin() + i);

					// Aleatoriamente se le da al sonido un timbre alto o normal
					cows[i].Moo();


					// se regresa 1 cuando una vaca fue abducida exitosamente
					return 1;
				}
			}
		}
	}
	else
	{
		this->abducting = false;

		if (this->abductionSound.getStatus() == Sound::Playing) {
			this->abductionSound.stop();
		}
	}
	return 0;
}

void Player::HandleAttack(float dt)
{
	if (Mouse::isButtonPressed(Mouse::Left) && this->shootTimer.getElapsedTime().asSeconds() > this->shootCoolDownSeconds)
	{
		Projectile projectile;
		projectile.setScale(1.f * scaleX,1.f * scaleY);
		projectile.setPosition(this->getPosition().x, this->getPosition().y + 100.f * scaleY);
		projectile.direction = sf::Vector2f(0.f, 1.f * scaleY);
		projectile.setTexture(projectileTexture);

		this->projectiles.push_back(projectile);
		this->attackSound.play();
		this->shootTimer.restart();
	}
}

void Player::HandleProjectiles(const float& dt, std::vector<Farmer>& farmers, std::vector<Farmer>& soldiers, Sound& enemyDmgSound)
{
	for (size_t i = 0; i < this->projectiles.size(); i++)
	{
		this->projectiles[i].move(this->projectiles[i].direction * dt * 500.f);

		// los proyectiles se borran cuando salen de la pantalla
		// DALE A TODAS LAS CONTS NOTACION EN MAYUS
		if (this->projectiles[i].getPosition().y <= 0 || this->projectiles[i].getPosition().y >= (GRID_SIZE_F * MAP_SIZE) - GRID_SIZE_F)
		{
			this->projectiles.erase(this->projectiles.begin() + i);
			break;
		}

		for (size_t j = 0; j < farmers.size(); j++)
		{
			if (farmers[i].hidden) continue;

			if (this->projectiles[i].getGlobalBounds().intersects(farmers[j].getGlobalBounds()))
			{
				farmers[j].hp -= this->projectiles[i].damage;
				farmers[j].MakeDamageSound();

				if (farmers[j].hp <= 0)
					farmers.erase(farmers.begin() + j);

				this->projectiles.erase(this->projectiles.begin() + i);
				break;
			}
		}

		for (size_t k = 0; k < soldiers.size(); k++)
		{
			if (this->projectiles[i].getGlobalBounds().intersects(soldiers[k].getGlobalBounds()))
			{
				soldiers[k].hp -= 1;
				soldiers[k].MakeDamageSound();

				if (soldiers[k].hp <= 0)
				{
					if (soldiers[k].isMetalSoldier)
					{
						// se le da al jugador un contorno verde por haber sido curado
						this->hpRestoredClock.restart();
						this->setColor(Color::Green);

						this->healSound.play();

						// se le cura al jugador la mitad de su vida maxima
						this->hp = this->hp + this->maxHp / 2;
						// si la vida de jugador excede la vida maxima entonces se sobrescribe su vida para que sea igual a la vida maxima
						this->hp = this->hp >= this->maxHp ? this->maxHp : this->hp;
					}
					soldiers.erase(soldiers.begin() + k);
				}

				this->projectiles.erase(this->projectiles.begin() + i);
				break;
			}
		}

	}
}
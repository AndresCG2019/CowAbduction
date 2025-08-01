#include"SFML\Graphics.hpp"
#include"Player.h"
#include"Utils.h"

Player::Player(Vector2f sizeParam)
{
	this->setSize(sizeParam);
	this->projectileTexture.loadFromFile("Textures/bullet_player.png");
	this->beam.setSize(Vector2f(150.f, 150.f));

	/*this->cowBuffer.loadFromFile("SoundEffects/moo1.wav");
	this->cowSound.setBuffer(this->cowBuffer);*/
}

void Player::HandleMovement(View& view, const float& dt)
{
	if (Keyboard::isKeyPressed(Keyboard::A))
	{
		this->move(-VIEW_SPEED * dt, 0.f);
	}
	else if (Keyboard::isKeyPressed(Keyboard::D))
	{
		this->move(VIEW_SPEED * dt, 0.f);
	}
	if (Keyboard::isKeyPressed(Keyboard::W))
	{
		this->move(0.f, -VIEW_SPEED * dt);
	}
	else if (Keyboard::isKeyPressed(Keyboard::S))
	{
		this->move(0.f, VIEW_SPEED * dt);
	}

	// Mover view (camara) cuando el jugador se acerca a los bordes
	if (this->getPosition().x > view.getCenter().x)
	{
		view.move(VIEW_SPEED * dt, 0.f);
	}
	else if (this->getPosition().x < view.getCenter().x)
	{
		view.move(-VIEW_SPEED * dt, 0.f);
	}
	if (this->getPosition().y > view.getCenter().y)
	{
		view.move(0.f, VIEW_SPEED * dt);
	}
	else if (this->getPosition().y < view.getCenter().y)
	{
		view.move(0.f, -VIEW_SPEED * dt);
	}
}

int Player::HandleAbduction(std::vector<Cow>& cows, float dt, Sound& cowSound)
{
	if (Keyboard::isKeyPressed(Keyboard::Space))
	{
		this->abducting = true;
		this->beam.setPosition(this->getPosition().x, this->getPosition().y + 100.f);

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
						// se le da al jugador un contorno verde despues de haber sido curado
						this->hpRestoredClock.restart();
						this->setFillColor(Color::Green);

						// se le cura al jugador la mitad de su vida maxima
						this->hp = this->hp + this->maxHp / 2;
						// si la vida de jugador excede la vida maxima entonces se sobrescribe su vida para que sea igual a la vida maxima
						this->hp = this->hp >= this->maxHp ? this->maxHp : this->hp;
					}

					cows.erase(cows.begin() + i);

					// Aleatoriamente se le da al sonido un timbre alto o normal
					cowSound.setPitch(getRandomInt(0, 1) == 1 ? 1.0f : 1.5f);

					if (cowSound.getStatus() != Sound::Playing)
					{
						cowSound.play();
					}

					// se regresa 1 cuando una vaca fue abducida exitosamente
					return 1;
				}
			}
		}
	}
	else
	{
		this->abducting = false;
	}
	return 0;
}

void Player::HandleAttack(float dt)
{
	if (Mouse::isButtonPressed(Mouse::Left) && this->shootTimer.getElapsedTime().asSeconds() > this->shootCoolDownSeconds)
	{
		Projectile projectile(Vector2f(40.f, 40.f));
		projectile.setPosition(this->getPosition().x, this->getPosition().y + 100.f);
		projectile.direction = sf::Vector2f(0.f, 1.f);
		projectile.setTexture(&projectileTexture);

		this->projectiles.push_back(projectile);
		this->shootTimer.restart();
	}
}

void Player::HandleProjectiles(const float& dt, std::vector<Farmer>& farmers, std::vector<Farmer>& soldiers)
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
			if (this->projectiles[i].getGlobalBounds().intersects(farmers[j].getGlobalBounds()))
			{
				farmers[j].hp -= 1;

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

				if (soldiers[k].hp <= 0)
				{
					if (soldiers[k].isMetalSoldier)
					{
						// se le da al jugador un contorno rojo despues de haber sido atacado
						this->hpRestoredClock.restart();
						this->setFillColor(Color::Green);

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
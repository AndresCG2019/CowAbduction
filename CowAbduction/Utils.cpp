#include "Utils.h" 

int getRandomInt(int rngMin, int rngMax)
{
	int range = rngMax - rngMin + 1;

	// se usa rand de este modo (y no srand(time(0))) para evitar que llamadas subsecuentes en el mismo segundo
	// den el mismo resultado
	return rand() % range + rngMin;
}

int handleAbduction(Player& player, RectangleShape& beam, bool& abducting,
	std::vector<Cow>& cows, float dt)
{
	if (Keyboard::isKeyPressed(Keyboard::Space))
	{
		abducting = true;
		beam.setPosition(player.getPosition().x, player.getPosition().y + 100.f);

		for (size_t i = 0; i < cows.size(); i++)
		{
			if (beam.getGlobalBounds().intersects(cows[i].getGlobalBounds()))
			{
				cows[i].abductionMeter += 10 * (dt * 12);

				if (cows[i].abductionMeter >= cows[i].abductionMeterMax)
				{
					if (cows[i].isMetalCow)
					{
						// se le cura al jugador la mitad de su vida maxima
						player.hp = player.hp + player.maxHp / 2;
						// si la vida de jugador excede la vida maxima entonces se sobrescribe su vida para que sea igual a la vida maxima
						player.hp = player.hp >= player.maxHp ? player.maxHp : player.hp;
					}

					cows.erase(cows.begin() + i);
					// se regresa 1 cuando una vaca fue abducida exitosamente
					return 1;
				}
			}
		}
	}
	else
	{
		abducting = false;
	}
	return 0;
}

void handlePlayerAtack(Player& player, std::vector<Projectile>& playerProjectiles, Texture& projTexture, float dt)
{
	if (Mouse::isButtonPressed(Mouse::Left) && player.shootTimer.getElapsedTime().asSeconds() > player.shootCoolDownSeconds)
	{
		Projectile projectile(Vector2f(40.f, 40.f));
		projectile.setPosition(player.getPosition().x, player.getPosition().y + 100.f);
		projectile.direction = sf::Vector2f(0.f, 1.f);
		projectile.setTexture(&projTexture);

		playerProjectiles.push_back(projectile);
		player.shootTimer.restart();
	}
}

void handlePlayerCameraMovement(RectangleShape& player, View& view, const float& viewSpeed, const float& dt)
{
	if (Keyboard::isKeyPressed(Keyboard::A))
	{
		player.move(-viewSpeed * dt, 0.f);
	}
	else if (Keyboard::isKeyPressed(Keyboard::D))
	{
		player.move(viewSpeed * dt, 0.f);
	}
	if (Keyboard::isKeyPressed(Keyboard::W))
	{
		player.move(0.f, -viewSpeed * dt);
	}
	else if (Keyboard::isKeyPressed(Keyboard::S))
	{
		player.move(0.f, viewSpeed * dt);
	}

	// Mover view (camara) cuando el jugador se acerca a los bordes
	if (player.getPosition().x > view.getCenter().x)
	{
		view.move(viewSpeed * dt, 0.f);
	}
	else if (player.getPosition().x < view.getCenter().x)
	{
		view.move(-viewSpeed * dt, 0.f);
	}
	if (player.getPosition().y > view.getCenter().y)
	{
		view.move(0.f, viewSpeed * dt);
	}
	else if (player.getPosition().y < view.getCenter().y)
	{
		view.move(0.f, -viewSpeed * dt);
	}
}

void spawnCow(Texture& cowTexture, Texture& metalCowTexture, float gridSizeF, const int& mapSize, std::vector<Cow>& cows)
{
	Cow cow(Vector2f(75.f, 75.f));
	cow.setTexture(&cowTexture);

	float posX = (float)getRandomInt(0, (gridSizeF * mapSize) - (gridSizeF * 2));
	float posY = (float)getRandomInt(0, (gridSizeF * mapSize) - (gridSizeF * 2));

	cow.setPosition(posX, posY);
	cow.SetInitialPosition(posX, posY);

	// se le da una direccion de movimiento aleatoria a cada vaca
	cow.movingRight = getRandomInt(0, 1) == 1 ? true : false;

	// cada vaca tiene una probailidad del 25% (1 de 4 opciones) de ser metal cow (le restaura el 50% de vida
	// al jugador al ser abducida)
	cow.isMetalCow = getRandomInt(0, 3) == 1 ? true : false;

	if (cow.isMetalCow)
		cow.setTexture(&metalCowTexture);
	else
		cow.setTexture(&cowTexture);

	cows.push_back(cow);
}

void spawnFarmer(Texture& farmerTexture, float gridSizeF, const int& mapSize, std::vector<Farmer>& farmers)
{
	Farmer farmer(Vector2f(67.f, 67.f));
	farmer.setTexture(&farmerTexture);

	float posX = (float)getRandomInt(0, (gridSizeF * mapSize) - (gridSizeF * 2));
	float posY = (float)getRandomInt(0, (gridSizeF * mapSize) - (gridSizeF * 2));

	farmer.setPosition(posX, posY);
	farmer.SetInitialPosition(posX, posY);
	farmer.shootCoolDownSeconds = 3;

	// se le da una direccion de movimiento aleatoria a cada farmer
	farmer.movingRight = getRandomInt(0, 1) == 1 ? true : false;

	farmers.push_back(farmer);
}

void handleEnemyProjectiles(const float& dt, std::vector<Projectile>& projectiles, const float& gridSizeF, const int& mapSize, Player& player) 
{
	for (size_t i = 0; i < projectiles.size(); i++)
	{
		projectiles[i].move(projectiles[i].direction * dt * 800.f);

		// los proyectiles se borran cuando salen de la pantalla
		if (projectiles[i].getPosition().y <= 0 || projectiles[i].getPosition().y >= (gridSizeF * mapSize) - gridSizeF)
		{
			projectiles.erase(projectiles.begin() + i);
		}
	}

	// Colision de proyectiles del enemigo con el jugador
	for (size_t i = 0; i < projectiles.size(); i++)
	{
		if (projectiles[i].getGlobalBounds().intersects(player.getGlobalBounds()))
		{
			projectiles.erase(projectiles.begin() + i);
			player.hp--;
		}
	}
}

void handlePlayerProjectiles(const float& dt, std::vector<Projectile>& projectiles, const float& gridSizeF, const int& mapSize, std::vector<Farmer>& farmers)
{
	for (size_t i = 0; i < projectiles.size(); i++)
	{
		projectiles[i].move(projectiles[i].direction * dt * 500.f);

		// los proyectiles se borran cuando salen de la pantalla
		if (projectiles[i].getPosition().y <= 0 || projectiles[i].getPosition().y >= (gridSizeF * mapSize) - gridSizeF)
		{
			projectiles.erase(projectiles.begin() + i);
			break;
		}

		for (size_t j = 0; j < farmers.size(); j++)
		{
			if (projectiles[i].getGlobalBounds().intersects(farmers[j].getGlobalBounds()))
			{
				farmers[j].hp -= 1;

				if (farmers[j].hp <= 0)
					farmers.erase(farmers.begin() + j);

				projectiles.erase(projectiles.begin() + i);
				break;
			}
		}
	}
}


#include "Utils.h" 

int getRandomInt(int rngMin, int rngMax)
{
	int range = rngMax - rngMin + 1;

	// se usa rand de este modo (y no srand(time(0))) para evitar que llamadas subsecuentes en el mismo segundo
	// den el mismo resultado
	return rand() % range + rngMin;
}

void handleAbduction(RectangleShape& player, RectangleShape& beam, bool& abducting,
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
					cows.erase(cows.begin() + i);
			}
		}
	}
	else
	{
		abducting = false;
	}
}

void handlePlayerAtack(RectangleShape& player, std::vector<Projectile>& playerProjectiles, Texture& projTexture, float dt)
{
	if (Keyboard::isKeyPressed(Keyboard::E))
	{
		Projectile projectile(Vector2f(40.f, 40.f));
		projectile.setPosition(player.getPosition().x, player.getPosition().y + 100.f);
		projectile.direction = sf::Vector2f(0.f, 1.f);
		projectile.setTexture(&projTexture);

		playerProjectiles.push_back(projectile);

		/*for (size_t i = 0; i < farmers.size(); i++)
		{
			if (projectile.getGlobalBounds().intersects(farmers[i].getGlobalBounds()))
			{
				farmers[i].hp -= 3;

				if (farmers[i].hp <= 0)
					farmers.erase(farmers.begin() + i);
			}
		}*/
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

void spawnCow(Texture& cowTexture, float gridSizeF, const int& mapSize, std::vector<Cow>& cows)
{
	Cow cow(Vector2f(75.f, 75.f));
	cow.setTexture(&cowTexture);

	float posX = (float)getRandomInt(0, (gridSizeF * mapSize) - (gridSizeF * 2));
	float posY = (float)getRandomInt(0, (gridSizeF * mapSize) - (gridSizeF * 2));

	cow.setPosition(posX, posY);
	cow.SetInitialPosition(posX, posY);

	// se le da una direccion de movimiento aleatoria a cada vaca
	cow.movingRight = getRandomInt(0, 1) == 1 ? true : false;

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
		projectiles[i].move(projectiles[i].direction * dt * 60.f);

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

// YA SE PINTAN LOS PROYECTILES DEL JUGADOR AHORA EN EL METODO DE ABAJO HAGAMOS QUE SE MUEVAN (HACIA ABAJO POR CIERTA DISTNACIA Y LUEGO DESAPARECEN)
// Y QUE LE HAGAN DAÑOS A LOS FARMERS


//void handleEnemyProjectiles(const float& dt, std::vector<Projectile>& projectiles, const float& gridSizeF, const int& mapSize, Player& player)
//{
//	for (size_t i = 0; i < projectiles.size(); i++)
//	{
//		projectiles[i].move(projectiles[i].direction * dt * 60.f);
//
//		// los proyectiles se borran cuando salen de la pantalla
//		if (projectiles[i].getPosition().y <= 0 || projectiles[i].getPosition().y >= (gridSizeF * mapSize) - gridSizeF)
//		{
//			projectiles.erase(projectiles.begin() + i);
//		}
//	}
//
//	// Colision de proyectiles del enemigo con el jugador
//	for (size_t i = 0; i < projectiles.size(); i++)
//	{
//		if (projectiles[i].getGlobalBounds().intersects(player.getGlobalBounds()))
//		{
//			projectiles.erase(projectiles.begin() + i);
//			player.hp--;
//		}
//	}
//}


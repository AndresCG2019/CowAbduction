#include<iostream>
#include<sstream>
#include<vector>
#include<cstdlib>
#include<ctime>
#include"SFML\Graphics.hpp"
#include"SFML\Window.hpp"
#include"SFML\System.hpp"
#include"Cow.h"
#include"Farmer.h"
#include"Projectile.h" 

using namespace sf;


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
	// a archivo utils pero muy aparte de esto haz clase player con su field de hp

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

void handlePlayerCameraMovement(RectangleShape& player, View& view, const float& viewSpeed, const float& dt)
{
	// a archivo utils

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
	// a archivo utils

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
	// a archivo utils

	Farmer farmer(Vector2f(67.f, 67.f));
	farmer.setTexture(&farmerTexture);

	float posX = (float)getRandomInt(0, (gridSizeF * mapSize) - (gridSizeF * 2));
	float posY = (float)getRandomInt(0, (gridSizeF * mapSize) - (gridSizeF * 2));

	farmer.setPosition(posX, posY);
	farmer.SetInitialPosition(posX, posY);
	farmer.shootCoolDownSeconds = getRandomInt(1, 2);

	// se le da una direccion de movimiento aleatoria a cada farmer
	farmer.movingRight = getRandomInt(0, 1) == 1 ? true : false;

	farmers.push_back(farmer);
}

int main()
{
	//---INITIALIZATION---
	const int SCREEN_WIDTH = 1920;
	const int SCREEN_HEIGHT = 1080;

	const int INITIAL_COWS = 20;
	const int INITIAL_FARMERS = 15;

	// se define srand(time(0)) solo una vez al principio para evitar el problema de llamarlo
	// cada vez que se genera un numero random y al hacer esto varias veces en un segundo obtener el mismo resultado siempre
	srand(static_cast<unsigned>(time(0)));

	float gridSizeF = 100.f;
	const int mapSize = 30;

	unsigned gridSizeU = static_cast<unsigned>(gridSizeF);
	float dt = 0.f;

	RenderWindow window(VideoMode(1920, 1080), "Cow Abduction");
	window.setFramerateLimit(120);

	Clock dtClock;
	Clock respawningCowsCD;
	Clock cowRespawnTimer;

	Font font;
	font.loadFromFile("Fonts/Raleway-Black.ttf");

	Texture grassTexture;
	grassTexture.loadFromFile("Textures/grass.png");

	Texture playerTexture;
	playerTexture.loadFromFile("Textures/player.png");

	Texture cowTexture;
	cowTexture.loadFromFile("Textures/cow.png");

	Texture farmerTexture;
	farmerTexture.loadFromFile("Textures/farmer.png");

	Texture beamTexture;
	beamTexture.loadFromFile("Textures/beam.png");

	Texture bulletDownTexture;
	bulletDownTexture.loadFromFile("Textures/bullet_enemy_down.png");

	Texture bulletUpTexture;
	bulletUpTexture.loadFromFile("Textures/bullet_enemy_up.png");

	Text abductionProgressText;
	abductionProgressText.setFont(font);
	abductionProgressText.setCharacterSize(30);
	abductionProgressText.setFillColor(Color::White);

	Text gameOverText;
	gameOverText.setFont(font);
	gameOverText.setCharacterSize(50);
	gameOverText.setFillColor(Color::White);
	gameOverText.setString("GAME OVER");
	gameOverText.setPosition(100.f, window.getSize().y / 2);

	std::vector<Cow> cows;
	std::vector<Farmer> farmers;
	std::vector<Projectile> projectiles;

	// Se generan vacas en puntos aleatorios del mapa
	for (size_t i = 0; i < INITIAL_COWS; i++)
	{
		spawnCow(cowTexture, gridSizeF, mapSize, cows);
	}

	// Se generan granjeros en puntos aleatorios del mapa
	for (size_t i = 0; i < INITIAL_FARMERS; i++)
	{
		spawnFarmer(farmerTexture, gridSizeF, mapSize, farmers);
	}

	View view;
	view.setSize(1920.f, 1080.f);
	view.setCenter(window.getSize().x / 2.f, window.getSize().y / 2.f);
	float viewSpeed = 500.f;

	std::vector<std::vector<RectangleShape>> tileMap;

	tileMap.resize(mapSize, std::vector<RectangleShape>());

	// en este ciclo se llena el dato (mas no se dibujan) los tiles que llenaran la pantalla
	for (int x = 0; x < mapSize; x++)
	{
		tileMap[x].resize(mapSize, RectangleShape());
		for (int y = 0; y < mapSize; y++)
		{
			tileMap[x][y].setSize(Vector2f(gridSizeF, gridSizeF));
			tileMap[x][y].setFillColor(Color::White);
			tileMap[x][y].setOutlineThickness(1.f);
			tileMap[x][y].setOutlineColor(Color::Black);
			tileMap[x][y].setTexture(&grassTexture);
			tileMap[x][y].setPosition(x * gridSizeF, y * gridSizeF);
		}
	}

	int fromX = 0;
	int toX = 0;
	int fromY = 0;
	int toY = 0;

	RectangleShape player(Vector2f(150.f, 150.f));
	RectangleShape beam(Vector2f(150.f, 150.f));

	Projectile projectile(Vector2f(14.f, 14.f));

	int hp = 10;

	RectangleShape hpBar;
	hpBar.setFillColor(Color::Red);
	hpBar.setSize(Vector2f((float)hp * 20.f, 20.f));
	hpBar.setPosition(200.f, 10.f);

	bool abducting = false;
	bool respawningCows = false;
	int respawnedCows = 0;

	// se coloca al centro en el player para que este en el centro del view (el view se coloca en el centro de la pantalla tambien mas arriba)
	// hecho para lograr que el view se mueva junto con el jugador
	player.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
	player.setTexture(&playerTexture);

	beam.setTexture(&beamTexture);

	while (window.isOpen())
	{
		dt = dtClock.restart().asSeconds();

		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
				window.close();
		}

		//---UPDATE---
		if (hp > 0)
		{
			handlePlayerCameraMovement(player, view, viewSpeed, dt);
			handleAbduction(player, beam, abducting, cows, dt);

			for (int i = 0; i < cows.size(); i++)
				cows[i].Roam(dt);

			for (int i = 0; i < farmers.size(); i++)
			{
				farmers[i].Roam(dt);

				Vector2f farmerCenter = Vector2f(farmers[i].getPosition().x,
					farmers[i].getPosition().y + (farmers[i].getGlobalBounds().height / 2));

				Vector2f playerCenter = Vector2f(player.getPosition().x, player.getPosition().y);

				// a la clase de farmer como Shoot probablemente se mande a llamar Roam
				
				if (farmers[i].shootTimer.getElapsedTime().asSeconds() > farmers[i].shootCoolDownSeconds)
				{
					projectile.setPosition(farmerCenter);

					// se cambia la textura de la bala dependiendo si el jugador esta arriba o abajo del granjero
					projectile.setTexture(playerCenter.y <= farmerCenter.y ? &bulletUpTexture : &bulletDownTexture);

					// Dirección hacia el jugador en el eje Y (disparan hacia arriba o abajo dependiendo de la posicion del jugador)
					projectile.direction = (playerCenter.y <= farmerCenter.y) ? sf::Vector2f(0.f, -1.f) : sf::Vector2f(0.f, 1.f);

					projectiles.push_back(projectile);

					farmers[i].shootTimer.restart();
				}

				// A archivo utils update projectiles

				for (size_t i = 0; i < projectiles.size(); i++)
				{
					projectiles[i].move(projectiles[i].direction * dt * 60.f);

					// los proyectiles se borran cuando salen de la pantalla
					if (projectiles[i].getPosition().y <= 0 || projectiles[i].getPosition().y >= (gridSizeF * mapSize) - gridSizeF)
					{
						projectiles.erase(projectiles.begin() + i);
					}
				}

				// Colision de proyectiles del enemigo con el jugador (A archivo utils handleEnemyPlayerCollision)
				for (size_t i = 0; i < projectiles.size(); i++)
				{
					if (projectiles[i].getGlobalBounds().intersects(player.getGlobalBounds()))
					{
						projectiles.erase(projectiles.begin() + i);
						hp--;
					}
				}

				hpBar.setSize(Vector2f((float)hp * 20.f, 20.f));
			}

			//RESPAWNEO DE VACAS

			if (!respawningCows && respawningCowsCD.getElapsedTime().asSeconds() >= 15
				&& cows.size() <= INITIAL_COWS - 5)
			{
				// se activa un flag de respawneo cuando quedan menos de x vacas
				respawningCows = true;
				cowRespawnTimer.restart();

			}

			// si el flag esta activo se respawnea una vaca cada 3 segundos hasta llegar a x cantidad de vacas respawneadas
			if (respawningCows && cowRespawnTimer.getElapsedTime().asSeconds() >= 3)
			{
				if (respawnedCows == 5)
				{
					respawnedCows = 0;
					respawningCows = false;
					respawningCowsCD.restart();
				}
				else
				{
					spawnCow(cowTexture, gridSizeF, mapSize, cows);

					respawnedCows++;
					cowRespawnTimer.restart();
				}
			}
		}

		//---RENDER---
		window.clear();

		//Render game elements
		window.setView(view);

		// se define cierto rango de tiles para no mostrarlos todos
		fromX = view.getCenter().x / gridSizeF - 15;
		toX = view.getCenter().x / gridSizeF + 16;
		fromY = view.getCenter().y / gridSizeF - 15;
		toY = view.getCenter().y / gridSizeF + 16;

		// se evita que las variables salgan del rango del mapsize
		if (fromX < 0)
			fromX = 0;
		else if (fromX >= mapSize)
			fromX = mapSize - 1;

		if (toX < 0)
			toX = 0;
		else if (toX >= mapSize)
			toX = mapSize - 1;

		if (fromY < 0)
			fromY = 0;
		else if (fromY >= mapSize)
			fromY = mapSize - 1;

		if (toY < 0)
			toY = 0;
		else if (toY >= mapSize)
			toY = mapSize - 1;

		for (int x = fromX; x < toX; x++)
		{
			for (int y = fromY; y < toY; y++)
			{
				window.draw(tileMap[x][y]);
			}
		}

		// Render cows and farmers

		for (int i = 0; i < cows.size(); i++)
		{
			window.draw(cows[i]);

			// nos aseguramos de solo mostrar la barra de abduccion cuando se esta abduciendo y solo de la vaca siendo abducida (en vez de todas)
			if (abducting && beam.getGlobalBounds().intersects(cows[i].getGlobalBounds()))
			{
				// muestra el progreso de la abduccion en porcentaje (valor actual / (valor maximo / 100))
				abductionProgressText.setString(std::to_string(cows[i].abductionMeter / (cows[i].abductionMeterMax / 100)) + "%");
				abductionProgressText.setPosition(cows[i].getPosition().x, cows[i].getPosition().y - abductionProgressText.getGlobalBounds().height);

				window.draw(abductionProgressText);
			}
		}

		for (size_t i = 0; i < farmers.size(); i++)
		{
			window.draw(farmers[i]);
		}

		for (size_t i = 0; i < projectiles.size(); i++)
		{
			window.draw(projectiles[i]);
		}

		window.draw(player);

		if (abducting)
			window.draw(beam);

		window.setView(window.getDefaultView());

		window.draw(hpBar);

		if (hp <= 0)
		{
			window.draw(gameOverText);
		}

		window.display();
	}
	return 0;
}
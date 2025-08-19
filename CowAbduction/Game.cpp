#include "game.h"
#include<iostream>
#include<sstream>
#include<vector>
#include<cstdlib>
#include<ctime>
#include"SFML\Graphics.hpp"
#include"SFML\Window.hpp"
#include"SFML\System.hpp"
#include"Game.h"
#include"Cow.h"
#include"Farmer.h"
#include"Projectile.h" 
#include"Player.h" 
#include"Utils.h"
#include"Constants.h"
#include"Globals.h"
#include"SFML\Audio.hpp"
#include <iomanip>
#include <sstream>

using namespace sf;

// variable global funcionando con external linkage 
float scaleX, scaleY;

Game::Game() 
{
	Initialize();
}

void Game::Initialize()
{
	// se define srand(time(0)) solo una vez al principio para evitar el problema de llamarlo
	// cada vez que se genera un numero random y al hacer esto varias veces en un segundo obtener el mismo resultado siempre
	srand(static_cast<unsigned>(time(0)));

	window.create(desktop, "Cow Abduction", Style::Default);
	window.setFramerateLimit(120);

	view;
	view.setSize(desktop.width, desktop.height);
	view.setCenter(window.getSize().x / 2.f, window.getSize().y / 2.f);

	scaleX = window.getSize().x / BASE_SCREEN_WIDTH;
	scaleY = window.getSize().y / BASE_SCREEN_HEIGHT;

	font.loadFromFile("Fonts/Raleway-Black.ttf");

	grassTexture.loadFromFile("Textures/grass.png");

	abductedCowTexture.loadFromFile("Textures/abducted_cow.png");

	tree1Texture.loadFromFile("Textures/tree1.png");

	tree2Texture.loadFromFile("Textures/tree2.png");

	tree3Texture.loadFromFile("Textures/tree2.png");

	brokenTree.loadFromFile("Textures/broken_tree.png");

	rockTexture.loadFromFile("Textures/rock.png");

	enemyDamageBuffer.loadFromFile("SoundEffects/enemy_hurt.wav");

	enemyDamageSound.setBuffer(enemyDamageBuffer);
	enemyDamageSound.setVolume(50);

	mainTheme.openFromFile("SoundEffects/main_theme.mp3");
	mainTheme.setLoop(true);
	mainTheme.setVolume(25);
	mainTheme.play();

	abductionProgressText.setFont(font);
	abductionProgressText.setCharacterSize(30 * ((scaleX + scaleY) / 2.f));
	abductionProgressText.setFillColor(Color::White);

	abductedCowsText.setFont(font);
	abductedCowsText.setCharacterSize(30 * ((scaleX + scaleY) / 2.f));
	abductedCowsText.setFillColor(Color::White);
	abductedCowsText.setString("0");
	abductedCowsText.setPosition(((BASE_SCREEN_WIDTH / 2.f + BASE_SCREEN_WIDTH / 3.5f) * scaleX)
		, (BASE_SCREEN_HEIGHT - 300.f) * scaleY);

	waveStartText.setFont(font);
	waveStartText.setCharacterSize(30 * ((scaleX + scaleY) / 2.f));
	waveStartText.setFillColor(Color::White);
	waveStartText.setString("¡Elimina a los soldados para poder seguir abduciendo vacas!");
	waveStartText.setPosition(80.f, window.getSize().y / 2);

	gameOverText.setFont(font);
	gameOverText.setCharacterSize(50 * ((scaleX + scaleY) / 2.f));
	gameOverText.setFillColor(Color::White);
	gameOverText.setString("GAME OVER... Presiona Espacio para volver a intentar");
	gameOverText.setPosition(100.f, window.getSize().y / 2);

	// Se generan vacas en puntos aleatorios del mapa
	for (size_t i = 0; i < INITIAL_COWS; i++)
	{
		Cow cow;
		cows.push_back(cow);
	}

	// Se generan granjeros en puntos aleatorios del mapa
	for (size_t i = 0; i < INITIAL_FARMERS; i++)
	{
		short farmerType = FARMER_TYPES::NORMAL;

		Farmer farmer(farmerType, wavesPassed);

		farmers.push_back(farmer);
	}

	// Se generan props en puntos aleatorios del mapa
	for (size_t i = 0; i < 20; i++)
	{
		spawnProp(tree1Texture, props, Vector2f(1.8f * scaleX, 1.8f * scaleY));
		spawnProp(tree2Texture, props, Vector2f(1.8f * scaleX, 1.8f *  scaleY));
		spawnProp(tree3Texture, props, Vector2f(1.8f * scaleX, 1.8f * scaleY));
	}

	for (size_t i = 0; i < 2; i++)
	{
		spawnProp(brokenTree, props, Vector2f(150.f, 150.f));
	}

	// Deshabilitado mientras encuentro una manera optima de agregarles colision con las vacas y farmers
	/*for (size_t i = 0; i < 15; i++)
	{
		spawnProp(rockTexture, props, Vector2f(80.f, 80.f));
	}*/

	tileMap.resize(MAP_SIZE, std::vector<RectangleShape>());

	// en este ciclo se llena el dato (mas no se dibujan) de los tiles que llenaran la pantalla
	for (int x = 0; x < MAP_SIZE; x++)
	{
		tileMap[x].resize(MAP_SIZE, RectangleShape());
		for (int y = 0; y < MAP_SIZE; y++)
		{
			tileMap[x][y].setSize(Vector2f(GRID_SIZE_F * scaleX, GRID_SIZE_F * scaleY));
			tileMap[x][y].setFillColor(Color::White);
			tileMap[x][y].setOutlineThickness(1.f);
			tileMap[x][y].setOutlineColor(Color::Black);
			tileMap[x][y].setTexture(&grassTexture);
			tileMap[x][y].setPosition(x * GRID_SIZE_F * scaleX, y * GRID_SIZE_F * scaleY);
		}
	}

	cowIcon.setTexture(&abductedCowTexture);
	//cowIcon.setPosition(desktop.width - 500.f, desktop.height - 250.f);	
	cowIcon.setSize(Vector2f(80.f * scaleX, 80.f * scaleY));
	cowIcon.setPosition(abductedCowsText.getPosition().x,
		abductedCowsText.getPosition().y + cowIcon.getSize().y / 2);

	hpText.setFont(font);
	hpText.setCharacterSize(25 * ((scaleX + scaleY) / 2.f));
	hpText.setFillColor(Color::White);
	hpText.setString("HP");
	hpText.setPosition(10.f * scaleX, 5.f * scaleY);

	hpBar.setFillColor(Color(255, 0, 0));
	hpBar.setSize(Vector2f((float)player.hp * 50.f * scaleX, 20.f * scaleY));
	hpBar.setPosition(hpText.getPosition().x, hpText.getPosition().y + (40 * ((scaleX + scaleX) / 2)));
	hpBar.setOutlineThickness(-3);

	hpBarBackground.setFillColor(Color(215, 212, 213));
	hpBarBackground.setSize(Vector2f((float)player.hp * 50.f * scaleX, 20.f * scaleY));
	hpBarBackground.setPosition(hpBar.getPosition().x, hpBar.getPosition().y);

	atackBar.setFillColor(Color::Blue);
	atackBar.setSize(Vector2f((float)player.shootTimer.getElapsedTime().asSeconds() * 20.f * scaleX, 20.f * scaleY));
	//ANALIZA ESTO YA FUNCIONA PERO QUIERO SABER COMO FUNCIONA!!!!!!!!!!
	atackBar.setPosition((BASE_SCREEN_WIDTH / 2.f + BASE_SCREEN_WIDTH / 2.8f) * scaleX
		, (BASE_SCREEN_HEIGHT - 300.f) * scaleY);

	atackIcon.setFillColor(Color(123, 119, 121, 150));
	atackIcon.setTexture(&player.projectileTexture);
	atackIcon.setSize(Vector2f(80.f * scaleX, 80.f * scaleY));
	atackIcon.setPosition(atackBar.getPosition().x + (atackIcon.getSize().x / 2),
		atackBar.getPosition().y + (atackIcon.getSize().y / 2));

	// se coloca al centro en el player para que este en el centro del view (el view se coloca en el centro de la pantalla tambien mas arriba)
	// hecho para lograr que el view se mueva junto con el jugador
	player.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
	player.setScale(0.8 * scaleX, 0.8 * scaleY);

	player.beam.setScale(3.f * scaleX, 2.f * scaleY);
}

void Game::Run()
{
	//Event loop
	while (window.isOpen())
	{
		dt = dtClock.restart().asSeconds();

		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
			{
				window.close();
			}
		}
		Update();
		Draw();
	}
}

void Game::Update()
{
	if (player.hp > 0)
	{
		player.HandleMovement(view, dt);

		// ya que HandleAbduction regresa 1 cuando se abduce completamente a una vaca entonces aqui sumamos 1 a abductedCows cuando la
		// abduccion se completa y no se suma nada (0) cuando no es asi.
		abductedCows = abductedCows + player.HandleAbduction(cows, dt);
		abductedCowsText.setString(std::to_string(abductedCows));

		player.HandleAttack(dt);

		atackBar.setSize(player.shootTimer.getElapsedTime().asSeconds() < 1 ? Vector2f((float)player.shootTimer.getElapsedTime().asSeconds() * 200.f * scaleX, 20.f * scaleY)
			: Vector2f(200.f * scaleX, 20.f * scaleY));

		if (player.shootTimer.getElapsedTime().asSeconds() < 1)
		{
			atackIcon.setFillColor(Color(123, 119, 121, 150));
		}
		else
		{
			atackIcon.setFillColor(Color::White);
		}

		handleEnemyProjectiles(dt, projectiles, player);
		player.HandleProjectiles(dt, farmers, soldiers, enemyDamageSound);

		hpBar.setSize(Vector2f((float)player.hp * 50.f * scaleX, 20.f * scaleY));

		for (int i = 0; i < cows.size(); i++)
			cows[i].Roam(dt);

		for (int i = 0; i < farmers.size(); i++)
		{
			Vector2f playerCenter = Vector2f(player.getPosition().x, player.getPosition().y);

			farmers[i].Roam(dt);
			farmers[i].Shoot(playerCenter, projectiles, wavesPassed);
		}

		for (int i = 0; i < soldiers.size(); i++)
		{
			Vector2f playerCenter = Vector2f(player.getPosition().x, player.getPosition().y);

			soldiers[i].Roam(dt);
			soldiers[i].Shoot(playerCenter, projectiles, wavesPassed);
		}

		HandleSoldierWave();
		RespawnCows();
		RespawnFarmers();
	}
	else 
	{
		if (Keyboard::isKeyPressed(Keyboard::Space))
		{
			player.hp = player.maxHp;
			abductedCows = 0;

			onGoingSoldierWave = false;
			respawningCows = false;
			respawningFarmers = false;

			wavesPassed = 0;
			abductedCows = 0;
			respawnedCows = 0;
			respawnedFarmers = 0;

			cows.clear();
			farmers.clear();
			soldiers.clear();

			for (size_t i = 0; i < INITIAL_COWS; i++)
			{
				Cow cow;
				cows.push_back(cow);
			}

			for (size_t i = 0; i < INITIAL_FARMERS; i++)
			{
				short farmerType = FARMER_TYPES::NORMAL;

				Farmer farmer(farmerType, wavesPassed);

				farmers.push_back(farmer);
			}

			view.setCenter(window.getSize().x / 2.f, window.getSize().y / 2.f);
			player.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
		}
	}
}

void Game::Draw()
{
	int fromX = 0;
	int toX = 0;
	int fromY = 0;
	int toY = 0;

	window.clear(Color::Color(58, 87, 6, 0.7));

	window.setView(view);

	// se define cierto rango de tiles para no mostrarlos todos

	float scaledGridSizeX = GRID_SIZE_F * scaleX;
	float scaledGridSizeY = GRID_SIZE_F * scaleY;

	fromX = static_cast<int>(view.getCenter().x / scaledGridSizeX) - 15;
	toX = static_cast<int>(view.getCenter().x / scaledGridSizeX) + 16;
	fromY = static_cast<int>(view.getCenter().y / scaledGridSizeY) - 15;
	toY = static_cast<int>(view.getCenter().y / scaledGridSizeY) + 16;


	// se evita que las variables salgan del rango del mapsize
	if (fromX < 0)
		fromX = 0;
	else if (fromX >= MAP_SIZE)
		fromX = MAP_SIZE - 1;

	if (toX < 0)
		toX = 0;
	else if (toX >= MAP_SIZE)
		toX = MAP_SIZE - 1;

	if (fromY < 0)
		fromY = 0;
	else if (fromY >= MAP_SIZE)
		fromY = MAP_SIZE - 1;

	if (toY < 0)
		toY = 0;
	else if (toY >= MAP_SIZE)
		toY = MAP_SIZE - 1;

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
		if (cows[i].hidden) continue;

		window.draw(cows[i]);

		// nos aseguramos de solo mostrar la barra de abduccion cuando se esta abduciendo y solo de la vaca siendo abducida (en vez de todas)
		if (player.abducting && player.beam.getGlobalBounds().intersects(cows[i].getGlobalBounds()))
		{
			// muestra el progreso de la abduccion en porcentaje (valor actual / (valor maximo / 100))
			abductionProgressText.setString(std::to_string(cows[i].abductionMeter / (cows[i].abductionMeterMax / 100)) + "%");
			abductionProgressText.setPosition(cows[i].getPosition().x, cows[i].getPosition().y - abductionProgressText.getGlobalBounds().height);

			window.draw(abductionProgressText);
		}
	}

	for (size_t i = 0; i < farmers.size(); i++)
	{
		if (farmers[i].hidden) continue;

		window.draw(farmers[i]);

		if (farmers[i].hp < farmers[i].maxHp)
		{
			Text hpText;

			hpText.setFont(font);
			hpText.setCharacterSize(15 * ((scaleX + scaleY) / 2.f));
			hpText.setFillColor(Color::White);

			hpText.setString("HP:" + std::to_string(farmers[i].hp) + "/" + std::to_string(farmers[i].maxHp));
			hpText.setPosition(farmers[i].getPosition().x, farmers[i].getPosition().y - hpText.getGlobalBounds().height);

			window.draw(hpText);
		}
	}

	for (size_t i = 0; i < soldiers.size(); i++)
	{
		window.draw(soldiers[i]);

		if (soldiers[i].hp < soldiers[i].maxHp)
		{
			Text hpText;

			hpText.setFont(font);
			hpText.setCharacterSize(15 * ((scaleX + scaleY) / 2.f));
			hpText.setFillColor(Color::White);

			int hp = static_cast<int>(std::floor(soldiers[i].hp));
			int maxHp = static_cast<int>(std::floor(soldiers[i].maxHp));
			hpText.setString("HP:" + std::to_string(hp) + "/" + std::to_string(maxHp));

			hpText.setPosition(soldiers[i].getPosition().x, soldiers[i].getPosition().y - hpText.getGlobalBounds().height);

			window.draw(hpText);
		}
	}

	for (size_t i = 0; i < props.size(); i++)
	{
		window.draw(props[i]);
	}

	for (size_t i = 0; i < projectiles.size(); i++)
	{
		window.draw(projectiles[i]);
	}

	for (size_t i = 0; i < player.projectiles.size(); i++)
	{
		window.draw(player.projectiles[i]);
	}

	window.draw(player);

	if (player.abducting)
		window.draw(player.beam);

	window.setView(window.getDefaultView());

	window.draw(hpText);
	window.draw(hpBarBackground);
	window.draw(hpBar);
	window.draw(atackBar);
	window.draw(atackIcon);
	window.draw(cowIcon);
	window.draw(abductedCowsText);

	if (onGoingSoldierWave && waveTextClock.getElapsedTime().asSeconds() <= 4)
	{
		window.draw(waveStartText);
	}

	if (player.hp <= 0)
	{
		window.draw(gameOverText);
	}

	window.display();
}

void Game::HandleSoldierWave() 
{

	if (abductedCows % COWS_PER_WAVE == 0 && abductedCows > 0 && !onGoingSoldierWave)
	{
		onGoingSoldierWave = true;

		waveTextClock.restart();

		respawningCows = false;
		respawningFarmers = false;

		//ocultar vacas (se ocultan en vez de eliminarse para que al terminar la oleada aparezcan todas y 
		// no haya un tiempo de espera largo para volver a tener una buena cantidad de vacas en el mapa)
		for (int i = 0; i < cows.size(); i++)
		{
			cows[i].hidden = true;
		}

		for (int i = 0; i < cows.size(); i++)
		{
			farmers[i].hidden = true;
		}

		// Se generan soldiers en puntos aleatorios del mapa y por cada oleada superada se agregan mas soldados
		for (size_t i = 0; i < SOLDIERS_WAVE + wavesPassed; i++)
		{
			short farmerType = FARMER_TYPES::SOLDIER;

			Farmer soldier(farmerType, wavesPassed);

			soldiers.push_back(soldier);
		}
	}

	if (onGoingSoldierWave && soldiers.size() == 0)
	{
		// A esta condicion se entra cuando ya se elimino a todos los soldados de una oleada
		// por lo que se restablece el hp del jugador, se desactiva el flag de oleada activa y se
		// vuelven a mostrar las vacas
		player.hp = player.maxHp;

		soldiers.clear();
		onGoingSoldierWave = false;

		abductedCows++;
		wavesPassed++;

		for (int i = 0; i < cows.size(); i++)
		{
			cows[i].hidden = false;
		}

		for (int i = 0; i < farmers.size(); i++)
		{
			farmers[i].hidden = false;
		}
	}
}

void Game::RespawnCows() 
{
	if (!onGoingSoldierWave && !respawningCows && respawningCowsCD.getElapsedTime().asSeconds() >= 15
		&& cows.size() <= INITIAL_COWS - 5)
	{
		// se activa un flag de respawneo cuando quedan menos de x vacas
		respawningCows = true;
		cowRespawnTimer.restart();

	}

	// si el flag esta activo se respawnea una vaca cada 3 segundos hasta llegar a x cantidad de vacas respawneadas
	if (respawningCows && cowRespawnTimer.getElapsedTime().asSeconds() >= 3)
	{
		if (cows.size() >= INITIAL_COWS)
		{
			respawnedCows = 0;
			respawningCows = false;
			respawningCowsCD.restart();
		}
		else
		{
			Cow cow;

			cows.push_back(cow);

			respawnedCows++;
			cowRespawnTimer.restart();
		}
	}
}

void Game::RespawnFarmers() 
{
	if (!onGoingSoldierWave && !respawningFarmers && respawningFarmersCD.getElapsedTime().asSeconds() >= 15
		&& farmers.size() <= INITIAL_FARMERS - 5)
	{
		// se activa un flag de respawneo cuando quedan menos de x granjeros
		respawningFarmers = true;
		farmerRespawnTimer.restart();
	}

	// si el flag esta activo se respawnea un farmer cada X segundos hasta llegar a tener la cantidad minima de farmers definida
	if (respawningFarmers && farmerRespawnTimer.getElapsedTime().asSeconds() >= 3)
	{
		if (farmers.size() >= INITIAL_FARMERS)
		{
			respawnedFarmers = 0;
			respawningFarmers = false;
			respawningFarmersCD.restart();
		}
		else
		{
			short farmerType = FARMER_TYPES::NORMAL;

			Farmer farmer(FARMER_TYPES::NORMAL, wavesPassed);

			farmers.push_back(farmer);

			farmerRespawnTimer.restart();
		}
	}
}
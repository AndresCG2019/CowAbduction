#include<iostream>
#include<sstream>
#include<vector>
#include"SFML\Graphics.hpp"
#include"SFML\Window.hpp"
#include"SFML\System.hpp"

int main()
{
	//Init game
	float gridSizeF = 100.f;
	unsigned gridSizeU = static_cast<unsigned>(gridSizeF);
	float dt = 0.f;
	sf::Clock dtClock;
	sf::Vector2i mousePosScreen;
	sf::Vector2i mousePosWindow;
	sf::Vector2f mousePosView;
	sf::Vector2u mousePosGrid;
	sf::Font font;
	font.loadFromFile("Fonts/Dosis-Light.ttf");
	sf::Text text;
	text.setCharacterSize(30);
	text.setFillColor(sf::Color::White);
	text.setFont(font);
	text.setPosition(20.f, 20.f);
	text.setString("TEST");

	sf::Texture grassTexture;
	grassTexture.loadFromFile("Textures/grass.png");

	sf::Texture playerTexture;
	playerTexture.loadFromFile("Textures/player.png");

	sf::Texture cowTexture;
	cowTexture.loadFromFile("Textures/cow.png");

	sf::RectangleShape movingRect(sf::Vector2f(100.f, 100.f));
	movingRect.setTexture(&cowTexture);
	sf::Vector2f rectPosition(500.f, 500.f); // posición inicial en el mundo
	float rectSpeed = 50.f; // velocidad en píxeles por segundo


	//Init window
	sf::RenderWindow window(sf::VideoMode(1920, 1080), "SFML works!");
	window.setFramerateLimit(120);

	//Init window
	sf::View view;
	view.setSize(1920.f, 1080.f);
	// coloca el centro de la vista en el centro de la ventana
	view.setCenter(window.getSize().x / 2.f, window.getSize().y / 2.f);
	float viewSpeed = 500.f;

	window.setView(view);

	//Init game elements
	sf::RectangleShape shape(sf::Vector2f(gridSizeF, gridSizeF));

	const int mapSize = 100;

	std::vector<std::vector<sf::RectangleShape>> tileMap;

	tileMap.resize(mapSize, std::vector<sf::RectangleShape>());


	// en este ciclo se llena el dato (mas no se dibujan) los tiles que llenaran la pantalla
	for (int x = 0; x < mapSize; x++)
	{
		tileMap[x].resize(mapSize, sf::RectangleShape());
		for (int y = 0; y < mapSize; y++)
		{
			tileMap[x][y].setSize(sf::Vector2f(gridSizeF, gridSizeF));
			tileMap[x][y].setFillColor(sf::Color::White);
			tileMap[x][y].setOutlineThickness(1.f);
			tileMap[x][y].setOutlineColor(sf::Color::Black);
			tileMap[x][y].setTexture(&grassTexture);
			tileMap[x][y].setPosition(x * gridSizeF, y * gridSizeF);
		}
	}

	int fromX = 0;
	int toX = 0;
	int fromY = 0;
	int toY = 0;

	sf::RectangleShape tileSelector(sf::Vector2f(gridSizeF, gridSizeF));
	// se coloca al centro en el player para que este en el centro del view (el view se coloca en el centro de la pantalla mas arriba)
	// hecho para lograr que el view se mueva junto con el jugador
	tileSelector.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
	tileSelector.setTexture(&playerTexture);

	while (window.isOpen())
	{
		//Update dt
		dt = dtClock.restart().asSeconds();

		//Update mouse positions
		mousePosScreen = sf::Mouse::getPosition();
		mousePosWindow = sf::Mouse::getPosition(window);
		window.setView(view);
		mousePosView = window.mapPixelToCoords(mousePosWindow);
		if (mousePosView.x >= 0.f)
			mousePosGrid.x = mousePosView.x / gridSizeU;
		if (mousePosView.y >= 0.f)
			mousePosGrid.y = mousePosView.y / gridSizeU;
		window.setView(window.getDefaultView());

		//Update game elements
		//tileSelector.setPosition(mousePosGrid.x * gridSizeF, mousePosGrid.y * gridSizeF);

		//Update UI
		std::stringstream ss;
		ss << "Screen: " << mousePosScreen.x << " " << mousePosScreen.y << "\n"
			<< "Window: " << mousePosWindow.x << " " << mousePosWindow.y << "\n"
			<< "View: " << mousePosView.x << " " << mousePosView.y << "\n"
			<< "Grid: " << mousePosGrid.x << " " << mousePosGrid.y << "\n";

		text.setString(ss.str());

		//Events
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();
		}


		// Movimiento de izquierda a derecha
		rectPosition.x += rectSpeed * dt;

		// Opcional: rebote simple
		if (rectPosition.x > 800.f || rectPosition.x < 200.f)
			rectSpeed = -rectSpeed;

		movingRect.setPosition(rectPosition);


		//Update
		//Update input
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) //Left
		{
			tileSelector.move(-viewSpeed * dt, 0.f);
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) //Right
		{
			tileSelector.move(viewSpeed * dt, 0.f);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) //Up
		{
			tileSelector.move(0.f, -viewSpeed * dt);
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) //Down
		{
			tileSelector.move(0.f, viewSpeed * dt);
		}

		// Mover view (camara) cuando el jugador se acerca a los bordes
		// adaptado por mi solito sin usar internet ni nada :)
		if (tileSelector.getPosition().x > view.getCenter().x)
		{
			view.move(viewSpeed * dt, 0.f);
		}
		else if (tileSelector.getPosition().x < view.getCenter().x)
		{
			view.move(-viewSpeed * dt, 0.f);
		}
		if (tileSelector.getPosition().y > view.getCenter().y)
		{
			view.move(0.f, viewSpeed * dt);
		}
		else if (tileSelector.getPosition().y < view.getCenter().y)
		{
			view.move(0.f, -viewSpeed * dt);
		}

		//Render
		window.clear();

		//Render game elements
		window.setView(view);

		window.draw(shape);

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

		window.draw(movingRect);

		window.draw(tileSelector);

		//Render ui
		window.setView(window.getDefaultView());

		window.draw(text);

		//Done drawing
		window.display();
	}

	return 0;
}
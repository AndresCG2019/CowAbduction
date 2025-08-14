#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include "Cow.h"
#include "Farmer.h"
#include "Prop.h"
#include "Projectile.h"
#include "Player.h"

using namespace sf;
using namespace std;

class Game
{
private:
    float dt = 0.f;

    // Ventana
    float WindowWidth{ 800.0f };
    float WindowHeight{ 450.0f };
    VideoMode desktop = sf::VideoMode::getDesktopMode();
    String windowName{ "COW ABDUCTION" };
    RenderWindow window;

    // Tiempo
    Clock dtClock;
    Clock respawningCowsCD;
    Clock cowRespawnTimer;
    Clock respawningFarmersCD;
    Clock farmerRespawnTimer;
    Clock waveTextClock;

    // Recursos
    Font font;
    Texture grassTexture;
    Texture abductedCowTexture;
    Texture tree1Texture;
    Texture tree2Texture;
    Texture tree3Texture;
    Texture brokenTree;
    Texture rockTexture;

    SoundBuffer enemyDamageBuffer;
    Sound enemyDamageSound;
    Music mainTheme;

    // Textos
    Text abductionProgressText;
    Text abductedCowsText;
    Text waveStartText;
    Text gameOverText;

    // UI
    RectangleShape cowIcon;
    RectangleShape hpBar;
    RectangleShape hpBarBackground;
    RectangleShape atackBar;
    RectangleShape atackIcon;

    // Vista
    View view;

    // Entidades
    Player player;
    Projectile playerProjectile;

    vector<Cow> cows;
    vector<Farmer> farmers;
    vector<Farmer> soldiers;
    vector<Prop> props;
    vector<Projectile> projectiles;

    // Mapa
    vector<vector<RectangleShape>> tileMap;

    // Estado del juego
    int wavesPassed = 0;
    int abductedCows = 0;
    int respawnedCows = 0;
    int respawnedFarmers = 0;

    bool respawningCows = false;
    bool respawningFarmers = false;
    bool onGoingSoldierWave = false;

    // Métodos internos
    void Initialize();
    void Update();
    void Draw();

    void RespawnCows();
    void RespawnFarmers();
    void HandleSoldierWave();

public:
    Game();
    ~Game() = default;
    void Run();
};

#pragma once
#include"Creature.h"

using namespace sf;

class Cow : public Creature
{
public:	
	int abductionMeter = 0;
	int abductionMeterMax = 100;

	bool isMetalCow = true;
	bool hidden = false;

	//Constructor de la clase Cow
	Cow(Vector2f sizeParam);

	void Moo();

private:
	// se usa override porque se trata de un metodo virtual cuyo comportamiendo se esta sobrescribiendo
	void HandleAnimation() override;
	
	static Texture cowTexture; // Textura compartida (para no cargar la textura en cada instancia de la clase)
	static Texture metalCowTexture; // Textura compartida (para no cargar la textura en cada instancia de la clase)

	static SoundBuffer mooBuffer;
	static Sound mooSound;

	static bool textureLoaded;
	static bool bufferLoaded;

	static void LoadTextureOnce();
	static void LoadBufferOnce();
};

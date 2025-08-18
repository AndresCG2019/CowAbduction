#include"SFML\Graphics.hpp"
#include "Projectile.h"
#include"Globals.h"

Projectile::Projectile()
{
	this->setScale(2.f * scaleX, 2.f *  scaleY);
}

#include "Prop.h"
#include "Globals.h"

Prop::Prop(Vector2f scale, Texture& texture)
{
	this->setScale(scale.x * scaleX, scale.y * scaleY);
	this->setTexture(texture);
}

void Prop::SetInitialPosition(float x, float y)
{
	this->initPosX = x;
	this->initPosY = y;
}
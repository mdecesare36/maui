#pragma once
#include "WinHead.h"

class Colour
{
public:
	Colour(float r, float g, float b, float a = 1.0f) : colour(D2D1::ColorF(r, g, b)) { }
	Colour(const D2D1_COLOR_F& colour) : colour(colour) { }
	Colour(const D2D1::ColorF::Enum& c) : Colour(D2D1::ColorF(c)) {}
	D2D1_COLOR_F getD2D1Colour() const { return colour; }
	Colour inverse() const;
	Colour darken() const;
	Colour lighten() const;
	void setRainbow(float pc);
	void setAlpha(const float& a);

	void operator+=(const Colour& other);
	void operator+=(const float& other);
	void operator-=(const Colour& other);
	void operator*=(const float& other);
	Colour operator*(const float& other);
	Colour operator+(const float& other);

	operator D2D1_COLOR_F() const { return colour; }
private:
	D2D1_COLOR_F colour;
};
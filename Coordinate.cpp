#include "Coordinate.h"
#include "App.h"

//template <typename T>
Coordinate::Coordinate(App* pApp, float x, float y)
{
	//const float dpiScale = static_cast<float>(USER_DEFAULT_SCREEN_DPI) / static_cast<float>(GetDpiForWindow(hWnd));
	const float dpiScale = pApp->getDpiScale();

	dipX = x * dpiScale;
	dipY = y * dpiScale;
}

//template <typename T>
Coordinate::Coordinate(float dipx, float dipy)
{
	dipX = static_cast<float>(dipx);
	dipY = static_cast<float>(dipy);
}

void Coordinate::operator+=(const Coordinate& other)
{
	dipX += other.dipX; dipY += other.dipY;
}

void Coordinate::operator-=(const Coordinate& other) { dipX -= other.dipX; dipY -= other.dipY; }

Coordinate Coordinate::operator+(const Coordinate& other) const { auto copy = *this; copy += other; return copy; }

Coordinate Coordinate::operator-(const Coordinate& other) const { auto copy = *this; copy -= other; return copy; }
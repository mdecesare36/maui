#pragma once

#include "WinHead.h"

class App;

class Coordinate
{
public:
	//template <typename T>
	// Given physical pixels, construct a coordinate object
	Coordinate(App* pApp, float x, float y);

	// Given dips
	//template <typename T>
	Coordinate(float dipx, float dipy);

	void operator+=(const Coordinate& other);
	void operator-=(const Coordinate& other);
	Coordinate operator+(const Coordinate& other) const;
	Coordinate operator-(const Coordinate& other) const;

	float dipX, dipY; // x and y coords in direct2d dips
};
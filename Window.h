#pragma once

#include "WinHead.h"
#include "State.h"
#include "utility.h"
// Window class manages window function (given its handle) once it's up and running

class Window
{
public:
	Window(HWND h) : hWnd{ h } {}

	void setWindowText(LPCTSTR lpString);
	void alert(LPCTSTR text);

	UINT getDPI();
	HWND getHWnd() { return hWnd; }
	SIZE getSize();
	D2D1_SIZE_F getSizeDIP();
	void invalidateWindow();

private:
	HWND hWnd;
};
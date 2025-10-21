#pragma once

#include "WinHead.h"
#include "Widget.h"
#include "Root.h"

class App;

namespace MAUI
{
	class Mouse
	{
	public:
		Mouse();

		Mouse(const Mouse&) = delete;
		Mouse operator=(const Mouse&) = delete;

		enum class Type
		{
			Hand, Arrow, TextSelect
		};
		void setCursor(const Type& type);
		void setPreviousCursor();
		void modifyPreviousCursor(HCURSOR cursor);
		HCURSOR getPreviousCursor() { return prev; }

		Mouse(Mouse&) = delete;
		Mouse operator=(Mouse&) = delete;

		void setCurrentWidget(Widget* w, const Coordinate& childCoordinate);
		void mouseLeave();
		void mouseMove(const Coordinate&);
		void leftMouseDown();
		void leftMouseUp();
		void init(HWND hWnd, Root* root);
		bool isUnderMouse(Widget* w);
		void getMouseMoveMessages(Widget* w);
		void stopGettingMouseMoveMessages(Widget* w);

		Coordinate getChildCoords();
		Coordinate getGlobalCoords() { return coords; }

	private:
		HCURSOR hand = LoadCursor(NULL, IDC_HAND);
		HCURSOR arrow = LoadCursor(NULL, IDC_ARROW);
		HCURSOR textSelect = LoadCursor(NULL, IDC_IBEAM);

		HCURSOR prev = nullptr;

		Widget* current = nullptr; // the current widget under the mouse pointer

		void setUpTracking();
		bool tracking = false;
		HWND hWnd;
		Root* root;

		Coordinate coords{-1.0f, -1.0f};
		Coordinate delta{ 0.0f, 0.0f }; // The translation between actual coordinates and child coordinates for the current widget, such that coords + delta = childcoords
		App* pApp;

		std::unordered_set<Widget*> mouseMoveWidgets; // widgets that want mouse move messages
	};
}
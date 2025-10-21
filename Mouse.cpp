#include "Mouse.h"
#include "Exception.h"
#include "assert.h"

namespace MAUI
{
	Mouse::Mouse()
	{
	}

	void Mouse::setCursor(const Type& type)
	{
		HCURSOR next = nullptr;
		switch (type)
		{
		case Type::Hand:
			next = hand;
			break;
		case Type::Arrow:
			next = arrow;
			break;
		case Type::TextSelect:
			next = textSelect;
			break;
		default:
			assert(false);
		}
		prev = SetCursor(next);
	}

	void Mouse::setPreviousCursor()
	{
		prev = SetCursor(prev);
	}

	// change the previous cursor (use with care)
	void Mouse::modifyPreviousCursor(HCURSOR cursor)
	{
		prev = cursor;
	}

	void Mouse::setCurrentWidget(Widget* w, const Coordinate& childCoordinate)
	{
		assert(w);
		delta = childCoordinate - coords;
		if (w != current)
		{
			if (current)
				current->mouseLeave();
			current = w;
			current->mouseEnter();
		}
	}

	void Mouse::mouseLeave()
	{
		if (current)
		{
			current->mouseLeave();
		}
		auto it = mouseMoveWidgets.begin();
		while (it != mouseMoveWidgets.end())
		{
			Widget* w = *it;
			it++;
			w->leftMouseUpOutside();
		}
		current = nullptr;
		tracking = false;
	}

	void Mouse::mouseMove(const Coordinate& c)
	{
		coords = c;
		if (!tracking) setUpTracking();
		if (current && current->contains(c))
		{
			if (!current->mouseMove(c + delta))
				root->mouseMove(c);
		}
		else
			root->mouseMove(c);

		auto it = mouseMoveWidgets.begin();
		while (it != mouseMoveWidgets.end())
		{
			Widget* w = *it;
			it++;
			w->mouseMoveOutside();
		}
	}

	void Mouse::leftMouseDown()
	{
		root->setFocussedWidget(current);
		if (current)
			current->leftMouseDown(coords + delta);
	}

	void Mouse::leftMouseUp()
	{
		if (current)
			current->leftMouseUp(coords + delta);

		auto it = mouseMoveWidgets.begin();
		while (it != mouseMoveWidgets.end())
		{
			Widget* w = *it;
			it++;
			w->leftMouseUpOutside();
		}
	}

	void Mouse::init(HWND hWnd, Root* root)
	{
		this->hWnd = hWnd;
		this->root = root;
		setUpTracking();
	}

	void Mouse::setUpTracking()
	{
		// set up tracking
		CUSTASSERT(!tracking);
		TRACKMOUSEEVENT tme;
		tme.cbSize = sizeof(TRACKMOUSEEVENT);
		tme.dwFlags = TME_LEAVE;
		tme.hwndTrack = hWnd;
		BOOL ret = TrackMouseEvent(&tme);
		if (!ret) WINTHROW;
		tracking = true;
	}

	bool Mouse::isUnderMouse(Widget* w)
	{
		return w == current;
	}

	void Mouse::getMouseMoveMessages(Widget* w)
	{
		mouseMoveWidgets.insert(w);
	}

	void Mouse::stopGettingMouseMoveMessages(Widget* w)
	{
		mouseMoveWidgets.erase(w);
	}

	Coordinate Mouse::getChildCoords()
	{
		CUSTASSERT(current);
		return { coords.dipX + delta.dipX, coords.dipY + coords.dipY };
	}
}
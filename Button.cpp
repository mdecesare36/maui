#include "Button.h"
#include <assert.h>
#include "Mouse.h"
#include <thread>
#include "App.h"

namespace MAUI
{
	Button::Button(
		std::function<void(Button*, void*)> press,
		std::function<void(Button*, void*)> release,
		void* state,
		std::wstring label
	) : press{ press }, release{ release }, label{ label }
	{
		this->state = std::move(state);
	}

	void Button::setActive()
	{
		active = true;
		if (getApp()->mouse.isUnderMouse(this))
		{
			//mouseEnter();
		}
	}

	void Button::mouseEnter()
	{
		if (active)
			getApp()->mouse.setCursor(cursor);
		else
			getApp()->mouse.setCursor(Mouse::Type::Arrow);
	}

	void Button::mouseLeave()
	{
		getApp()->mouse.setPreviousCursor();
		pressed = false;
	}

	void Button::leftMouseDown(const Coordinate& c)
	{
		if (isActive())
		{
			setDepressed();
			pressed = true;
			auto t = std::thread(press, this, state);
			t.detach();
		}
	}

	void Button::leftMouseUp(const Coordinate& c)
	{
		if (isActive() && pressed)
		{
			// thread can reactivate the button when it's done
			setInactive();
			auto t = std::thread(release, this, state);
			t.detach();
		}
	}

	void Button::setInactive()
	{
		mouseLeave();
		auto& mouse = getApp()->mouse;
		mouse.setCursor(Mouse::Type::Arrow);
		active = false;
	}

	void Button::keyDown(WPARAM keyCode)
	{
		if (keyCode == VK_RETURN)
			leftMouseDown({0.0f, 0.0f});
	}

	void Button::keyUp(WPARAM keyCode)
	{
		if (keyCode == VK_RETURN)
			leftMouseUp({ 0.0f, 0.0f });
	}

	RectangleButton::RectangleButton(
		std::function<void(Button*, void*)> press,
		std::function<void(Button*, void*)> release,
		void* state,
		std::wstring label,
		float padding,
		const Colour& textColour
	) : Button{ press, release, std::move(state), label },
		text{ Button::label, Text::Format::TextDefault(font_size), textColour },
		padding{ padding }, textColour{ textColour }
	{
	}

	void RectangleButton::beginFocus()
	{
		text.setColour(D2D1::ColorF::CornflowerBlue);
	}

	void RectangleButton::endFocus()
	{
		text.setColour(textColour);
	}

	void RectangleButton::privCreateDeviceDependentResources(const RenderTarget& renderTarget)
	{
		Button::privCreateDeviceDependentResources(renderTarget);
	}

	void RectangleButton::privDraw(const RenderTarget& renderTarget)
	{
		getRect()->draw(renderTarget);
		const auto prev = renderTarget.addTranslation(padding, padding);
		text.draw(renderTarget);
		renderTarget.setTransformation(prev);
	}

	void RectangleButton::forEachChild(const std::function<void(Widget*)>& f)
	{
		f(&text);
	}

	void RectangleButton::calculateSize()
	{
		auto size = text.getSize();
		size.height += 2.0f * padding;
		size.width += 2.0f * padding;
		setSize(size);
		getRect()->setRect(getSizeAsRect());
	}

	SolidRectangleButton::SolidRectangleButton(
		std::function<void(Button*, void*)> press,
		std::function<void(Button*, void*)> release,
		void* state,
		std::wstring label,
		float padding,
		const Colour& colour
	)
		: RectangleButton(press, release, state, label, padding),
		rect{ colour, RectangleButton::getSizeAsRect() }, base{colour}
	{
		addChildResource(&rect);
	}

	Rectangle* SolidRectangleButton::getRect()
	{
		return &rect;
	}

	void SolidRectangleButton::setRaised()
	{
		rect.setColour(base);
	}
	void SolidRectangleButton::setDepressed()
	{
		rect.setColour(base.darken());
	}

	GradientRectangleButton::GradientRectangleButton(
		std::function<void(Button*, void*)> press,
		std::function<void(Button*, void*)> release,
		void* state,
		std::wstring label,
		float padding,
		const Colour& first,
		const Colour& last
	)
		: RectangleButton{ press, release, state, label, padding },
		rect{ first, last, RectangleButton::getSizeAsRect() }
	{
		addChildResource(&rect);
	}

	Rectangle* GradientRectangleButton::getRect()
	{
		return &rect;
	}

	RoundedSolidRectangleButton::RoundedSolidRectangleButton(
		std::function<void(Button*, void*)> press,
		std::function<void(Button*, void*)> release,
		void* state,
		std::wstring label,
		float padding,
		const Colour& bgColour,
		const Colour& textColour,
		float radPercent
	) 
		: RectangleButton(press, release, state, label, padding, textColour),
		rect{ bgColour, RectangleButton::getSizeAsRect(), 0.0f, 0.0f},
		percent{ radPercent },
		base{ bgColour }

	{
		addChildResource(&rect);
		calculateSize();
	}

	ButtonUpAnimator::ButtonUpAnimator(RectangleButton& button)
		: button{ button }
	{
		originalPadding = button.padding;
	}

	void ButtonUpAnimator::animationFunc(float percentComplete)
	{
		button.padding = originalPadding + (percentComplete * originalPadding * 0.5f);
		button.calculateSize();
		button.getParent()->recalculateLayout();
	}

	void ButtonUpAnimator::goUp()
	{
		if (isActive())
		{
			// Need to reverse
			reverse();
		}
		else
		{
			if (button.padding == originalPadding)
				beginAnimation(anim_time, func);
		}
	}

	void ButtonUpAnimator::goDown()
	{
		if (isActive())
		{
			reverse();
		}
		else
		{
			if (button.padding != originalPadding)
			{
				beginAnimation(anim_time, func);
				setProgress(anim_time);
				reverse();
			}
		}
	}

	Rectangle* RoundedSolidRectangleButton::getRect()
	{
		return &rect;
	}

	void RoundedSolidRectangleButton::calculateSize()
	{
		RectangleButton::calculateSize();
		auto rad = RoundedSolidFillRectangle::calculateRadii(percent, getSize());
		rect.setXYRad(rad, rad);
	}

	void RoundedSolidRectangleButton::setRaised()
	{
		rect.setColour(base);
	}

	void RoundedSolidRectangleButton::setDepressed()
	{
		rect.setColour(base + -0.1f);
	}

	void RoundedSolidRectangleButton::mouseEnter()
	{
		RectangleButton::mouseEnter();
		rect.setColour(base + 0.2f);
	}

	void RoundedSolidRectangleButton::mouseLeave()
	{
		RectangleButton::mouseLeave();
		rect.setColour(base);
	}

	D2D1_RECT_F RectangleButton::getSizeAsRect()
	{
		const auto size = getSize();
		D2D1_RECT_F rect;
		rect.top = 0.0f;
		rect.bottom = size.height;
		rect.left = 0.0f;
		rect.right = size.width;
		return rect;
	}

	void RectangleButton::mouseEnter()
	{
		Button::mouseEnter();
		if (isActive())
			animator.goUp();
	}

	void RectangleButton::mouseLeave()
	{
		Button::mouseLeave();
		if (isActive()) animator.goDown();
	}
}
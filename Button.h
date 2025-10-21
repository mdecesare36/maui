#pragma once

#include "Drawable.h"
#include "Widget.h"
#include "Rectangle.h"
#include "Text.h"
#include "DeviceDependentResource.h"
#include <functional>
#include <memory>
#include <string>
#include "Animation.h"
#include "Mouse.h"

namespace MAUI
{
	class RectangleButton;

	class ButtonUpAnimator : public Animator
	{
	public:
		ButtonUpAnimator(RectangleButton& button);
		void goUp();
		void goDown();

	private:
		static constexpr ms anim_time = 200.0f;
		static constexpr float anim_perc = 0.05f;
		static constexpr auto func = Animator::FunctionType::EaseInOutCubic;

		virtual void animationFunc(float) override;
		RectangleButton& button;
		float originalPadding;
	};

	class Button : public Widget, public MButton_
	{
	public:
		Button(const Button&) = delete;
		Button(
			std::function<void(Button*, void*)> press,
			std::function<void(Button*, void*)> release,
			void* state,
			std::wstring label
		);
		virtual void setActive() override;
		virtual void setInactive() override;
		bool isActive() { return active; }
		virtual void updateAvailableSize(const Size&) { } // do nothing
		virtual void keyDown(WPARAM keyCode) override;
		virtual void keyUp(WPARAM keyCode) override;

	private:
		std::function<void(Button*, void*)> press;
		std::function<void(Button*, void*)> release;
		void* state;

		virtual void setRaised() = 0;
		virtual void setDepressed() = 0;

		bool active = true;
		static constexpr auto cursor = Mouse::Type::Hand;

	protected:
		bool pressed = false;
		bool hovering = false;
		std::wstring label;
		virtual void mouseEnter() override;
		virtual void mouseLeave() override;
		virtual void leftMouseDown(const Coordinate& c) override;
		virtual void leftMouseUp(const Coordinate& c) override;
	};

	class RectangleButton : public Button
	{
	public:
		friend class ButtonUpAnimator;

		RectangleButton(
			std::function<void(Button*, void*)> press,
			std::function<void(Button*, void*)> release,
			void* state,
			std::wstring label,
			float padding,
			const Colour& textColour = D2D1::ColorF::Black
		);
		RectangleButton(RectangleButton&&) = default;
		RectangleButton& operator=(RectangleButton&&) = default;
		
		virtual void beginFocus() override;
		virtual void endFocus() override;

	protected:

		D2D1_RECT_F getSizeAsRect();
		virtual void mouseEnter() override;
		virtual void mouseLeave() override;
		virtual void calculateSize();

	private:
		static constexpr float font_size = 14.0f;		

		virtual void privDraw(const MAUI::RenderTarget& renderTarget) override;
		virtual void forEachChild(const std::function<void(Widget*)>& f) override;
		virtual Rectangle* getRect() = 0;

		Text text;
		const Colour textColour;

		float padding;
		bool buttonBig = false;

		ButtonUpAnimator animator{ *this };
		void privCreateDeviceDependentResources(const MAUI::RenderTarget& renderTarget) override;
	};

	class SolidRectangleButton : public RectangleButton
	{
	public:
		SolidRectangleButton(
			std::function<void(Button*, void*)> press,
			std::function<void(Button*, void*)> release,
			void* state,
			std::wstring label,
			float padding,
			const Colour& c = D2D1::ColorF::LightGray
		);

	private:

		virtual Rectangle* getRect() override;
		virtual void setRaised() override;
		virtual void setDepressed() override;

		SolidFillRectangle rect;
		Colour base;
	};

	class GradientRectangleButton : public RectangleButton
	{
	public:
		GradientRectangleButton(
			std::function<void(Button*, void*)> press,
			std::function<void(Button*, void*)> release,
			void* state,
			std::wstring label,
			float padding,
			const Colour& first = D2D1::ColorF::LightGray,
			const Colour& last = D2D1::ColorF::DarkGray
		);

	private:
		virtual Rectangle* getRect() override;

		GradientFillRectangle rect;
	};

	class RoundedSolidRectangleButton : public RectangleButton
	{
	public:
		RoundedSolidRectangleButton(
			std::function<void(Button*, void*)> press,
			std::function<void(Button*, void*)> release,
			void* state,
			std::wstring label,
			float padding,
			const Colour& bgColour = D2D1::ColorF::White,
			const Colour& textColour = D2D1::ColorF::Black,
			float radPercent = 0.5f
		);

	private:
		RoundedSolidFillRectangle rect;

		float percent;

		virtual Rectangle* getRect() override;

		virtual void calculateSize() override;
		virtual void setRaised() override;
		virtual void setDepressed() override;
		virtual void mouseEnter() override;
		virtual void mouseLeave() override;

		Colour base;
	};
}
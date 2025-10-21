#pragma once

#include "Drawable.h"
#include "Rectangle.h"
#include "Animation.h"

// Caret is a part of the app class: only one caret per app

namespace MAUI
{
	class Caret : public Drawable
	{
	public:
		Caret(const float& width = def_width);

		void show();
		void hide();
		void setHeight(float height);
		void pauseAnimation();
		void continueAnimation();

	private:

		class CaretAnimator : public Animator
		{
		public:
			CaretAnimator(Caret& caret);
			void beginAnimation();

		private:
			Caret& caret;

			virtual void animationFunc(float percentComplete) override;
			virtual void animationEndFunc() override;

			ms duration = 0.0f;
			Animator::FunctionType type = Animator::FunctionType::Linear;
		};

		virtual void privDraw(const RenderTarget& renderTarget) override;
		virtual void privCreateDeviceDependentResources(const RenderTarget& target) override {}

		SolidFillRectangle rect;
		bool shouldDraw = false;
		CaretAnimator animator;
		float width;

		void setTransparency(const float& t);

		static constexpr float def_width = 1.0f;
		static constexpr D2D1_COLOR_F def_colour{ 0.1f, 0.1f, 0.1f, 1.0f };
		static constexpr float initialHeight = 20.0f;
		static constexpr ms def_duration = 1000.0f;
		static constexpr auto ftype = Animator::FunctionType::Linear;
	};	
}
#include "Caret.h"

namespace MAUI
{
	Caret::Caret(const float& width)
		: rect{ def_colour, { 0.0f, 0.0f, width, initialHeight } },
		animator{ *this }, width{ width }
	{
		addChildResource(&rect);
	}

	void Caret::show()
	{
		shouldDraw = true;
		animator.beginAnimation();
	}

	void Caret::hide()
	{
		shouldDraw = false;
		animator.stopAnimation();
	}

	void Caret::setHeight(float h)
	{
		rect.setRect({ 0.0f, 0.0f, width, h });
	}

	void Caret::privDraw(const RenderTarget& renderTarget)
	{
		if (shouldDraw)
			rect.draw(renderTarget);
	}

	void Caret::pauseAnimation()
	{
		animator.stopAnimation();
		setTransparency(1.0f);
	}

	void Caret::continueAnimation()
	{
		animator.beginAnimation();
	}

	void Caret::setTransparency(const float& t)
	{
		Colour c = def_colour;
		c.setAlpha(t);
		rect.setColour(c);
	}

	Caret::CaretAnimator::CaretAnimator(Caret& caret)
		: caret{ caret }
	{

	}

	void Caret::CaretAnimator::animationFunc(float percentComplete)
	{
		// One cycle from on -> off
		if (percentComplete > 0.5f)
		{
			caret.setTransparency(0.0f);
		}
		else
		{
			caret.setTransparency(max(percentComplete * 6.0f, 1.0f));
		}
	}

	void Caret::CaretAnimator::animationEndFunc()
	{
		//MessageBox(NULL, L"Animation ended", L"Msg", MB_OK);
		beginAnimation();		
	}

	void Caret::CaretAnimator::beginAnimation()
	{
		Animator::beginAnimation(def_duration, ftype);
	}
}
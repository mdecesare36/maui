#include "Animation.h"
#include <assert.h>

template <typename T>
T cube(T t)
{
	return t * t * t;
}

namespace MAUI
{
	AnimationManager& AnimationManager::getInstance()
	{
		static AnimationManager man;
		return man;
	}

	void AnimationManager::update()
	{
		auto now = std::chrono::high_resolution_clock::now();

		ms delta = static_cast<ms>(std::chrono::duration_cast<std::chrono::milliseconds>(now - prevTime).count());

		prevTime = now;

		// time is in milliseconds

		if (animators.size() != 0)
		{
			auto it = animators.begin();
			while (it != animators.end())
			{
				Animator* a = *it;
				it++;
				a->update(delta);
			}
		}
	}

	void AnimationManager::addAnimation(Animator* a)
	{
		animators.insert(a);
	}

	AnimationManager::AnimationManager()
	{
		prevTime = std::chrono::high_resolution_clock::now();
	}

	// WARNING: Do not use while animation manager is in `update`
	void AnimationManager::removeAnimation(Animator* a)
	{
		animators.erase(a);
	}

	// duration in milliseconds
	Animator::Animator()
	{
		
	}

	Animator::~Animator()
	{
		// Remove this animation from the observers
		AnimationManager::getInstance().removeAnimation(this);
	}

	void Animator::animate()
	{
		animationFunc((this->*progFunc)());
	}

	void Animator::beginAnimation(ms duration, FunctionType funcType)
	{
		this->duration = duration;
		active = true;
		reversed = false;
		switch (funcType)
		{
		case FunctionType::Linear:
			progFunc = &Animator::linearProgression;
			break;
		case FunctionType::EaseInOutCubic:
			progFunc = &Animator::easeInOutCubic;
			break;
		default:
			assert(false);
		}
		progress = -1.0f; // signal that the next update should set it to 0
		// if already active, don't need to worry about duplicates as AnimationManager uses unordered_*set*
		AnimationManager::getInstance().addAnimation(this);
	}

	void Animator::endAnimation()
	{
		progress = 0.0f;
		active = false;

		animationEndFunc();
	}

	// returns true if this animator needs to be removed after
	void Animator::update(ms delta)
	{
		if (paused) return;
		assert(active);
		if (reversed)
		{
			progress -= delta;
			if (progress <= 0.0f)
			{
				AnimationManager::getInstance().removeAnimation(this);
				progress = 0.0f;
				animate();
				endAnimation();
				return;
			}
		}
		else
		{
			if (progress < 0.0f)
			{
				// start of animation
				progress = 0.0f;
			}
			else
			{
				progress += delta;
			}

			if (progress >= duration)
			{
				AnimationManager::getInstance().removeAnimation(this);
				progress = duration;
				animate();
				endAnimation();
				return;
			}		
		}
		animate();
	}

	float Animator::linearProgression()
	{
		return progress / duration;
	}

	void Animator::reverse()
	{
		reversed = !reversed;
	}

	NumericAnimator::NumericAnimator(float* val)
		: val{ val }
	{
	}

	void NumericAnimator::animationFunc(float percentComplete)
	{
		*val = prev + (percentComplete * diff);
	}

	float Animator::easeInOutCubic()
	{
		auto rat = progress / duration;
		return (-2.0f * cube(rat - 0.5f)) + (1.5f * rat) - 0.25f;
	}

	void Animator::stopAnimation()
	{
		if (active)
		{
			AnimationManager::getInstance().removeAnimation(this);
			endAnimation();
		}
	}

	void Animator::setProgress(float p)
	{
		assert(p <= duration);
		assert(active);
		progress = p;
		animate();
	}

	void Animator::pause()
	{
		paused = true;
	}

	void Animator::resume()
	{
		paused = false;
	}

	void NumericAnimator::beginAnimation(ms duration, FunctionType funcType, float final)
	{
		Animator::beginAnimation(duration, funcType);
		diff = final - *val;
		prev = *val;
		this->final = final;
	}
}
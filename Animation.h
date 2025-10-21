#pragma once

#include <unordered_set>
#include <chrono>

typedef float ms;

namespace MAUI
{
	class Animator;

	class AnimationManager
	{
		// a singleton class, but should only be used in a single thread
		// (UI thread) so this implementation is fine
		// in charge of notifying all animation objects of any changes
	public:
		AnimationManager(AnimationManager&) = delete;
		AnimationManager& operator=(const AnimationManager&) = delete;

		static AnimationManager& getInstance();

		void update();
		void addAnimation(Animator*);
		void removeAnimation(Animator*);

	private:
		// private constructor
		AnimationManager();
		std::chrono::high_resolution_clock::time_point prevTime;
		std::unordered_set<Animator*> animators;
	};

	class Animator
	{
	public:
		enum class FunctionType
		{
			Linear, EaseInOutCubic
		};

		Animator();
		virtual ~Animator();
		void update(ms delta);
		virtual void beginAnimation(ms duration, FunctionType funcType);
		
		bool isActive() { return active; }

		void stopAnimation();
		void reverse();
		void setProgress(float);
		void pause();
		void resume();

	private:
		typedef float (Animator::*ProgressionFunction)();

		float linearProgression(void);
		float easeInOutCubic(void);

		ms progress = 0.0f; // measured in ms
		ms duration = 0.0f;
		bool active = false;
		bool reversed = false;
		bool paused = false;
		ProgressionFunction progFunc = &Animator::linearProgression;

		void animate(void);
		void endAnimation(void);

		virtual void animationFunc(float percentComplete) = 0;
		virtual void animationEndFunc(void) {};
	};

	class NumericAnimator : public Animator
	{
	public:
		NumericAnimator(float* val);
		void beginAnimation(ms duration, FunctionType funcType, float final);

	private:
		float* val;
		float diff = 0.0f;
		float prev = 0.0f;
		float final = 0.0f;

		virtual void animationFunc(float percentComplete) override;
	};
}
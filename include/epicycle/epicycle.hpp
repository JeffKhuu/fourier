#pragma once
#include "raylib.h"
#include "raymath.h"
#include <cmath>

constexpr float CYCLE_THICKNESS = 0.5f;
constexpr Color CYCLE_COLOR = RAYWHITE;
constexpr Color DARKER_GRAY = {23, 23, 23, 255};

class Cycle {
	float radius;
	/// Period of the cycle in seconds
	float period;
	float phase;

  public:
	Cycle(float radius, float period, float phase)
	    : radius{radius}, period{period}, phase{phase} {}

	void draw(Vector2 pos) {
		DrawLineEx(pos, Vector2Add(pos, getTip()), CYCLE_THICKNESS,
		           CYCLE_COLOR);
		DrawCircleLines(pos.x, pos.y, radius, DARKER_GRAY);
	}
	friend bool operator>(const Cycle &a, const Cycle &b) {
		return a.radius > b.radius;
	}

	/// Returns the rotating vector at the current time
	Vector2 getTip() {
		float time = GetTime();

		float newX = radius * cos(2 * PI * time * period + phase);
		float newY = radius * sin(2 * PI * time * period + phase);
		return {newX, newY};
	}
};

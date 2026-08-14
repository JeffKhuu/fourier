#pragma once

#include "epicycle.hpp"
#include "raylib.h"
#include <algorithm>
#include <cstdint>
#include <vector>
constexpr uint16_t MAX_POINTS = 8192;

class CycleImage {
	const std::vector<Cycle> cycles;
	std::vector<Vector2> path;

  public:
	CycleImage(std::vector<Cycle> cycles) : cycles{cycles} {
		path.reserve(MAX_POINTS);
	};

	void draw(const Vector2 &pos) {
		Vector2 point =
		    std::ranges::fold_left(cycles, pos, [](Vector2 prev, Cycle cycle) {
			    cycle.draw(prev);
			    return Vector2Add(prev, cycle.getTip());
		    });

		path.emplace_back(point);
		DrawLineStrip(path.data(), path.size(), BLUE);
	}
	void clear() { path.clear(); }
};

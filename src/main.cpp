#include "dft.hpp"
#include "epicycle/cycleImage.hpp"
#include "epicycle/epicycle.hpp"
#include "nanosvg.h"
#include "raylib.h"
#include "raymath.h"
#include "svg.hpp"
#include <algorithm>
#include <complex>
#include <print>
#include <ranges>
#include <vector>

using namespace std;

int main() {
	constexpr int N = 20;

	const int32_t SCREEN_WIDTH = 1250, SCREEN_HEIGHT = 1250;
	const float ZOOM_SCALE = 0.1f;

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Fourier Series");

	Camera2D camera;
	camera.target = (Vector2){0, 0};
	camera.offset = (Vector2){SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f};
	camera.rotation = 0.0f;
	camera.zoom = 3.0f;

	SetTargetFPS(60);
	Vector2 prevMousePos = GetMousePosition();
	vector<Cycle> cycles;
	cycles.reserve(N);

	// Load an SVG image and sample the points required for the discrete fourier
	// transform
	struct NSVGimage *image;
	image = nsvgParseFromFile("../resources/bingle.svg", "px", 96);
	if (image == nullptr) {
		print(stderr, "Could not find an SVG in the given path");
		return 1;
	}
	if (image->shapes == nullptr) {
		print(stderr, "Could not find any shapes in the given SVG image");
		return 1;
	}
	NSVGshape *shapes = image->shapes;
	if (shapes->paths == nullptr) {
		print(stderr, "Could not find any paths in the given shapes");
		return 1;
	}
	NSVGpath *path = shapes->paths;

	TraceLog(LOG_INFO, "SVG Loaded");

	const vector<Vector2> points =
	    samplePath(path, N);  // NOTE:  might need to figure out a way to
	                          // evenly space out samples
	TraceLog(LOG_INFO, "%d Points Sampled", points.size());
	nsvgDelete(image);

	// Convert each Vector2 into a complex number
	const vector<complex<double>> x = std::ranges::to<vector>(
	    points | views::transform([](Vector2 point) {
		    return std::complex<double>(point.x, point.y);
	    }));

	// Apply the discrete fourier transform
	const auto X = dft(x);
	TraceLog(LOG_INFO, "Fourier Transform Complete");

	// Build the vector of epicycles
	for (int k = 0; k < X.size(); ++k) {
		auto X_k = X[k];
		float radius = static_cast<float>(std::abs(X_k));
		float freq = static_cast<float>(k);
		if (k > X.size() / 2) {
			freq = static_cast<float>(k - static_cast<int>(X.size()));
		}
		float phase = static_cast<float>(atan2(X_k.imag(), X_k.real()));
		cycles.emplace_back(Cycle{radius, freq / 5.0f, phase});
	}
	std::sort(cycles.begin() + 1, cycles.end(),
	          [](const Cycle &a, const Cycle &b) { return a > b; });

	TraceLog(LOG_INFO, "All Epicycles Constructed");
	// Build the epicycle image
	CycleImage img{cycles};

	while (!WindowShouldClose())  // Detect window close button or ESC key
	{
		float mouseDelta = GetMouseWheelMove();

		float newZoom = camera.zoom + mouseDelta * ZOOM_SCALE;
		if (newZoom <= 0) newZoom = 0.01f;

		camera.zoom = newZoom;

		Vector2 thisPos = GetMousePosition();

		Vector2 delta = Vector2Subtract(prevMousePos, thisPos);
		prevMousePos = thisPos;

		if (IsMouseButtonDown(0))
			camera.target =
			    GetScreenToWorld2D(Vector2Add(camera.offset, delta), camera);
		if (IsKeyPressed(KEY_SPACE)) { img.clear(); }

		BeginDrawing();
		ClearBackground(BLACK);
		BeginMode2D(camera);
		{ img.draw((Vector2){0, 0}); }
		EndMode2D();
		EndDrawing();
	};
}

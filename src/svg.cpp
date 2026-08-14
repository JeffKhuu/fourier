#include "svg.hpp"

std::vector<Vector2> samplePath(NSVGpath *path, int samplesPerSegment) {
	std::vector<Vector2> points;
	float *pts = path->pts;
	for (int i = 0; i < path->npts - 1; i += 3) {
		// pts[0,1] = start, pts[2,3] = ctrl1, pts[4,5] = ctrl2, pts[6,7] = end
		float *p0 = &pts[i * 2];
		float *p1 = &pts[(i + 1) * 2];
		float *p2 = &pts[(i + 2) * 2];
		float *p3 = &pts[(i + 3) * 2];

		for (int j = 0; j < samplesPerSegment; ++j) {
			float t = (float)j / samplesPerSegment;
			float u = 1.0f - t;
			float tt = t * t;
			float uu = u * u;
			float uuu = uu * u;
			float ttt = tt * t;

			// Cubic Bézier formula
			float x = uuu * p0[0] + 3 * uu * t * p1[0] + 3 * u * tt * p2[0] +
			          ttt * p3[0];
			float y = uuu * p0[1] + 3 * uu * t * p1[1] + 3 * u * tt * p2[1] +
			          ttt * p3[1];
			points.push_back({x, y});
		}
	}
	return points;
}

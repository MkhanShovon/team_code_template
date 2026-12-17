/**
 * Author: BUET_Orion
 * Date: 2026-12-17
 * License: CC0
 * Description: Sorts points counter-clockwise by angle around pivot O,
 * starting from the ray O->A (points on that ray come first). Points at
 * the same angle: closer to O first. Points equal to O come first. A != O.
 * Usage: angleSort(v, P(0, 0), P(1, 0)); // atan2 order from the +x axis
 * Time: O(N \log N)
 * Status: tested
 */
#pragma once

#include "Point.h"

template<class P> void angleSort(vector<P>& v, P O, P A) {
	auto half = [&](P p) { // false: angle in [0, pi), true: [pi, 2pi)
		int c = sgn(O.cross(A, p));
		return c < 0 || (c == 0 && sgn((A - O).dot(p - O)) < 0);
	};
	sort(vr(v), [&](P p, P q) {
		bool hp = half(p), hq = half(q);
		if (hp != hq) return hp < hq;
		int c = sgn(O.cross(p, q));
		if (c) return c > 0;
		return (p - O).dist2() < (q - O).dist2();
	});
}

/**
 * Author: BUET_Orion
 * Date: 2026-12-17
 * License: CC0
 * Description: Static array, queries on a[l..r] (1-indexed, inclusive):
 * kth(l, r, k) = k-th smallest (k = 1 is the minimum),
 * LTE(l, r, x) = how many values <= x, count(l, r, x) = how many equal x,
 * sum(l, r, x) = sum of values <= x. Every value must lie in [lo, hi]
 * (negatives fine). The constructor reorders the vector, so build from a copy.
 * Usage: vll a = {1, 2, 1, 3, 5}, b = a; WT t(vr(b), -1e9, 1e9);
 * t.kth(1, 5, 3) = 2, t.LTE(2, 4, 2) = 2, t.count(1, 5, 1) = 2
 * Time: O(\log(hi - lo)) per query, O(N \log(hi - lo)) build and memory
 * Status: tested
 */
#pragma once

struct WT {
	typedef vll::iterator It;
	ll lo, hi;
	WT *L = 0, *R = 0;
	vll b, c; // b: prefix count going left, c: prefix sums
	WT(It fr, It to, ll x, ll y) : lo(x), hi(y) {
		if (fr >= to) return;
		ll mid = (lo + hi) >> 1;
		auto f = [mid](ll v) { return v <= mid; };
		b = c = {0};
		for (It it = fr; it != to; it++)
			b.push_back(b.back() + f(*it)), c.push_back(c.back() + *it);
		if (lo == hi) return;
		It p = stable_partition(fr, to, f);
		L = new WT(fr, p, lo, mid), R = new WT(p, to, mid + 1, hi);
	}
	ll kth(ll l, ll r, ll k) {
		if (l > r) return 0;
		if (lo == hi) return lo;
		ll lb = b[l - 1], rb = b[r], in = rb - lb;
		if (k <= in) return L->kth(lb + 1, rb, k);
		return R->kth(l - lb, r - rb, k - in);
	}
	ll LTE(ll l, ll r, ll x) {
		if (l > r || x < lo) return 0;
		if (hi <= x) return r - l + 1;
		ll lb = b[l - 1], rb = b[r];
		return L->LTE(lb + 1, rb, x) + R->LTE(l - lb, r - rb, x);
	}
	ll count(ll l, ll r, ll x) { return LTE(l, r, x) - LTE(l, r, x - 1); }
	ll sum(ll l, ll r, ll x) {
		if (l > r || x < lo) return 0;
		if (hi <= x) return c[r] - c[l - 1];
		ll lb = b[l - 1], rb = b[r];
		return L->sum(lb + 1, rb, x) + R->sum(l - lb, r - rb, x);
	}
};

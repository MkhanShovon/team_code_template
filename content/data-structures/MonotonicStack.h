/**
 * Author: BUET_Orion
 * Date: 2026-11-22
 * License: CC0
 * Description: Nearest index to the left/right whose value is
 * strictly smaller/greater than a[i]. If none: -1 for prev, n for next.
 * For smaller-or-equal / greater-or-equal, pass less\_equal /
 * greater\_equal to mono instead, e.g. mono(a, 0, less\_equal<ll>()).
 * Usage: a = {3, 1, 4, 2}
 * prevSmaller(a) = {-1, -1, 1, 1}, nextSmaller(a) = {1, 4, 3, 4}
 * prevGreater(a) = {-1, 0, -1, 2}, nextGreater(a) = {2, 2, 4, 4}
 * Time: O(N)
 * Status: tested
 */
#pragma once

// res[i] = nearest j (left if !nxt, right if nxt) with c(a[j], a[i])
template<class C> vll mono(const vll& a, bool nxt, C c) {
	ll n = len(a);
	vll res(n, nxt ? n : -1), st;
	fl(k, n) {
		ll i = nxt ? n - 1 - k : k;
		while (len(st) && !c(a[st.back()], a[i])) st.pop_back();
		if (len(st)) res[i] = st.back();
		st.push_back(i);
	}
	return res;
}
vll prevSmaller(const vll& a) { return mono(a, 0, less<ll>()); }
vll nextSmaller(const vll& a) { return mono(a, 1, less<ll>()); }
vll prevGreater(const vll& a) { return mono(a, 0, greater<ll>()); }
vll nextGreater(const vll& a) { return mono(a, 1, greater<ll>()); }

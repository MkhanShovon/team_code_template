/**
 * Author: BUET_Orion
 * Date: 2026-12-17
 * License: CC0
 * Description: Multiset with order statistics (duplicates allowed).
 * Use this instead of omset (less\_equal), whose erase/find/bounds break.
 * order\_of\_key(x) = number of elements strictly smaller than x,
 * find\_by\_order(k) = k-th smallest (0-indexed). Bounds return
 * iterators to pairs (value, id): read the value with it->first.
 * Usage: OrderedMultiset<ll> s; s.insert(5); s.insert(5); s.insert(7);
 * s.count(5) = 2, s.order_of_key(7) = 2, s.find_by_order(2) = 7,
 * s.erase(5) removes one 5 (does nothing if 5 is absent).
 * Time: O(\log N) per operation
 * Status: tested
 */
#pragma once

template<class T> struct OrderedMultiset {
	ll id = 0;
	oset<pair<T, ll>> st;
	void insert(T x) { st.insert({x, id++}); }
	void erase(T x) {
		auto it = st.lower_bound({x, 0});
		if (it != st.end() && it->first == x) st.erase(it);
	}
	ll order_of_key(T x) { return st.order_of_key({x, 0}); }
	ll count(T x) { return st.order_of_key({x, id}) - order_of_key(x); }
	bool has(T x) { return count(x) > 0; }
	T find_by_order(ll k) { return st.find_by_order(k)->first; }
	auto lower_bound(T x) { return st.lower_bound({x, 0}); }
	auto upper_bound(T x) { return st.upper_bound({x, id}); }
	ll size() { return len(st); }
	void clear() { st.clear(); id = 0; }
};

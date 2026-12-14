/*
* Tested: https://judge.beecrowd.com/en/problems/view/1392
* Topics: binary search
* Define function f and g then find first W wicht f(W) >= A
* g(a) = f(a) - f(W - a) find fisrt a wicht g(a) >= B
* answer is f(W - a).
*/
#include <bits/stdc++.h>
using namespace std;
#define optimizar_io ios_base::sync_with_stdio(false);cin.tie(0);
 
using ll = int64_t;

ll f(int w) {
	ll bill = 0;
	// [1, 100]
	if (w >= 100) {
		bill += 2LL * 100;
		w -= 100;
	}
	else {
		bill += 2LL * w;
		w = 0;
	}
	// [101, 10'000]
	if (w >= 9'900) {
		bill += 3LL * 9'900;
		w -= 9'900;
	}
	else {
		bill += 3LL * w;
		w = 0;
	}
	// [10'001, 1'000'000]
	if (w >= 990'000) {
		bill += 5LL * 990'000;
		w -= 990'000; 
	}
	else {
		bill += 5LL * w;
		w = 0;
	}
	// [1'000'001, inf]
	bill += 7LL * w;
	return bill;
}

ll g(int a, int W) {
	return f(a) - f(W - a);
}

int32_t main() {
	optimizar_io
	int A, B;

	while (cin >> A >> B, A and B) {
		int low = 1, hig = 2e9;
		while (low < hig) {
			int mid = low + (hig - low) / 2;
			if (f(mid) >= A)
				hig = mid;
			else
				low = mid + 1;
		}
		int W = low;
		low = (W + 1) / 2, hig = W;
		while (low < hig) {
			int mid = low + (hig - low) / 2;
			if (g(mid, W) >= B)
				hig = mid;
			else
				low = mid + 1;
		}
		cout << f(W - low) << "\n";
	}
	return 0;
}
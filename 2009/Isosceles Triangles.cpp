/*
* Test: https://judge.beecrowd.com/en/problems/view/1378
* Topic: data structures, hash table
* Precompute every pair of distances and look up the third one.  
*/
#include <bits/stdc++.h>
using namespace std;
#define optimizar_io ios_base::sync_with_stdio(false);cin.tie(0);
 
using ll = int64_t;

struct Point {
	int x;
	int y;
};

int32_t main() {
	optimizar_io
	int n;
	vector<Point> points(1000);

	while (cin >> n, n) {
		for (int i = 0; i < n; i++) cin >> points[i].x >> points[i].y;
		vector<map<ll,int>> mp(n);
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				ll dx = points[i].x - points[j].x;
				ll dy = points[i].y - points[j].y;
				ll dist = dx * dx + dy * dy;
				mp[i][dist]++;
			}
		}
		ll triangles = 0;
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				ll dx = points[i].x - points[j].x;
				ll dy = points[i].y - points[j].y;
				ll dist = dx * dx + dy * dy;
				if (mp[i].count(dist))
					triangles += mp[i][dist] - 1;
			}
		}
		cout << triangles / 2 << '\n';
	}
	return 0;
}

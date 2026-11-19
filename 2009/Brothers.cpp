/*  
* Tested: https://judge.beecrowd.com/en/problems/view/1376
* Topics: ad-hoc
* Simulate the proccess as described
*/
#include <bits/stdc++.h>
using namespace std;
#define optimizar_io ios_base::sync_with_stdio(false);cin.tie(0);
 
using ll = int64_t;

array<int,4> dx = {1,-1,0,0};
array<int,4> dy = {0,0,1,-1};

int32_t main() {
	optimizar_io
	int N, R, C, K;

	while (cin >> N >> R >> C >> K, N && R && C && K) {
		vector<vector<int>> grid(R, vector<int>(C));
		for (int i = 0; i < R; i++) {
			for (int j = 0; j < C; j++)
				cin >> grid[i][j];
		}
		while (K--) { // O(R * C * K)
			vector<vector<int>> a = grid;
			for (int i = 0; i < R; i++) {
				for (int j = 0; j < C; j++) {
					for (int k = 0; k < 4; k++) {
						int nx = i + dx[k];
						int ny = j + dy[k];
						if (nx < 0 or nx >= R or ny < 0 or ny >= C)
							continue;
						if (grid[nx][ny] == (grid[i][j] + 1) % N) {
							a[nx][ny] = grid[i][j];
						}
					}
				}
			}
			grid = a;	
		}
		for (int i = 0; i < R; i++) {
			cout << grid[i][0];
			for (int j = 1; j < C; j++) {
				cout << " " << grid[i][j];
			}
			cout << "\n";
		}
	}
	return 0;
}
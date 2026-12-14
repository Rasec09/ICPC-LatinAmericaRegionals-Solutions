/*
* Test: https://judge.beecrowd.com/en/problems/view/1377
* Topic: string, suffix array
* Count unique substrings that appears at least twice
*/
#include <bits/stdc++.h>
using namespace std;
#define optimizar_io ios_base::sync_with_stdio(false);cin.tie(0);

template<typename charT>
struct SuffixArray
{
	int n;
	vector<int> sa, rank, lcp;

	SuffixArray(const basic_string<charT> &s) :
		n(s.length()), sa(n), rank(n), lcp(n)
	{
		vector<int> _sa(n), bucket(n);

		iota(sa.begin(), sa.end(), 0);
	    sort(sa.begin(), sa.end(), [&](int i, int j) { return s[i] < s[j]; });

	    for (int i = 1, j = 0; i < n; ++i) {
	        rank[sa[i]] = rank[sa[i - 1]] + (s[sa[i - 1]] < s[sa[i]]);
	        if (rank[sa[i]] != rank[sa[i - 1]])
	            bucket[++j] = i;
	    }

	    for (int len = 1; len < n; len += len) {
	        for (int i = 0, j; i < n; ++i) {
	            if ((j = sa[i] - len) < 0)
	                j += n;
	            _sa[bucket[rank[j]]++] = j;
	        }

	        sa[_sa[bucket[0] = 0]] = 0;

	        for (int i = 1, j = 0; i < n; ++i) {
	            if (rank[_sa[i]] != rank[_sa[i - 1]] ||
	                rank[(_sa[i] + len) % n] != rank[(_sa[i - 1] + len) % n])
	                bucket[++j] = i;

	            sa[_sa[i]] = j;
	        }

	        copy(sa.begin(), sa.end(), rank.begin());
	        sa.swap(_sa);

	        if (rank[sa[n - 1]] == n - 1)
	            break;
	    }

		for (int i = 0, j = rank[lcp[0] = 0], k = 0; i < n - 1; ++i, ++k)
			while (k >= 0 && s[i] != s[sa[j - 1] + k])
				lcp[j] = k--, j = rank[sa[j] + 1];
	}
};

int32_t main() {
	optimizar_io
	string s;

	while (cin >> s, s != "*") {
		s.push_back('$');
		SuffixArray sa(s);
		/*for (int i = 0; i < s.size(); i++) {
			cout << s.substr(sa.sa[i], s.size() - sa.sa[i]) << "\n";
		}*/
		int repeatedStrs = 0;
		for (int i = 1; i < sa.lcp.size(); i++) {
			repeatedStrs += max(sa.lcp[i] - sa.lcp[i - 1], 0);
		}
		cout << repeatedStrs << '\n';
	}
	return 0;
}

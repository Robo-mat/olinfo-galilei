#include <bits/stdc++.h>

using namespace std;

#ifdef DEBUG
    #define debug(...) println(clog, __VA_ARGS__)
#else
    #define debug(...)
#endif

#define forall(i, s, e) for(int i=(s); i<(e); i++) //NOLINT

#define ssize(x) (int)(x).size()

#define make_unique(x) (x).erase(unique(begin(x), end(x)), end(x))

#define group forward_as_tuple

namespace rg = ranges;
namespace vs = views;

#define rev vw::reverse

using ll = long long;
using ft = double;

using vi = vector<int>;
using vl = vector<ll>;
using vb = vector<bool>;

using aii = array<int, 2>;
using all = array<ll, 2>;

constexpr ll MOD = 1e9+7; // 998244353
constexpr ll inf = 1e16;
#include<bits/stdc++.h>

using namespace std;

#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;

template <class T> int sgn(T x) { return (x > 0) - (x < 0); }
template<class T>
struct Point {
	typedef Point P;
	T x, y;
	explicit Point(T x=0, T y=0) : x(x), y(y) {}
	bool operator<(P p) const { return tie(x,y) < tie(p.x,p.y); }
	bool operator==(P p) const { return tie(x,y)==tie(p.x,p.y); }
	P operator+(P p) const { return P(x+p.x, y+p.y); }
	P operator-(P p) const { return P(x-p.x, y-p.y); }
	P operator*(T d) const { return P(x*d, y*d); }
	P operator/(T d) const { return P(x/d, y/d); }
	T dot(P p) const { return x*p.x + y*p.y; }
	T cross(P p) const { return x*p.y - y*p.x; }
	T cross(P a, P b) const { return (a-*this).cross(b-*this); }
	T dist2() const { return x*x + y*y; }
	double dist() const { return sqrt((double)dist2()); }
	// angle to x-axis in interval [-pi, pi]
	double angle() const { return atan2(y, x); }
	P unit() const { return *this/dist(); } // makes dist()=1
	P perp() const { return P(-y, x); } // rotates +90 degrees
	P normal() const { return perp().unit(); }
	// returns point rotated 'a' radians ccw around the origin
	P rotate(double a) const {
		return P(x*cos(a)-y*sin(a),x*sin(a)+y*cos(a)); }
	friend ostream& operator<<(ostream& os, P p) {
		return os << "(" << p.x << "," << p.y << ")"; }
};

template<class P> bool onSegment(P s, P e, P p) {
	return p.cross(s, e) == 0 && (s - p).dot(e - p) <= 0;
}

template<class P>
double lineDist(const P& a, const P& b, const P& p) {
return (double)(b-a).cross(p-a)/(b-a).dist();
}

int main() {
    int tc = 0;
    int n; cin >> n;
    while (n) {
        tc++;
        vector<Point<long long>> points(n);
        for (int i = 0; i < n; ++i) {
            ll x, y; cin >> x >> y;
            points[i] = Point<ll>(x, y);
        }

        double res = 1e18;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                double worst = 0;
                int l = 0, r = 0;
                for (int k = 0; k < n; ++k) {
                    if (k == i || k == j) continue;
                    double dist = lineDist(points[i], points[j], points[k]);
                    if (abs(dist) > .0001) {
                        
                        if (dist > 0) r++;
                        else l++;
                        dist = abs(dist);
                        // printf("w: %f, d: %f\n", worst, dist);
                        worst = max(worst, dist);
                    }
                }
                if (!(l && r)) res = min(res, worst);
            }
        }

        printf("Case %d: %.2f\n",tc, res);

        cin >> n;
    }
}
#include <bits/stdc++.h>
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


template<class T>
T polygonArea(vector<Point<T>>& v) {
	T a = v.back().cross(v[0]);
	rep(i,0,sz(v)-1) a += v[i].cross(v[i+1]);
	return abs(a) / 2;
}

/**
 * Author: Victor Lecomte, chilli
 * Date: 2019-04-26
 * License: CC0
 * Source: https://vlecomte.github.io/cp-geo.pdf
 * Description: Returns true iff p lies on the line segment from s to e.
 * Use \texttt{(segDist(s,e,p)<=epsilon)} instead when using Point<double>.
 * Status:
 */


template<class P> bool onSegment(P s, P e, P p) {
	return p.cross(s, e) == 0 && (s - p).dot(e - p) <= 0;
}

template<class P> vector<P> segInter(P a, P b, P c, P d) {
	auto oa = c.cross(d, a), ob = c.cross(d, b),
	     oc = a.cross(b, c), od = a.cross(b, d);
	// Checks if intersection is single non-endpoint point.
	if (sgn(oa) * sgn(ob) < 0 && sgn(oc) * sgn(od) < 0)
		return {(a * ob - b * oa) / (ob - oa)};
	set<P> s;
	if (onSegment(c, d, a)) s.insert(a);
	if (onSegment(c, d, b)) s.insert(b);
	if (onSegment(a, b, c)) s.insert(c);
	if (onSegment(a, b, d)) s.insert(d);
	return {all(s)};
}
int main() {
	cin.tie(0)->sync_with_stdio(0);
	cin.exceptions(cin.failbit);
    int t; cin >> t;
    for (int tc = 1; tc <= t; ++tc) {
        vector<Point<double>> tri;
        for (int i = 0; i < 3; ++i) {
            double x, y; cin >> x >> y;
            tri.push_back(Point{x, y});
        }
		double halfA = polygonArea(tri) / 2;

        Point<double> s, e, third;
        double dist = -1;
        for (int i = 0; i < 3; ++i) {
            double d = sqrt((tri[i].x - tri[(i + 1) % 3].x) * (tri[i].x - tri[(i + 1) % 3].x) + (tri[i].y - tri[(i + 1) % 3].y) * (tri[i].y - tri[(i + 1) % 3].y));
            if (d > dist) {
                dist = d;
                s = tri[i];
                e = tri[(i + 1) % 3];
				third = tri[(i + 2) % 3];
            }
        }
        if (s.x > e.x) swap(s, e);
		auto start = s, end = e;
		while (abs((end - start).dist()) > 1e-12) {
			auto m =  (start + end) / 2;
			// printf("m: %f %f\n", m.x, m.y);
			auto me = m + (end - start).perp().unit() * 1e9;
			auto ms = m - (end - start).perp().unit() * 1e9;
			Point<double> in;
			auto check = segInter(ms, me, s, third); 
			double curA;
			if (check.empty()) {
				// printf("intercept right\n");
				in = segInter(ms, me, e, third)[0]; 
				vector<Point<double>> polyN = {s, m, in, third};
				curA = polygonArea(polyN);
			}
			else {
				// printf("intercept leftt\n");
				in = check[0];
				vector<Point<double>> polyN = {s, m, in};
				curA = polygonArea(polyN);
				
				
			}
			// printf("in: %f %f\n", in.x, in.y);
			
			if (curA - halfA < 0.0) {
				start = m;
			}
			else {
				end = m;
			}

		}
		printf("Triangle #%d Balance Point: (%.2f,%.2f)\n", tc, start.x, start.y);

    }
    
}
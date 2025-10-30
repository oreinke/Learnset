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

template<class T>
T polygonArea(vector<Point<T>>& v) {
	T a = v.back().cross(v[0]);
	rep(i,0,sz(v)-1) a += v[i].cross(v[i+1]);
	return abs(a) / 2;
}

int main() {
    double x1, y1, x2, y2, x3, y3, x4, y4; cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4;
    while(x1 * 100 || y1 * 100 || x2 * 100 || y2 * 100 || x3 || y3 || x4 || y4) {
        Point<double> p1 {x1, y1} , p2 {x2, y2}, p3 {x3, y3}, p4 {x4, y4};
        Point<double> center = segInter(p1, p3, p2, p4)[0];
        vector<pair<long long, long long>> res(4);
        vector<Point<double>> poly (3);
        poly[2] = center;
        poly[1] = p2;
        poly[0] = p1;
        res[0] = {round(polygonArea(poly) * 1000.0), round(((p1 - p2).dist() + (p1 - center).dist() + (p2 - center).dist()) * 1000.0)};
        poly[1] = p2;
        poly[0] = p3;
        res[1] = {round(polygonArea(poly)* 1000.0), round(((p3 - p2).dist() + (p3 - center).dist() + (p2 - center).dist()) * 1000.0)};
        poly[1] = p3;
        poly[0] = p4;
        res[2] = {round(polygonArea(poly)* 1000.0), round(((p3 - p4).dist() + (p3 - center).dist() + (p4 - center).dist()) * 1000.0)};
        poly[1] = p4;
        poly[0] = p1;
        res[3] = {round(polygonArea(poly)* 1000.0), round(((p1 - p4).dist() + (p1 - center).dist() + (p4 - center).dist()) * 1000.0)};
		sort(res.begin(), res.end());

		printf("%.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f\n", res[3].first / 1000.0, res[3].second/ 1000.0, res[2].first/ 1000.0, res[2].second/ 1000.0, res[1].first/ 1000.0, res[1].second/ 1000.0, res[0].first/ 1000.0, res[0].second/ 1000.0);
        cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> x4 >> y4;
    }
}
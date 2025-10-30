#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;

/**
 * Author: Ulf Lundstrom
 * Date: 2009-02-26
 * License: CC0
 * Source: My head with inspiration from tinyKACTL
 * Description: Class to handle points in the plane.
 * 	T can be e.g. double or long long. (Avoid int.)
 * Status: Works fine, used a lot
 */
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

/**
 * Author: Ulf Lundstrom
 * Date: 2009-03-21
 * License: CC0
 * Source: tinyKACTL
 * Description: Returns twice the signed area of a polygon.
 *  Clockwise enumeration gives negative area. Watch out for overflow if using int as T!
 * Status: Stress-tested and tested on kattis:polygonarea
 */
template<class T>
T polygonArea(vector<Point<T>>& v) {
	T a = v.back().cross(v[0]);
	rep(i,0,sz(v)-1) a += v[i].cross(v[i+1]);
	return abs(a) / 2;
}


int main() {
	cin.tie(0)->sync_with_stdio(0);
	cin.exceptions(cin.failbit);
    double value;
    bool processing = true;
    while (processing) {
        vector<Point<double>> points (6);
        bool zeros = true;
        for (int i = 0; i < 6; ++i) {
            double x, y; cin >> x >> y;
            if (x || y) zeros = false;
            points[i] = Point{x, y};
        }

        if (zeros) {
            processing = false;
            break;
        }

        vector<Point<double>> tri;
        tri.push_back(points[3]);
        tri.push_back(points[4]);
        tri.push_back(points[5]);
        double triA = polygonArea(tri);

        vector<Point<double>> para;
        para.push_back(points[0]);
        para.push_back(points[1]);
        para.push_back(points[1] + (points[2] - points[0]));
        para.push_back(points[0] + (points[2] - points[0]));
        double polyA = polygonArea(para);
        double scale = triA / polyA;


        Point<double> g = points[1] + (points[2] - points[0]) * scale, h = points[0] + (points[2] - points[0]) * scale;
        // if (abs(g.x) < 5e-4) g.x = 0;
        // if (abs(g.y) < 5e-4) g.y = 0;
        // if (abs(h.x) < 5e-4) h.x = 0;
        // if (abs(h.y) < 5e-4) h.y = 0;
        printf("%.3f %.3f %.3f %.3f\n", g.x, g.y, h.x, h.y);
    }

}
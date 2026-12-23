/**
* Solution to course project #3
* Introduction to Programming course
* Faculty of Mathematics and Informatics of Sofia University
* Winter semester 2022/2023
*
* @author Nikola Topalov
* @compiler VC / g++ / clang++
*
* <Geometry tool>
*
*/

#include <iostream>
#include <stdexcept>
#include <iomanip>
#include <cmath>
#include <sstream>
#include <string>
#include <limits>
#include <cctype>
#include <vector>
#include <algorithm>
#include <functional>
#include <utility>

namespace geometry_tool {

const double EPSILON = 1e-6;
const double PI = 3.141592653589793238462643383279502884;
const int SCREEN_WIDTH = 78;

inline bool isZero(double value) {
    return std::abs(value) < EPSILON;
}

inline bool areEqual(double first, double second) {
    return isZero(first - second);
}

// Scale the roundoff allowance to the terms being compared. A fixed absolute
// tolerance would classify a small valid triangle as a straight line.
inline bool matchesWithinRoundoff(long double a, long double b) {
    constexpr long double tolerance = 8 * std::numeric_limits<double>::epsilon();
    return std::abs(a - b) <= tolerance * std::max(std::abs(a), std::abs(b));
}

inline double checkedDouble(long double value) {
    if (!std::isfinite(value) || std::abs(value) > std::numeric_limits<double>::max() ||
        (value != 0 && static_cast<double>(value) == 0)) {
        throw std::range_error("Result out of range. Rescale your coordinates.");
    }
    return static_cast<double>(value);
}

inline bool isLess(double first, double second) {
    return first < second - EPSILON;
}

inline bool isGreater(double first, double second) {
    return first > second + EPSILON;
}

inline double square(double value) {
    return value * value;
}

inline double degreesToRadians(double degrees) {
    return degrees * PI / 180.0;
}

inline double radiansToDegrees(double radians) {
    return radians * 180.0 / PI;
}

inline double clampDouble(double value, double low, double high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

inline double safeSqrt(double value) {
    if (value < 0 && value >= -EPSILON) return 0;
    return std::sqrt(value);
}

std::string formatDouble(double value, int precision = 6) {
    std::ostringstream oss;
    if (!std::isfinite(value)) throw std::range_error("Result out of range. Rescale your coordinates.");
    if (value != 0 && (isZero(value) || std::abs(value) >= 1e12)) {
        // Keep small roots and near misses visible in the report.
        oss << std::scientific << std::setprecision(precision) << value;
        return oss.str();
    }
    oss << std::fixed << std::setprecision(precision) << value;
    std::string text = oss.str();
    if (text.find('.') != std::string::npos) {
        while (!text.empty() && text.back() == '0') text.pop_back();
    }
    if (!text.empty() && text.back() == '.') text.pop_back();
    if (text.empty() || text == "-0") text = "0";
    return text;
}

void printRepeated(char ch, int count) {
    for (int i = 0; i < count; ++i) std::cout << ch;
}

void printHorizontalRule(char ch = '-') {
    printRepeated(ch, SCREEN_WIDTH);
    std::cout << "\n";
}

void printCentered(const std::string& text, char fill = ' ') {
    int padding = SCREEN_WIDTH - static_cast<int>(text.size());
    if (padding <= 0) {
        std::cout << text << "\n";
        return;
    }
    int left = padding / 2;
    int right = padding - left;
    printRepeated(fill, left);
    std::cout << text;
    printRepeated(fill, right);
    std::cout << "\n";
}

std::string readToken(const std::string& prompt) {
    std::cout << prompt;
    std::string token;
    if (!(std::cin >> token)) throw std::ios_base::failure("Could not read input.");
    return token;
}

template <typename T>
T readInput(const std::string& prompt) {
    while (true) {
        const std::string token = readToken(prompt);
        std::istringstream input(token);
        T value;
        if ((input >> value) && input.eof() && std::isfinite(value)) {
            // Some libraries silently round a tiny nonzero significand to zero.
            if (value != 0 || token.find_first_of("123456789") >= token.find_first_of("eE")) return value;
        }
        std::cout << "Invalid input. Please try again.\n";
    }
}

int readIntegerInRange(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        int value = readInput<int>(prompt);
        if (value >= minimum && value <= maximum) return value;
        std::cout << "Please enter a number between " << minimum << " and " << maximum << ".\n";
    }
}

char readYesNo(const std::string& prompt) {
    while (true) {
        std::string answer = readToken(prompt);
        if (answer == "Y" || answer == "y") return 'Y';
        if (answer == "N" || answer == "n") return 'N';
        std::cout << "Please answer with Y or N.\n";
    }
}

bool isNameValid(const std::string& name) {
    if (name.empty()) return false;
    for (char ch : name) {
        unsigned char uch = static_cast<unsigned char>(ch);
        if (!std::isalnum(uch) && ch != '_') return false;
    }
    return true;
}

std::string readName(const std::string& prompt) {
    while (true) {
        std::string name = readToken(prompt);
        if (isNameValid(name)) return name;
        std::cout << "Please enter a valid name. Use letters, digits, or underscore only.\n";
    }
}

struct Point {
    double x = 0;
    double y = 0;
    std::string name = "";

    Point() = default;
    Point(double px, double py, const std::string& pname = "") : x(px), y(py), name(pname) {}

    std::string toString(bool showName = true) const {
        std::ostringstream oss;
        if (showName && !name.empty()) oss << name;
        oss << "(" << formatDouble(x) << "," << formatDouble(y) << ")";
        return oss.str();
    }

    void read(const std::string& label = "point") {
        std::cout << "Define " << label << ":\n";
        x = readInput<double>("  x-coordinate: ");
        y = readInput<double>("  y-coordinate: ");
        name = readName("  name: ");
        std::cout << "You defined " << toString() << ".\n";
    }
};

struct Vector2D {
    double x = 0;
    double y = 0;

    Vector2D() = default;
    Vector2D(double vx, double vy) : x(vx), y(vy) {}

    double lengthSquared() const { return x * x + y * y; }
    double length() const { return std::sqrt(lengthSquared()); }

    Vector2D normalized() const {
        double len = length();
        if (isZero(len)) return Vector2D(0, 0);
        return Vector2D(x / len, y / len);
    }

    std::string toString() const {
        std::ostringstream oss;
        oss << "<" << formatDouble(x) << "," << formatDouble(y) << ">";
        return oss.str();
    }
};

Vector2D operator+(const Vector2D& a, const Vector2D& b) { return Vector2D(a.x + b.x, a.y + b.y); }
Vector2D operator-(const Vector2D& a, const Vector2D& b) { return Vector2D(a.x - b.x, a.y - b.y); }
Vector2D operator*(const Vector2D& a, double k) { return Vector2D(a.x * k, a.y * k); }
Vector2D operator/(const Vector2D& a, double k) { return Vector2D(a.x / k, a.y / k); }

Vector2D vectorFromTo(const Point& a, const Point& b) {
    return Vector2D(b.x - a.x, b.y - a.y);
}

double dotProduct(const Vector2D& a, const Vector2D& b) {
    return a.x * b.x + a.y * b.y;
}

double crossProduct(const Vector2D& a, const Vector2D& b) {
    return a.x * b.y - a.y * b.x;
}

double distanceSquared(const Point& a, const Point& b) {
    return square(a.x - b.x) + square(a.y - b.y);
}

double distance(const Point& a, const Point& b) {
    return std::hypot(a.x - b.x, a.y - b.y);
}

Point midpoint(const Point& a, const Point& b) {
    return Point((a.x + b.x) / 2.0, (a.y + b.y) / 2.0, "M");
}

struct Line {
    // General equation: A*x + B*y + C = 0
    double A = 0;
    double B = 1;
    double C = 0;
    std::string name = "";

    Line() = default;
    Line(double a, double b, double c, const std::string& lineName = "") : A(a), B(b), C(c), name(lineName) {}

    static Line fromSlopeIntercept(double slope, double intercept, const std::string& lineName = "") {
        // y = slope*x + intercept -> slope*x - y + intercept = 0
        return Line(slope, -1.0, intercept, lineName);
    }

    static Line vertical(double xValue, const std::string& lineName = "") {
        return Line(1.0, 0.0, -xValue, lineName);
    }

    static Line horizontal(double yValue, const std::string& lineName = "") {
        return Line(0.0, 1.0, -yValue, lineName);
    }

    static Line throughTwoPoints(const Point& p, const Point& q, const std::string& lineName = "") {
        double a = p.y - q.y;
        double b = q.x - p.x;
        // Use the edge differences above, avoiding two large, nearly equal products.
        double c = checkedDouble(-static_cast<long double>(a) * p.x - static_cast<long double>(b) * p.y);
        return Line(a, b, c, lineName);
    }

    bool isValid() const {
        return A != 0 || B != 0;
    }

    bool isVertical() const {
        return B == 0 && A != 0;
    }

    bool isHorizontal() const {
        return A == 0 && B != 0;
    }

    bool hasSlope() const {
        return B != 0;
    }

    double slope() const {
        if (!hasSlope()) return std::numeric_limits<double>::infinity();
        return -A / B;
    }

    double yIntercept() const {
        if (!hasSlope()) return std::numeric_limits<double>::quiet_NaN();
        return -C / B;
    }

    double xValueForVertical() const {
        if (!isVertical()) return std::numeric_limits<double>::quiet_NaN();
        return -C / A;
    }

    double valueAt(double x) const {
        if (!hasSlope()) return std::numeric_limits<double>::quiet_NaN();
        return (-A * x - C) / B;
    }

    double signedValueAt(const Point& p) const {
        return A * p.x + B * p.y + C;
    }

    bool contains(const Point& p) const {
        if (!isValid()) return false;
        const long double x = static_cast<long double>(A) * p.x;
        const long double y = static_cast<long double>(B) * p.y;
        const long double scale = std::max({std::abs(x), std::abs(y), std::abs(static_cast<long double>(C))});
        return std::abs(x + y + C) <= 8 * std::numeric_limits<double>::epsilon() * scale;
    }

    double distanceTo(const Point& p) const {
        // Scale by a power of two to avoid overflowing A*x or B*y without
        // rounding each coefficient independently before cancellation.
        int exponent;
        std::frexp(std::max(std::abs(A), std::abs(B)), &exponent);
        auto scaled = [exponent](double value) {
            return std::ldexp(static_cast<long double>(value), -exponent);
        };
        const auto a = scaled(A), b = scaled(B);
        return checkedDouble(std::abs(a * p.x + b * p.y + scaled(C)) / std::hypot(a, b));
    }

    std::string equation() const {
        std::ostringstream oss;
        if (!name.empty()) oss << "Line \"" << name << "\": ";

        if (isVertical()) {
            oss << "x=" << formatDouble(xValueForVertical());
            return oss.str();
        }

        double m = slope();
        double b = yIntercept();
        oss << "y=";
        if (m == 0) {
            oss << formatDouble(b);
            return oss.str();
        }
        if (m == 1.0) oss << "x";
        else if (m == -1.0) oss << "-x";
        else oss << formatDouble(m) << "x";

        if (b > 0) oss << "+" << formatDouble(b);
        else if (b < 0) oss << formatDouble(b);
        return oss.str();
    }

    std::string generalEquation() const {
        std::ostringstream oss;
        oss << formatDouble(A) << "x";
        if (B >= 0) oss << "+";
        oss << formatDouble(B) << "y";
        if (C >= 0) oss << "+";
        oss << formatDouble(C) << "=0";
        return oss.str();
    }

    void readSlopeIntercept(const std::string& label = "line") {
        std::cout << "Define " << label << " in form y=a*x+b:\n";
        double m = readInput<double>("  slope a: ");
        double b = readInput<double>("  y-intercept b: ");
        name = readName("  name: ");
        *this = Line::fromSlopeIntercept(m, b, name);
        std::cout << equation() << "\n";
    }
};

struct Parabola {
    double a = 1;
    double b = 0;
    double c = 0;
    std::string name = "";

    Parabola() = default;
    Parabola(double pa, double pb, double pc, const std::string& pname = "") : a(pa), b(pb), c(pc), name(pname) {}

    bool isRealParabola() const {
        return a != 0;
    }

    double valueAt(double x) const {
        return a * x * x + b * x + c;
    }

    double derivativeAt(double x) const {
        return 2.0 * a * x + b;
    }

    double discriminant() const {
        return b * b - 4.0 * a * c;
    }

    Point vertex() const {
        if (!isRealParabola()) return Point(0, c, "V");
        double vx = -b / (2.0 * a);
        return Point(vx, valueAt(vx), "V");
    }

    std::string equation() const {
        std::ostringstream oss;
        if (!name.empty()) oss << "Parabola \"" << name << "\": ";
        oss << "y=";
        bool wrote = false;
        auto writeTerm = [&](double coefficient, const std::string& variable, bool allowOne) {
            if (coefficient == 0) return;
            if (wrote && coefficient > 0) oss << "+";
            if (allowOne && coefficient == 1.0) oss << variable;
            else if (allowOne && coefficient == -1.0) oss << "-" << variable;
            else oss << formatDouble(coefficient) << variable;
            wrote = true;
        };
        writeTerm(a, "x^2", true);
        writeTerm(b, "x", true);
        if (c != 0 || !wrote) {
            if (wrote && c > 0) oss << "+";
            oss << formatDouble(c);
        }
        return oss.str();
    }

    void read(const std::string& label = "parabola") {
        std::cout << "Define " << label << " in form y=a*x^2+b*x+c:\n";
        a = readInput<double>("  a: ");
        b = readInput<double>("  b: ");
        c = readInput<double>("  c: ");
        name = readName("  name: ");
        std::cout << equation() << "\n";
    }
};

struct Triangle {
    Point a;
    Point b;
    Point c;

    Triangle() = default;
    Triangle(const Point& pa, const Point& pb, const Point& pc) : a(pa), b(pb), c(pc) {}

    void read() {
        a.read("first vertex");
        b.read("second vertex");
        c.read("third vertex");
    }

    long double signedDoubleArea() const {
        const long double dx = static_cast<long double>(b.x) - a.x;
        const long double dy = static_cast<long double>(b.y) - a.y;
        const long double ex = static_cast<long double>(c.x) - a.x;
        const long double ey = static_cast<long double>(c.y) - a.y;
        const long double first = dx * ey;
        const long double second = dy * ex;
        return matchesWithinRoundoff(first, second) ? 0 : first - second;
    }

    double area() const {
        return checkedDouble(std::abs(signedDoubleArea()) / 2);
    }

    bool isDegenerate() const {
        return signedDoubleArea() == 0;
    }

    double sideAB() const { return distance(a, b); }
    double sideBC() const { return distance(b, c); }
    double sideCA() const { return distance(c, a); }

    Point centroid() const {
        return Point((a.x + b.x + c.x) / 3.0, (a.y + b.y + c.y) / 3.0, "G");
    }

    std::string typeBySides() const {
        double ab = sideAB();
        double bc = sideBC();
        double ca = sideCA();
        if (matchesWithinRoundoff(ab, bc) && matchesWithinRoundoff(bc, ca)) return "equilateral";
        if (matchesWithinRoundoff(ab, bc) || matchesWithinRoundoff(bc, ca) ||
            matchesWithinRoundoff(ca, ab)) return "isosceles";
        return "scalene";
    }

    std::string typeByAngles() const {
        // Test the signs of the three dot products directly. Squaring rounded
        // side lengths can turn a large right triangle into an acute one.
        auto angleSign = [](const Point& origin, const Point& u, const Point& v) {
            const long double dx = static_cast<long double>(u.x) - origin.x;
            const long double dy = static_cast<long double>(u.y) - origin.y;
            const long double xx = dx * (static_cast<long double>(v.x) - origin.x);
            const long double yy = dy * (static_cast<long double>(v.y) - origin.y);
            if (matchesWithinRoundoff(xx, -yy)) return 0;
            return xx + yy < 0 ? -1 : 1;
        };
        const int least = std::min({angleSign(a, b, c), angleSign(b, a, c), angleSign(c, a, b)});
        return least < 0 ? "obtuse" : least == 0 ? "right" : "acute";
    }
};

bool areParallel(const Line& first, const Line& second) {
    return matchesWithinRoundoff(static_cast<long double>(first.A) * second.B,
                                 static_cast<long double>(second.A) * first.B);
}

bool arePerpendicular(const Line& first, const Line& second) {
    return matchesWithinRoundoff(static_cast<long double>(first.A) * second.A,
                                 -static_cast<long double>(first.B) * second.B);
}

Line parallelThroughPoint(const Line& line, const Point& point, const std::string& name = "") {
    double c = -(line.A * point.x + line.B * point.y);
    return Line(line.A, line.B, c, name);
}

Line perpendicularThroughPoint(const Line& line, const Point& point, const std::string& name = "") {
    // If line has normal vector (A, B), a perpendicular line has direction parallel to that normal,
    // therefore its normal vector can be (-B, A).
    double a = -line.B;
    double b = line.A;
    double c = -(a * point.x + b * point.y);
    return Line(a, b, c, name);
}

bool intersectionOfLines(const Line& first, const Line& second, Point& result) {
    if (areParallel(first, second)) return false;
    const long double det = static_cast<long double>(first.A) * second.B -
                            static_cast<long double>(second.A) * first.B;
    result.x = checkedDouble((static_cast<long double>(first.B) * second.C -
                              static_cast<long double>(second.B) * first.C) / det);
    result.y = checkedDouble((static_cast<long double>(second.A) * first.C -
                              static_cast<long double>(first.A) * second.C) / det);
    result.name = "I";
    return true;
}

bool areCollinear(const Point& a, const Point& b, const Point& c) {
    return Triangle(a, b, c).isDegenerate();
}

Line perpendicularBisector(const Point& first, const Point& second, const std::string& name = "") {
    Point mid = midpoint(first, second);
    Line base = Line::throughTwoPoints(first, second);
    return perpendicularThroughPoint(base, mid, name);
}

Line medianFromThirdToFirstSecond(const Point& first, const Point& second, const Point& third, const std::string& name = "") {
    return Line::throughTwoPoints(third, midpoint(first, second), name);
}

Line altitudeFromThirdToFirstSecond(const Point& first, const Point& second, const Point& third, const std::string& name = "") {
    Line base = Line::throughTwoPoints(first, second);
    return perpendicularThroughPoint(base, third, name);
}

Line tangentToParabolaAtPoint(const Parabola& parabola, const Point& point, bool& success) {
    success = false;
    if (!parabola.isRealParabola()) return Line();
    const double scale = std::abs(parabola.a * point.x * point.x) +
                         std::abs(parabola.b * point.x) + std::abs(parabola.c) + std::abs(point.y);
    if (std::abs(parabola.valueAt(point.x) - point.y) >
        4 * std::numeric_limits<double>::epsilon() * scale) return Line();
    success = true;
    double m = parabola.derivativeAt(point.x);
    return Line::fromSlopeIntercept(m, point.y - m * point.x, "tangent");
}

std::vector<Point> intersectLineAndParabola(const Line& line, const Parabola& parabola) {
    std::vector<Point> result;
    if (!parabola.isRealParabola()) {
        Line asLine = Line::fromSlopeIntercept(parabola.b, parabola.c);
        Point intersection;
        if (intersectionOfLines(line, asLine, intersection)) result.push_back(intersection);
        return result;
    }

    if (line.isVertical()) {
        double x = line.xValueForVertical();
        result.push_back(Point(x, parabola.valueAt(x), "P"));
        return result;
    }

    double m = line.slope();
    double n = line.yIntercept();
    // Scale before squaring. A common factor such as 1e-200 or 1e200
    // must not change the root count through underflow or overflow.
    long double A = parabola.a;
    long double B = static_cast<long double>(parabola.b) - m;
    long double C = static_cast<long double>(parabola.c) - n;
    const long double scale = std::max({std::abs(A), std::abs(B), std::abs(C)});
    A /= scale;
    B /= scale;
    C /= scale;
    const long double fourAC = 4 * A * C;
    const long double D = std::fma(B, B, -fourAC);
    // Compare the residual to rounding error in the terms being subtracted.
    const long double tolerance = 4 * std::numeric_limits<double>::epsilon() * (B * B + std::abs(fourAC));
    if (D < -tolerance) return result;
    if (D <= tolerance) {
        double x = checkedDouble(-B / (2 * A));
        result.push_back(Point(x, line.valueAt(x), "P"));
        return result;
    }

    // Avoid cancellation by computing the root of larger magnitude first, then using x1*x2 = C/A.
    const long double q = -0.5L * (B + std::copysign(std::sqrt(D), B));
    double x1 = checkedDouble(q / A);
    double x2 = checkedDouble(C / q);
    if (!std::signbit(B)) std::swap(x1, x2);
    result.push_back(Point(x1, line.valueAt(x1), "P1"));
    result.push_back(Point(x2, line.valueAt(x2), "P2"));
    return result;
}

std::vector<Line> tangentsFromXAxisPointToParabola(const Parabola& parabola, const Point& point) {
    std::vector<Line> result;
    if (point.y != 0 || !parabola.isRealParabola()) return result;

    // The tangent at t passes through (p, 0) exactly when
    // a*t^2 - 2*a*p*t - (b*p + c) = 0. Reuse the stable root solver.
    const double p = point.x;
    const Parabola contactEquation(parabola.a, -2 * parabola.a * p,
                                   -std::fma(parabola.b, p, parabola.c));
    for (const auto& root : intersectLineAndParabola(Line::horizontal(0), contactEquation)) {
        const double slope = parabola.derivativeAt(root.x);
        result.push_back(Line::fromSlopeIntercept(slope, -p * slope, "tangent"));
    }
    return result;
}

std::string getLineEquation(double slope, double intercept, const std::string& name = "") {
    return Line::fromSlopeIntercept(slope, intercept, name).equation();
}

bool isOnLine(double a, double b, double x1, double y1) {
    return Line::fromSlopeIntercept(a, b).contains(Point(x1, y1));
}

std::string parLineThroughPoint(double a, double b, double x1, double y1) {
    Line l = Line::fromSlopeIntercept(a, b);
    return parallelThroughPoint(l, Point(x1, y1)).equation();
}

std::string perpLineThroughPoint(double a, double b, double x1, double y1) {
    Line l = Line::fromSlopeIntercept(a, b);
    Point p(x1, y1);
    return perpendicularThroughPoint(l, p).equation();
}

std::string intersectionOfLines(double a, double b, double p, double q) {
    Line first = Line::fromSlopeIntercept(a, b);
    Line second = Line::fromSlopeIntercept(p, q);
    Point result;
    if (!intersectionOfLines(first, second, result)) return "Given lines are parallel.";
    return "Functions intersect at " + result.toString(false) + ".";
}

bool isTriangleIsosceles(double x1, double y1, double x2, double y2, double x3, double y3) {
    Point a(x1, y1), b(x2, y2), c(x3, y3);
    Triangle t(a, b, c);
    return !t.isDegenerate() && (t.typeBySides() == "isosceles" || t.typeBySides() == "equilateral");
}

std::string eqPerpBisector(double x1, double y1, double x2, double y2) {
    return perpendicularBisector(Point(x1, y1), Point(x2, y2)).equation();
}

bool areCollinear(double x1, double y1, double x2, double y2, double x3, double y3) {
    return areCollinear(Point(x1, y1), Point(x2, y2), Point(x3, y3));
}

std::string eqMedian(double x1, double y1, double x2, double y2, double x3, double y3) {
    Point p1(x1, y1), p2(x2, y2), p3(x3, y3);
    if (areCollinear(p1, p2, p3)) return "The points you entered are collinear.";
    return medianFromThirdToFirstSecond(p1, p2, p3).equation();
}

std::string eqAltitude(double x1, double y1, double x2, double y2, double x3, double y3) {
    Point p1(x1, y1), p2(x2, y2), p3(x3, y3);
    if (areCollinear(p1, p2, p3)) return "The points you entered are collinear.";
    return altitudeFromThirdToFirstSecond(p1, p2, p3).equation();
}

std::string tangentToParAtPoint(double a, double b, double c, double x1, double y1) {
    bool ok = false;
    Line tangent = tangentToParabolaAtPoint(Parabola(a, b, c), Point(x1, y1), ok);
    if (!ok) return "The given point does not lie on the parabola";
    return tangent.equation();
}

std::string intersectionOfLineAndPar(double a, double b, double c, double p, double q) {
    std::vector<Point> points = intersectLineAndParabola(Line::fromSlopeIntercept(p, q), Parabola(a, b, c));
    if (points.empty()) return "Given functions do not intersect.";
    std::ostringstream oss;
    if (points.size() == 1) {
        oss << "Functions intersect at " << points[0].toString(false) << ".";
    } else {
        oss << "Functions intersect at " << points[0].toString(false) << " and " << points[1].toString(false) << ".";
    }
    return oss.str();
}

bool doThreeLinesInters(double a, double b, double p, double q, double s, double t) {
    Line l1 = Line::fromSlopeIntercept(a, b);
    Line l2 = Line::fromSlopeIntercept(p, q);
    Line l3 = Line::fromSlopeIntercept(s, t);
    Point i12;
    Point i13;
    if (!intersectionOfLines(l1, l2, i12)) return false;
    if (!intersectionOfLines(l1, l3, i13)) return false;
    return distance(i12, i13) < EPSILON;
}

bool doLinesFormQuadr(double a, double b, double p, double q, double s, double t, double m, double n) {
    Line l1 = Line::fromSlopeIntercept(a, b);
    Line l2 = Line::fromSlopeIntercept(p, q);
    Line l3 = Line::fromSlopeIntercept(s, t);
    Line l4 = Line::fromSlopeIntercept(m, n);

    std::vector<Line> lines = { l1, l2, l3, l4 };
    for (int i = 0; i < 4; ++i) {
        for (int j = i + 1; j < 4; ++j) {
            if (areParallel(lines[i], lines[j]) && matchesWithinRoundoff(lines[i].yIntercept(), lines[j].yIntercept())) {
                return false;
            }
        }
    }

    // Three sides cannot be parallel or meet at the same vertex.
    for (int i = 0; i < 4; ++i) {
        for (int j = i + 1; j < 4; ++j) {
            for (int k = j + 1; k < 4; ++k) {
                if (areParallel(lines[i], lines[j]) && areParallel(lines[i], lines[k])) return false;
                Point firstIntersection;
                Point secondIntersection;
                if (intersectionOfLines(lines[i], lines[j], firstIntersection) &&
                    intersectionOfLines(lines[i], lines[k], secondIntersection) &&
                    distance(firstIntersection, secondIntersection) < EPSILON) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool isParallelogram(double a, double p, double s, double m) {
    if (matchesWithinRoundoff(a, p) && matchesWithinRoundoff(a, s) && matchesWithinRoundoff(a, m)) return false;
    return (matchesWithinRoundoff(a, p) && matchesWithinRoundoff(s, m)) ||
           (matchesWithinRoundoff(a, s) && matchesWithinRoundoff(p, m)) ||
           (matchesWithinRoundoff(a, m) && matchesWithinRoundoff(p, s));
}

bool isRectangle(double a, double p, double s, double m) {
    if (!isParallelogram(a, p, s, m)) return false;
    std::vector<double> slopes = { a, p, s, m };
    for (double first : slopes) {
        for (double second : slopes) {
            if (matchesWithinRoundoff(static_cast<long double>(first) * second, -1.0)) return true;
        }
    }
    return false;
}

bool isTrapezoid(double a, double p, double s, double m) {
    int parallelPairs = 0;
    if (matchesWithinRoundoff(a, p)) ++parallelPairs;
    if (matchesWithinRoundoff(a, s)) ++parallelPairs;
    if (matchesWithinRoundoff(a, m)) ++parallelPairs;
    if (matchesWithinRoundoff(p, s)) ++parallelPairs;
    if (matchesWithinRoundoff(p, m)) ++parallelPairs;
    if (matchesWithinRoundoff(s, m)) ++parallelPairs;
    return parallelPairs == 1;
}

void printPointReport(const Point& point) {
    printHorizontalRule();
    std::cout << "Point report\n";
    std::cout << "Name: " << (point.name.empty() ? "unnamed" : point.name) << "\n";
    std::cout << "Coordinates: " << point.toString(false) << "\n";
    std::cout << "Distance from origin: " << formatDouble(distance(Point(0, 0), point)) << "\n";
    printHorizontalRule();
}

void printLineReport(const Line& line) {
    printHorizontalRule();
    std::cout << "Line report\n";
    std::cout << line.equation() << "\n";
    std::cout << "General equation: " << line.generalEquation() << "\n";
    if (line.isVertical()) std::cout << "Line is vertical.\n";
    else std::cout << "Slope: " << formatDouble(line.slope()) << "\n";
    if (line.isHorizontal()) std::cout << "Line is horizontal.\n";
    printHorizontalRule();
}

void printParabolaReport(const Parabola& parabola) {
    printHorizontalRule();
    std::cout << "Parabola report\n";
    std::cout << parabola.equation() << "\n";
    if (!parabola.isRealParabola()) {
        std::cout << "This is not a real parabola because a = 0.\n";
    } else {
        Point v = parabola.vertex();
        std::cout << "Vertex: " << v.toString(false) << "\n";
        std::cout << "Discriminant: " << formatDouble(parabola.discriminant()) << "\n";
        std::cout << "Opens: " << (parabola.a > 0 ? "up" : "down") << "\n";
    }
    printHorizontalRule();
}

void printTriangleReport(const Triangle& triangle) {
    printHorizontalRule();
    std::cout << "Triangle report\n";
    std::cout << "A = " << triangle.a.toString(false) << "\n";
    std::cout << "B = " << triangle.b.toString(false) << "\n";
    std::cout << "C = " << triangle.c.toString(false) << "\n";
    if (triangle.isDegenerate()) {
        std::cout << "The triangle is degenerate because the points are collinear.\n";
    } else {
        std::cout << "Area: " << formatDouble(triangle.area()) << "\n";
        std::cout << "Side AB: " << formatDouble(triangle.sideAB()) << "\n";
        std::cout << "Side BC: " << formatDouble(triangle.sideBC()) << "\n";
        std::cout << "Side CA: " << formatDouble(triangle.sideCA()) << "\n";
        std::cout << "Type by sides: " << triangle.typeBySides() << "\n";
        std::cout << "Type by angles: " << triangle.typeByAngles() << "\n";
        std::cout << "Centroid: " << triangle.centroid().toString(false) << "\n";
    }
    printHorizontalRule();
}

void actionCheckPointOnLine() {
    Line line;
    Point point;
    line.readSlopeIntercept("line");
    point.read("point");
    if (line.contains(point)) std::cout << point.toString() << " lies on " << line.equation() << ".\n";
    else std::cout << point.toString() << " does not lie on " << line.equation() << ".\n";
}

void actionParallelLineThroughPoint() {
    Line line;
    Point point;
    line.readSlopeIntercept("line");
    point.read("point");
    if (line.contains(point)) {
        std::cout << "The given point already lies on the line.\n";
    }
    Line result = parallelThroughPoint(line, point, "parallel_result");
    std::cout << "Parallel line: " << result.equation() << "\n";
}

void actionPerpendicularLineThroughPoint() {
    Line line;
    Point point;
    line.readSlopeIntercept("line");
    point.read("point");
    Line result = perpendicularThroughPoint(line, point, "perpendicular_result");
    std::cout << "Perpendicular line: " << result.equation() << "\n";
}

void actionLineIntersection() {
    Line first;
    Line second;
    first.readSlopeIntercept("first line");
    second.readSlopeIntercept("second line");
    Point result;
    if (intersectionOfLines(first, second, result)) {
        std::cout << "Intersection point: " << result.toString(false) << "\n";
    } else {
        std::cout << "The lines are parallel or identical, so there is no unique intersection point.\n";
    }
}

void actionTriangleLines() {
    Triangle triangle;
    triangle.read();
    printTriangleReport(triangle);
    if (triangle.isDegenerate()) return;

    std::cout << "Medians:\n";
    std::cout << "  from C to AB: " << medianFromThirdToFirstSecond(triangle.a, triangle.b, triangle.c).equation() << "\n";
    std::cout << "  from A to BC: " << medianFromThirdToFirstSecond(triangle.b, triangle.c, triangle.a).equation() << "\n";
    std::cout << "  from B to CA: " << medianFromThirdToFirstSecond(triangle.c, triangle.a, triangle.b).equation() << "\n";

    std::cout << "Altitudes:\n";
    std::cout << "  from C to AB: " << altitudeFromThirdToFirstSecond(triangle.a, triangle.b, triangle.c).equation() << "\n";
    std::cout << "  from A to BC: " << altitudeFromThirdToFirstSecond(triangle.b, triangle.c, triangle.a).equation() << "\n";
    std::cout << "  from B to CA: " << altitudeFromThirdToFirstSecond(triangle.c, triangle.a, triangle.b).equation() << "\n";

    std::cout << "Perpendicular bisectors:\n";
    std::cout << "  of AB: " << perpendicularBisector(triangle.a, triangle.b).equation() << "\n";
    std::cout << "  of BC: " << perpendicularBisector(triangle.b, triangle.c).equation() << "\n";
    std::cout << "  of CA: " << perpendicularBisector(triangle.c, triangle.a).equation() << "\n";
}

void actionTangentsFromXAxisPoint() {
    Point point;
    Parabola parabola;
    point.read("point on x-axis");
    parabola.read();
    if (point.y != 0) {
        std::cout << "The given point does not lie on the x-axis.\n";
        return;
    }
    if (!parabola.isRealParabola()) {
        std::cout << "A parabola needs a nonzero quadratic coefficient.\n";
        return;
    }
    std::vector<Line> tangents = tangentsFromXAxisPointToParabola(parabola, point);
    if (tangents.empty()) {
        std::cout << "There are no tangent lines from this point to the given parabola.\n";
        return;
    }
    std::cout << "Tangent lines:\n";
    for (std::size_t i = 0; i < tangents.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << tangents[i].equation() << "\n";
    }
}

void actionLineParabolaIntersection() {
    Line line;
    Parabola parabola;
    line.readSlopeIntercept("line");
    parabola.read();
    if (!parabola.isRealParabola()) {
        std::cout << "A parabola needs a nonzero quadratic coefficient.\n";
        return;
    }
    std::vector<Point> points = intersectLineAndParabola(line, parabola);
    if (points.empty()) {
        std::cout << "The line and parabola do not intersect.\n";
        return;
    }
    std::cout << "Intersection points:\n";
    for (const Point& point : points) {
        std::cout << "  " << point.toString(false) << "\n";
    }
}

void actionQuadrilateralType() {
    Line l1, l2, l3, l4;
    l1.readSlopeIntercept("first line");
    l2.readSlopeIntercept("second line");
    l3.readSlopeIntercept("third line");
    l4.readSlopeIntercept("fourth line");

    double a = l1.slope(), p = l2.slope(), s = l3.slope(), m = l4.slope();
    double b = l1.yIntercept(), q = l2.yIntercept(), t = l3.yIntercept(), n = l4.yIntercept();

    if (!doLinesFormQuadr(a, b, p, q, s, t, m, n)) {
        std::cout << "Given lines do not form a quadrilateral.\n";
        return;
    }

    if (isParallelogram(a, p, s, m)) {
        if (isRectangle(a, p, s, m)) std::cout << "Given lines form a rectangle.\n";
        else std::cout << "Given lines form a parallelogram.\n";
    } else if (isTrapezoid(a, p, s, m)) {
        std::cout << "Given lines form a trapezoid.\n";
    } else {
        std::cout << "Given lines form a general quadrilateral.\n";
    }
}

void actionDistancePointLine() {
    Line line;
    Point point;
    line.readSlopeIntercept("line");
    point.read("point");
    std::cout << "Distance from " << point.toString() << " to " << line.equation() << " is "
              << formatDouble(line.distanceTo(point)) << ".\n";
}

void actionLineThroughTwoPoints() {
    Point first;
    Point second;
    first.read("first point");
    second.read("second point");
    if (first.x == second.x && first.y == second.y) {
        std::cout << "The two points are identical. Infinitely many lines pass through them.\n";
        return;
    }
    Line line = Line::throughTwoPoints(first, second, "through_points");
    std::cout << "Line through the two points: " << line.equation() << "\n";
}

void actionTriangleClassification() {
    Triangle triangle;
    triangle.read();
    printTriangleReport(triangle);
}

void actionParabolaReport() {
    Parabola parabola;
    parabola.read();
    printParabolaReport(parabola);
}

void actionTangentAtParabolaPoint() {
    Parabola parabola;
    Point point;
    parabola.read();
    point.read("point on parabola");
    bool ok = false;
    Line tangent = tangentToParabolaAtPoint(parabola, point, ok);
    if (!ok) {
        std::cout << "The point does not lie on the parabola, or the function is not a parabola.\n";
        return;
    }
    std::cout << "Tangent line: " << tangent.equation() << "\n";
}

void printStartMessage() {
    printHorizontalRule('=');
    printCentered("Geometry Tool", ' ');
    printHorizontalRule('=');
    std::cout << "You can choose one of the following operations:\n\n";
    std::cout << "  1. Check whether a point lies on a given line\n";
    std::cout << "  2. Find a line through a point parallel to a given line\n";
    std::cout << "  3. Find a line through a point perpendicular to a given line\n";
    std::cout << "  4. Find the intersection point of two lines\n";
    std::cout << "  5. Find altitudes, medians and perpendicular bisectors of a triangle\n";
    std::cout << "  6. Find tangent lines to a parabola from a point on the x-axis\n";
    std::cout << "  7. Find intersection points of a parabola and a line\n";
    std::cout << "  8. Find type of quadrilateral given four lines\n";
    std::cout << "  9. Find distance from point to line\n";
    std::cout << " 10. Build a line through two points\n";
    std::cout << " 11. Classify triangle and show report\n";
    std::cout << " 12. Show parabola report\n";
    std::cout << " 13. Tangent to parabola at a given point\n";
    std::cout << "  0. Exit\n\n";
    std::cout << "Note: Main line input uses slope-intercept form y=a*x+b.\n";
    printHorizontalRule();
}

using MenuAction = std::function<void()>;

struct MenuItem {
    int id;
    std::string title;
    MenuAction action;
};

std::vector<MenuItem> createMenuItems() {
    return {
        {1,  "Point on line", actionCheckPointOnLine},
        {2,  "Parallel line", actionParallelLineThroughPoint},
        {3,  "Perpendicular line", actionPerpendicularLineThroughPoint},
        {4,  "Line intersection", actionLineIntersection},
        {5,  "Triangle special lines", actionTriangleLines},
        {6,  "Tangents from x-axis point", actionTangentsFromXAxisPoint},
        {7,  "Line and parabola intersection", actionLineParabolaIntersection},
        {8,  "Quadrilateral type", actionQuadrilateralType},
        {9,  "Point-line distance", actionDistancePointLine},
        {10, "Line through two points", actionLineThroughTwoPoints},
        {11, "Triangle classification", actionTriangleClassification},
        {12, "Parabola report", actionParabolaReport},
        {13, "Tangent at parabola point", actionTangentAtParabolaPoint}
    };
}

void executeGeometryTool() {
    std::cout << "Welcome to Geometry Tool!\n";
    char proceed = readYesNo("Would you like to proceed? Y/N: ");
    if (proceed == 'N') {
        std::cout << "Thank you for visiting the program.\n";
        return;
    }

    std::vector<MenuItem> menu = createMenuItems();

    while (true) {
        printStartMessage();
        int choice = readIntegerInRange("Enter your choice: ", 0, 13);
        if (choice == 0) break;

        auto it = std::find_if(menu.begin(), menu.end(), [choice](const MenuItem& item) {
            return item.id == choice;
        });

        if (it != menu.end()) {
            printCentered(it->title, ' ');
            printHorizontalRule();
            try {
                it->action();
            } catch (const std::range_error& error) {
                std::cout << error.what() << "\n";
            }
        } else {
            std::cout << "Invalid menu choice.\n";
        }

        char again = readYesNo("\nWould you like to run another operation? Y/N: ");
        if (again == 'N') break;
    }

    std::cout << "Thank you for using the Geometry Tool.\n";
}

void assertMessage(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
    std::cout << "[OK] " << message << "\n";
}

void runTinySelfTestSuite() {
    Line l1 = Line::fromSlopeIntercept(1, 0);
    Line l2 = Line::fromSlopeIntercept(-1, 2);
    Point intersection;
    bool hasIntersection = intersectionOfLines(l1, l2, intersection);
    assertMessage(hasIntersection, "Two non-parallel lines intersect.");
    assertMessage(areEqual(intersection.x, 1.0) && areEqual(intersection.y, 1.0), "Intersection is (1,1).");

    const auto steep = Line::fromSlopeIntercept(1e308, -1e308);
    assertMessage(areEqual(steep.distanceTo(Point(2, 0)), 1.0),
                  "A steep line has a finite distance even when slope times x overflows.");
    assertMessage(steep.distanceTo(Point(1, 0)) == 0,
                  "A point on the steep line has zero distance.");
    for (double scale : {1e-300, 1.0, -1e307}) {
        const Line line(3 * scale, 4 * scale, -5 * scale);
        assertMessage(areEqual(line.distanceTo(Point(5, 5)), 6.0),
                      "Rescaling both coefficients and the offset preserves distance.");
    }

    Point a(0, 0), b(2, 0), c(1, 2);
    Triangle triangle(a, b, c);
    assertMessage(!triangle.isDegenerate(), "Triangle is non-degenerate.");
    assertMessage(triangle.typeBySides() == "isosceles", "Triangle is isosceles.");

    Parabola parabola(1, 0, 0);
    Line horizontal = Line::fromSlopeIntercept(0, 1);
    std::vector<Point> points = intersectLineAndParabola(horizontal, parabola);
    assertMessage(points.size() == 2, "Line y=1 intersects y=x^2 twice.");

    assertMessage(intersectLineAndParabola(Line::horizontal(0), parabola).size() == 1,
                  "A tangent meets the parabola once.");
    assertMessage(intersectLineAndParabola(Line::horizontal(-2.5e-7), parabola).empty(),
                  "A line below the vertex has no intersection.");
    assertMessage(tangentsFromXAxisPointToParabola(Parabola(1, 0, -2.5e-7), a).empty(),
                  "A point just above the vertex has no real tangents.");
    auto tangents = tangentsFromXAxisPointToParabola(Parabola(1, 0, 2.5e-7), a);
    assertMessage(tangents.size() == 2 && areEqual(tangents[0].slope() * tangents[1].slope() * 1e6, -1),
                  "A point just below the vertex has two tangents.");
    assertMessage(tangentsFromXAxisPointToParabola(Parabola(1, 0, -1), Point(1, 0)).size() == 1,
                  "A point on the parabola gives one tangent.");
    bool onCurve = false;
    tangentToParabolaAtPoint(Parabola(1, 0, -2.5e-7), a, onCurve);
    assertMessage(!onCurve, "A near miss cannot supply a point of tangency.");
    assertMessage(Line::throughTwoPoints(a, Point(8e-7, 8e-7)).equation() == "y=x",
                  "A short diagonal still defines a finite slope.");
    assertMessage(intersectLineAndParabola(horizontal, Parabola(1e-8, 0, 0)).size() == 2,
                  "A nonzero quadratic term remains a parabola at small scales.");
    auto roots = intersectLineAndParabola(Line::horizontal(0), Parabola(1, -1e12, 1));
    assertMessage(roots.size() == 2 && areEqual(roots[0].x * roots[1].x, 1),
                  "The small root survives cancellation.");
    assertMessage(!doLinesFormQuadr(0, 0, 0, 1, 0, 2, 1, 0),
                  "Three parallel lines cannot bound a quadrilateral.");
    assertMessage(!doLinesFormQuadr(0, 0, 0, 1, 0, 2, 0, 3),
                  "Four parallel lines cannot bound a quadrilateral.");
    assertMessage(doLinesFormQuadr(1, 0, 1, 2, -1, 0, -1, 2) && isRectangle(1, 1, -1, -1),
                  "Two perpendicular pairs of parallel sides form a rectangle.");
    assertMessage(!isTriangleIsosceles(0, 0, 1, 0, 2, 0),
                  "Three collinear points cannot form an isosceles triangle.");
    assertMessage(formatDouble(1e-12) != "0", "A tiny nonzero root remains visible.");
    assertMessage(formatDouble(100, 0) == "100", "Integer formatting preserves trailing zeros.");

    const Triangle micro(a, Point(3e-8, 0), Point(0, 4e-8));
    assertMessage(!micro.isDegenerate() && matchesWithinRoundoff(micro.area(), 6e-16) &&
                   micro.typeBySides() == "scalene" && micro.typeByAngles() == "right",
                  "A scaled 3-4-5 triangle keeps its area and classification.");
    assertMessage(Triangle(a, Point(1e6, 0), Point(0, 1e6)).typeByAngles() == "right",
                  "A large right angle survives side length rounding.");
    assertMessage(Triangle(a, Point(1, 0), Point(0.5, 1)).typeByAngles() == "acute" &&
                  Triangle(a, Point(1, 0), Point(0.5, 0.1)).typeByAngles() == "obtuse",
                  "Dot products distinguish acute and obtuse triangles.");
    assertMessage(Triangle(a, Point(0.1, 0.3), Point(0.3, 0.9)).isDegenerate(),
                  "Decimal roundoff does not invent an area.");
    const auto shifted = Line::throughTwoPoints(Point(1e9, 1e9 + 1), Point(1e9 + 1, 1e9 + 3));
    assertMessage(shifted.yIntercept() == -999999999, "A translated short segment keeps its intercept.");
    const auto shallow = Line::fromSlopeIntercept(1e-7, -1e-7);
    assertMessage(!shallow.contains(a) && intersectionOfLines(shallow, Line::horizontal(0), intersection) &&
                  intersection.x == 1 && intersection.y == 0,
                  "A shallow nonzero slope still crosses the x-axis.");
    for (double scale : {1e-200, 1e200}) {
        const auto pair = intersectLineAndParabola(Line::horizontal(0), Parabola(scale, 0, -scale));
        assertMessage(pair.size() == 2 && pair[0].x == 1 && pair[1].x == -1,
                      "Scaling x^2 - 1 by " + formatDouble(scale) + " preserves both roots.");
        assertMessage(intersectLineAndParabola(Line::horizontal(0), Parabola(scale, 0, scale)).empty(),
                      "Scaling x^2 + 1 by " + formatDouble(scale) + " cannot create a tangent.");
    }
}

} // namespace geometry_tool

int main(int argc, char* argv[]) {
    try {
        if (argc == 1) {
            geometry_tool::executeGeometryTool();
        } else if (argc == 2 && std::string(argv[1]) == "--self-test") {
            geometry_tool::runTinySelfTestSuite();
        } else {
            std::cerr << "Usage: " << argv[0] << " [--self-test]\n";
            return 2;
        }
    } catch (const std::ios_base::failure& error) {
        if (std::cin.eof()) return 0;
        std::cerr << error.what() << '\n';
        return 1;
    } catch (const std::runtime_error& error) {
        std::cerr << "[FAIL] " << error.what() << '\n';
        return 1;
    }
    return 0;
}

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <windows.h>

using namespace std;

struct Point {
    double x, y;
};

double dist(const Point& p, const Point& q) {
    return sqrt((p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y));
}

struct MediansTag {};

class Triangle {
protected:
    static bool valid(double a, double b, double c) {
        return a > 0 && b > 0 && c > 0 && a + b > c && a + c > b && b + c > a;
    }

public:
    virtual ~Triangle() {}

    virtual double getA() const = 0;
    virtual double getB() const = 0;
    virtual double getC() const = 0;
    virtual string toString() const = 0;

    double perimeter() const { return getA() + getB() + getC(); }

    double area() const {
        double p = perimeter() / 2;
        return sqrt(p * (p - getA()) * (p - getB()) * (p - getC()));
    }

    double median(char side) const {
        double a = getA(), b = getB(), c = getC();
        switch (side) {
        case 'a': return 0.5 * sqrt(2 * b * b + 2 * c * c - a * a);
        case 'b': return 0.5 * sqrt(2 * a * a + 2 * c * c - b * b);
        case 'c': return 0.5 * sqrt(2 * a * a + 2 * b * b - c * c);
        default: throw invalid_argument("Сторона повинна бути 'a', 'b' або 'c'");
        }
    }

    double midline(char side) const {
        switch (side) {
        case 'a': return getA() / 2;
        case 'b': return getB() / 2;
        case 'c': return getC() / 2;
        default: throw invalid_argument("Сторона повинна бути 'a', 'b' або 'c'");
        }
    }

    virtual double inscribedRadius() const {
        return 2 * area() / perimeter();
    }

    virtual double circumscribedRadius() const {
        return getA() * getB() * getC() / (4 * area());
    }
};

class TriangleByVertices : public Triangle {
private:
    Point A, B, C;

public:
    TriangleByVertices(const Point& A, const Point& B, const Point& C)
        : A(A), B(B), C(C) {
        double cross = (B.x - A.x) * (C.y - A.y) - (B.y - A.y) * (C.x - A.x);
        if (fabs(cross) < 1e-12)
            throw invalid_argument("Вершини лежать на одній прямій");
    }

    double getA() const override { return dist(B, C); }
    double getB() const override { return dist(C, A); }
    double getC() const override { return dist(A, B); }

    pair<Point, Point> midlineSegment(char side) const {
        Point mAB = { (A.x + B.x) / 2, (A.y + B.y) / 2 };
        Point mBC = { (B.x + C.x) / 2, (B.y + C.y) / 2 };
        Point mCA = { (C.x + A.x) / 2, (C.y + A.y) / 2 };
        switch (side) {
        case 'a': return make_pair(mAB, mCA);
        case 'b': return make_pair(mAB, mBC);
        case 'c': return make_pair(mCA, mBC);
        default: throw invalid_argument("Сторона повинна бути 'a', 'b' або 'c'");
        }
    }

    string toString() const override {
        ostringstream os;
        os << "Трикутник за вершинами: A(" << A.x << "; " << A.y << "), B("
            << B.x << "; " << B.y << "), C(" << C.x << "; " << C.y << ")";
        return os.str();
    }
};

class TriangleBySides : public Triangle {
protected:
    double a, b, c;

public:
    TriangleBySides(double a, double b, double c) : a(a), b(b), c(c) {
        if (!valid(a, b, c))
            throw invalid_argument("Сторони не утворюють трикутник");
    }

    TriangleBySides(MediansTag, double m1, double m2, double m3) {
        if (!valid(m1, m2, m3))
            throw invalid_argument("Медіани не утворюють трикутник");
        a = 2.0 / 3.0 * sqrt(2 * m2 * m2 + 2 * m3 * m3 - m1 * m1);
        b = 2.0 / 3.0 * sqrt(2 * m1 * m1 + 2 * m3 * m3 - m2 * m2);
        c = 2.0 / 3.0 * sqrt(2 * m1 * m1 + 2 * m2 * m2 - m3 * m3);
    }

    double getA() const override { return a; }
    double getB() const override { return b; }
    double getC() const override { return c; }

    string toString() const override {
        ostringstream os;
        os << "Трикутник за сторонами: a=" << a << ", b=" << b << ", c=" << c;
        return os.str();
    }
};

class RightTriangle : public TriangleBySides {
public:
    RightTriangle(double leg1, double leg2)
        : TriangleBySides(leg1, leg2, sqrt(leg1* leg1 + leg2 * leg2)) {
    }

    double inscribedRadius() const override { return (a + b - c) / 2; }
    double circumscribedRadius() const override { return c / 2; }

    string toString() const override {
        ostringstream os;
        os << "Прямокутний трикутник: катети " << a << " і " << b
            << ", гіпотенуза " << c;
        return os.str();
    }
};

void describe(const Triangle& t) {
    cout << t.toString() << endl;
    cout << "  Сторони: a=" << t.getA() << ", b=" << t.getB() << ", c=" << t.getC() << endl;
    cout << "  Периметр: " << t.perimeter() << ", площа: " << t.area() << endl;
    cout << "  Медіани: m_a=" << t.median('a') << ", m_b=" << t.median('b')
        << ", m_c=" << t.median('c') << endl;
    cout << "  Середні лінії (паралельні сторонам a, b, c): " << t.midline('a')
        << ", " << t.midline('b') << ", " << t.midline('c') << endl;
    cout << "  Радіус вписаного кола: " << t.inscribedRadius()
        << ", описаного: " << t.circumscribedRadius() << endl;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << fixed << setprecision(3);

    TriangleBySides base(3, 4, 5);

    vector<Triangle*> list;
    list.push_back(new TriangleByVertices(Point{ 0, 0 }, Point{ 4, 0 }, Point{ 0, 3 }));
    list.push_back(new TriangleBySides(5, 6, 7));
    list.push_back(new TriangleBySides(MediansTag(), base.median('a'),
        base.median('b'), base.median('c')));
    list.push_back(new RightTriangle(3, 4));

    cout << "--- Поліморфна робота з ієрархією ---" << endl;
    for (size_t i = 0; i < list.size(); i++) {
        cout << endl << i + 1 << ") ";
        describe(*list[i]);
    }

    cout << endl << "--- Середня лінія за вершинами ---" << endl;
    TriangleByVertices tv(Point{ 0, 0 }, Point{ 4, 0 }, Point{ 0, 3 });
    pair<Point, Point> seg = tv.midlineSegment('a');
    cout << "Середня лінія, паралельна стороні a: (" << seg.first.x << "; " << seg.first.y
        << ") - (" << seg.second.x << "; " << seg.second.y << ")" << endl;

    cout << endl << "--- Обробка помилок ---" << endl;
    try {
        TriangleBySides bad(1, 2, 5);
    }
    catch (const invalid_argument& e) {
        cout << "Помилка: " << e.what() << endl;
    }
    try {
        TriangleByVertices bad(Point{ 0, 0 }, Point{ 1, 1 }, Point{ 2, 2 });
    }
    catch (const invalid_argument& e) {
        cout << "Помилка: " << e.what() << endl;
    }
    try {
        base.median('x');
    }
    catch (const invalid_argument& e) {
        cout << "Помилка: " << e.what() << endl;
    }

    for (size_t i = 0; i < list.size(); i++) delete list[i];

    return 0;
}
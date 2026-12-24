#include "math/Vec2.h"
#include <cmath>
#include <sstream>
#include <stdexcept>

// Costruttore default: inizializza a (0, 0)
Vec2::Vec2() : x(0.0), y(0.0) {}

// Costruttore da coordinate
Vec2::Vec2(double x, double y) : x(x), y(y) {}

// Formattazione a stringa "(x, y)"
std::string Vec2::toString() const {
    std::ostringstream ss;
    ss << "(" << x << ", " << y << ")";
    return ss.str();
}

// Norma euclidea
double Vec2::mod() const {
    return std::sqrt(x * x + y * y);
}

// Restituisce il versore associato; solleva eccezione se modulo < 1e-12
Vec2 Vec2::norm() const {
    double m = mod();
    if (m < 1e-12) {
        throw std::invalid_argument("Normalizzazione di un vettore nullo in Vec2");
    }
    return Vec2(x / m, y / m);
}

// Somma tra vettori
Vec2 Vec2::operator+(const Vec2& other) const {
    return Vec2(x + other.x, y + other.y);
}

// Sottrazione tra vettori
Vec2 Vec2::operator-(const Vec2& other) const {
    return Vec2(x - other.x, y - other.y);
}

// Negazione (inverte il verso)
Vec2 Vec2::operator-() const {
    return Vec2(-x, -y);
}

// Moltiplicazione per scalare
Vec2 Vec2::operator*(double scalar) const {
    return Vec2(x * scalar, y * scalar);
}

// Divisione per scalare (solleva eccezione per divisione per zero)
Vec2 Vec2::operator/(double scalar) const {
    if (std::abs(scalar) < 1e-12) {
        throw std::invalid_argument("Divisione per zero in Vec2");
    }
    return Vec2(x / scalar, y / scalar);
}

// Moltiplicazione scalare * vettore
Vec2 operator*(double scalar, const Vec2& v) {
    return v * scalar;
}

// Assegnamento con somma
Vec2& Vec2::operator+=(const Vec2& other) {
    x += other.x;
    y += other.y;
    return *this;
}

// Assegnamento con sottrazione
Vec2& Vec2::operator-=(const Vec2& other) {
    x -= other.x;
    y -= other.y;
    return *this;
}

// Assegnamento con moltiplicazione scalare
Vec2& Vec2::operator*=(double scalar) {
    x *= scalar;
    y *= scalar;
    return *this;
}

// Assegnamento con divisione scalare
Vec2& Vec2::operator/=(double scalar) {
    if (std::abs(scalar) < 1e-12) {
        throw std::invalid_argument("Divisione per zero in Vec2");
    }
    x /= scalar;
    y /= scalar;
    return *this;
}


// Output su stream
std::ostream& operator<<(std::ostream& os, const Vec2& v) {
    os << v.toString();
    return os;
}

#include "math/Vec3.h"
#include <cmath>
#include <sstream>
#include <stdexcept>

// Costruttore default: inizializza a (0, 0)
Vec3::Vec3() : x(0.0), y(0.0), z(0.0) {}

// Costruttore da coordinate
Vec3::Vec3(double x, double y, double z) : x(x), y(y), z(z) {}

// Formattazione a stringa "(x, y)"
std::string Vec3::toString() const {
    std::ostringstream ss;
    ss << "(" << x << ", " << y << ", " << z << ")";
    return ss.str();
}

// Norma euclidea
double Vec3::mod() const {
    return std::sqrt(x * x + y * y + z*z);
}

// Restituisce il versore associato; solleva eccezione se modulo < 1e-12
Vec3 Vec3::norm() const {
    double m = mod();
    if (m < 1e-12) {
        throw std::invalid_argument("Normalizzazione di un vettore nullo in Vec3");
    }
    return Vec3(x / m, y / m, z / m);
}

// Somma tra vettori
Vec3 Vec3::operator+(const Vec3& other) const {
    return Vec3(x + other.x, y + other.y, z+ other.z);
}

// Sottrazione tra vettori
Vec3 Vec3::operator-(const Vec3& other) const {
    return Vec3(x - other.x, y - other.y, z - other.z);
}

// Negazione (inverte il verso)
Vec3 Vec3::operator-() const {
    return Vec3(-x, -y, -z);
}

// Moltiplicazione per scalare
Vec3 Vec3::operator*(double scalar) const {
    return Vec3(x * scalar, y * scalar, z * scalar);
}

// Divisione per scalare (solleva eccezione per divisione per zero)
Vec3 Vec3::operator/(double scalar) const {
    if (std::abs(scalar) < 1e-12) {
        throw std::invalid_argument("Divisione per zero in Vec3");
    }
    return Vec3(x / scalar, y / scalar, z / scalar);
}

// Moltiplicazione scalare * vettore
Vec3 operator*(double scalar, const Vec3& v) {
    return v * scalar;
}

// Assegnamento con somma
Vec3& Vec3::operator+=(const Vec3& other) {
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}

// Assegnamento con sottrazione
Vec3& Vec3::operator-=(const Vec3& other) {
    x -= other.x;
    y -= other.y;
    z -= other.z;
    return *this;
}

// Assegnamento con moltiplicazione scalare
Vec3& Vec3::operator*=(double scalar) {
    x *= scalar;
    y *= scalar;
    z *= scalar;
    return *this;
}

// Assegnamento con divisione scalare
Vec3& Vec3::operator/=(double scalar) {
    if (std::abs(scalar) < 1e-12) {
        throw std::invalid_argument("Divisione per zero in Vec3");
    }
    x /= scalar;
    y /= scalar;
    z /= scalar;
    return *this;
}

// Output su stream
std::ostream& operator<<(std::ostream& os, const Vec3& v) {
    os << v.toString();
    return os;
}

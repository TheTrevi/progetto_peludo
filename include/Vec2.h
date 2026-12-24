#ifndef Vec2_H
#define Vec2_H

#include <iostream>
#include <string>

// Classe per la rappresentazione e l'algebra di vettori/punti 2D (x, y).
class Vec2 {
public:
    double x;
    double y;

    // Costruttori: default all'origine (0, 0) o da coordinate fornite
    Vec2();
    Vec2(double x, double y);

    // Rappresentazione in stringa nel formato "(x, y)"
    std::string toString() const;

    // Norma euclidea sqrt(x^2 + y^2)
    double mod() const;

    // Versore normalizzato (lunghezza 1). Lancia eccezione se vettore nullo
    Vec2 norm() const;

    // Operatori aritmetici vettoriali e scalari
    Vec2 operator+(const Vec2& other) const;
    Vec2 operator-(const Vec2& other) const;
    Vec2 operator-() const; // Negazione unaria (-v)
    Vec2 operator*(double scalar) const;
    Vec2 operator/(double scalar) const;

    // Prodotto scalare * vettore (moltiplicazione a sinistra)
    friend Vec2 operator*(double scalar, const Vec2& v);

    // Operatori di assegnamento composto
    Vec2& operator+=(const Vec2& other);
    Vec2& operator-=(const Vec2& other);
    Vec2& operator*=(double scalar);
    Vec2& operator/=(double scalar);

    // XOutput
    friend std::ostream& operator<<(std::ostream& os, const Vec2& v);
};

std::ostream& operator<<(std::ostream& os, const Vec2& v);

#endif // Vec2_H

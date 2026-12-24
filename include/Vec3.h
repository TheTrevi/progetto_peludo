#ifndef Vec3_H
#define Vec3_H

#include <iostream>
#include <string>

// Classe per la rappresentazione e l'algebra di vettori/punti 2D (x, y).
class Vec3 {
public:
    double x;
    double y;
    double z;

    // Costruttori: default all'origine (0, 0) o da coordinate fornite
    Vec3();
    Vec3(double x, double y, double z);

    // Rappresentazione in stringa nel formato "(x, y)"
    std::string toString() const;

    // Norma euclidea sqrt(x^2 + y^2)
    double mod() const;

    // Versore normalizzato (lunghezza 1). Lancia eccezione se vettore nullo
    Vec3 norm() const;

    // Operatori aritmetici vettoriali e scalari
    Vec3 operator+(const Vec3& other) const;
    Vec3 operator-(const Vec3& other) const;
    Vec3 operator-() const; // Negazione unaria (-v)
    Vec3 operator*(double scalar) const;
    Vec3 operator/(double scalar) const;

    // Prodotto scalare * vettore (moltiplicazione a sinistra)
    friend Vec3 operator*(double scalar, const Vec3& v);

    // Operatori di assegnamento composto
    Vec3& operator+=(const Vec3& other);
    Vec3& operator-=(const Vec3& other);
    Vec3& operator*=(double scalar);
    Vec3& operator/=(double scalar);

    // XOutput
    friend std::ostream& operator<<(std::ostream& os, const Vec3& v);
};

std::ostream& operator<<(std::ostream& os, const Vec3& v);

#endif // Vec3_H

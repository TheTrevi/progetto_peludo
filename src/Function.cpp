#include "../includes/Function.h"
#include "../includes/Vec2.h"
#include "../extern/include/exprtk.hpp"
#include <stdexcept>

struct Function::Impl { //Implementazione per exprtk
    mutable double varX;
    mutable double varY;
    exprtk::symbol_table<double> symbolTable;
    exprtk::expression<double> expression;

    Impl() : varX(0.0), varY(0.0) {
        symbolTable.add_variable("x", varX);
        symbolTable.add_variable("y", varY);
        symbolTable.add_constants();
        expression.register_symbol_table(symbolTable);
    }
};

Function::Function()
    : impl_(new Impl()), valid_(false) {}

Function::~Function() = default;

bool Function::newParse(const std::string& expr) {//Esegui il parser
    valid_ = false;
    errorMessage_.clear();

    if (expr.empty()) {
        errorMessage_ = "Espressione vuota.";
        return false;
    }

    exprtk::parser<double> parser;
    if (!parser.compile(expr, impl_->expression)) {
        errorMessage_ = parser.error();
        if (errorMessage_.empty()) {
            errorMessage_ = "Errore di parsing dell'espressione.";
        }
        return false;
    }

    valid_ = true;
    return true;
}


double Function::evaluate(const Vec2& p) const {// ottieni il valore della funzione in un punto
    if (!valid_) {
        throw std::runtime_error("Funzione non valida: " + errorMessage_);
    }
    impl_->varX = p.x;
    impl_->varY = p.y;
    return impl_->expression.value();
}

Vec2 Function::gradient(const Vec2& p) const {//e il suo grediente
    if (!valid_) {
        throw std::runtime_error("Funzione non valida: " + errorMessage_);
    }
    const double h = 1e-5;
    const double dfdx = (evaluate(Vec2(p.x + h, p.y)) - evaluate(Vec2(p.x - h, p.y))) / (2.0 * h);
    const double dfdy = (evaluate(Vec2(p.x, p.y + h)) - evaluate(Vec2(p.x, p.y - h))) / (2.0 * h);
    return Vec2(dfdx, dfdy);
}

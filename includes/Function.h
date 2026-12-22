#include <string>
#include <memory>

class Vector2;

class Function {
    public:
        Function();
        ~Function();
        bool newParse(const std::string& expr);
        Vector2 gradient(const Vector2& p) const;
        double evaluate(const Vector2& p) const;

    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
        bool valid_;
        std::string errorMessage_;
};


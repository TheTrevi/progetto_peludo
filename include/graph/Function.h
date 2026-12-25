#include <string>
#include <memory>

class Vec2;

class Function {
    public:
        Function();
        ~Function();
        bool newParse(const std::string& expr);
        Vec2 gradient(const Vec2& p) const;
        double evaluate(const Vec2& p) const;

        std::string getErrorMessage() {return errorMessage_;}

    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
        bool valid_;
        std::string errorMessage_;
};

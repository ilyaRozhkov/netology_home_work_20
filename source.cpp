#include <iostream>
#include <windows.h>
#include <string>
#include <cassert>
#include <stdexcept>

class Fraction {
private:
    int numerator;
    int denominator;

    static int gcd(int a, int b) {
        a = std::abs(a);
        b = std::abs(b);
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }

    void reduce() {
        if (denominator == 0) {
            throw std::invalid_argument("Denominator cannot be zero");
        }
        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }
        int g = gcd(numerator, denominator);
        numerator /= g;
        denominator /= g;
    }

public:
    Fraction(int num = 0, int den = 1) : numerator(num), denominator(den) {
        reduce();
    }

    std::string dump() const {
        return std::to_string(numerator) + "/" + std::to_string(denominator);
    }

    Fraction operator-() const {
        return Fraction(-numerator, denominator);
    }

    Fraction& operator++() {
        *this = *this + Fraction(1, 1);
        return *this;
    }

    Fraction operator++(int) {
        Fraction old = *this;
        ++(*this);
        return old;
    }

    Fraction& operator--() {
        *this = *this - Fraction(1, 1);
        return *this;
    }

    Fraction operator--(int) {
        Fraction old = *this;
        --(*this);
        return old;
    }

    Fraction operator+(const Fraction& other) const {
        int new_num = numerator * other.denominator + other.numerator * denominator;
        int new_den = denominator * other.denominator;
        return Fraction(new_num, new_den);
    }

    Fraction operator-(const Fraction& other) const {
        int new_num = numerator * other.denominator - other.numerator * denominator;
        int new_den = denominator * other.denominator;
        return Fraction(new_num, new_den);
    }

    Fraction operator*(const Fraction& other) const {
        int new_num = numerator * other.numerator;
        int new_den = denominator * other.denominator;
        return Fraction(new_num, new_den);
    }

    Fraction operator/(const Fraction& other) const {
        if (other.numerator == 0) {
            throw std::invalid_argument("На 0 делить нельзя");
        }
        int new_num = numerator * other.denominator;
        int new_den = denominator * other.numerator;
        return Fraction(new_num, new_den);
    }

    bool operator==(const Fraction& other) const {
        return numerator * other.denominator == other.numerator * denominator;
    }

    bool operator!=(const Fraction& other) const {
        return !(*this == other);
    }

    bool operator<(const Fraction& other) const {
        return numerator * other.denominator < other.numerator * denominator;
    }

    bool operator>(const Fraction& other) const {
        return other < *this;
    }

    bool operator<=(const Fraction& other) const {
        return !(*this > other);
    }

    bool operator>=(const Fraction& other) const {
        return !(*this < other);
    }
};


int main()
{
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    // Тест 1: Проверка конструкторов и dump
    {
        Fraction f1(3, 4);
        Fraction f2(4, 5);
        assert(f1.dump() == "3/4");
        assert(f2.dump() == "4/5");
    }

    // Тест 2: Проверка неравенства (4/3 и 6/11)
    {
        Fraction f1(4, 3);
        Fraction f2(6, 11);
        assert(!(f1 == f2));
        assert(f1 != f2);
        assert(!(f1 < f2));
        assert(f1 > f2);
        assert(!(f1 <= f2));
        assert(f1 >= f2);
    }

    // Тест 3: Проверка равенства (4/3 и 8/6)
    {
        Fraction f1(4, 3);
        Fraction f2(8, 6);
        assert(f1 == f2);
        assert(!(f1 != f2));
        assert(!(f1 < f2));
        assert(!(f1 > f2));
        assert(f1 <= f2);
        assert(f1 >= f2);
    }

    // Тест 4: Проверка сценария с арифметикой и инкрементами/декрементами
    {
        Fraction f1(3, 4);
        Fraction f2(4, 5);
        assert((f1 + f2).dump() == "31/20");
        assert((f1 - f2).dump() == "-1/20");
        assert((f1 * f2).dump() == "3/5");
        assert((f1 / f2).dump() == "15/16");

        assert((++f1 * f2).dump() == "7/5");   
        assert(f1.dump() == "7/4");            

        assert((f1-- * f2).dump() == "7/5");   
        assert(f1.dump() == "3/4");            
    }

    // Тест 5: Проверка унарного минуса
    {
        Fraction f1(2, 3);
        Fraction f2(-2, 3);
        assert((-f1).dump() == "-2/3");
        assert((-f2).dump() == "2/3");
        assert((-f1) == f2);
    }

    // Тест 6: Проверка сокращения дробей
    {
        Fraction f1(4, 8);
        Fraction f2(2, 4);
        Fraction f3(1, 2);
        assert(f1.dump() == "1/2");
        assert(f2.dump() == "1/2");
        assert(f3.dump() == "1/2");
        assert(f1 == f2);
        assert(f2 == f3);
    }

    // Тест 7: Проверка отрицательных дробей
    {
        Fraction f1(-3, 4);
        Fraction f2(3, -4);
        Fraction f3(-3, -4);
        assert(f1.dump() == "-3/4");
        assert(f2.dump() == "-3/4");
        assert(f3.dump() == "3/4");
        assert(f1 == f2);
        assert(f1 != f3);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;

}

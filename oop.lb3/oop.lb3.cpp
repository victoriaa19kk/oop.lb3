#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

class Car {
private:
    string brand;        // марка автомобіля
    string color;        // колір
    int horsepower;      // потужність (к.с.)
    double engineVolume; // об’єм двигуна (л)

public:
    Car(string brand = "N/A", string color = "N/A", int horsepower = 0, double engineVolume = 0.0) {
        setHorsepower(horsepower);
        setEngineVolume(engineVolume);
        this->brand = brand;
        this->color = color;
    }

    void setHorsepower(int hp) {
        if (hp < 0) throw invalid_argument("Помилка: потужність не може бути від’ємною!");
        horsepower = hp;
    }

    void setEngineVolume(double vol) {
        if (vol <= 0) throw invalid_argument("Помилка: об’єм двигуна має бути більшим за 0!");
        engineVolume = vol;
    }

    Car& operator+=(int addHp) {
        if (addHp < 0) throw invalid_argument("Помилка: оператор += не може зменшувати потужність!");
        horsepower += addHp;
        return *this;
    }

    friend istream& operator>>(istream& in, Car& c) {
        cout << "Введіть марку: ";
        in >> c.brand;

        cout << "Введіть колір: ";
        in >> c.color;

        try {
            cout << "Введіть потужність: ";
            in >> c.horsepower;
            c.setHorsepower(c.horsepower);

            cout << "Введіть об’єм двигуна: ";
            in >> c.engineVolume;
            c.setEngineVolume(c.engineVolume);
        }
        catch (const invalid_argument& e) {
            cout << e.what() << endl;
        }

        return in;
    }

    friend ostream& operator<<(ostream& out, const Car& c) {
        out << "Марка: " << c.brand
            << ", Колір: " << c.color
            << ", Потужність: " << c.horsepower << " к.с."
            << ", Об’єм двигуна: " << c.engineVolume << " л";
        return out;
    }

    bool searchByBrand(string b) const { return brand == b; }
    bool searchByColor(string c) const { return color == c; }
    bool searchByHorsepower(int hp) const { return horsepower == hp; }
};

int main() {

    Car car;
    cin >> car;

    cout << "\nАвто після введення:\n" << car << endl;

    cout << "\nЗбільшуємо потужність на 50..." << endl;
    car += 50;

    cout << "Після нарощування потужності:\n" << car << endl;

    return 0;
}
// ============================================================
// Práctica 13 - Programación Orientada a Objetos con Herencia
// Tema: POO — clases, herencia, polimorfismo
// ============================================================
#include <iostream>
#include <string>
using namespace std;

// ---- Clase base ----
class Figura {
protected:
    string nombre;
    string color;

public:
    Figura(string nom, string col) : nombre(nom), color(col) {}

    // Método virtual — cada figura calcula su área diferente
    virtual double calcularArea()      = 0; // pura
    virtual double calcularPerimetro() = 0;

    virtual void mostrarInfo() {
        cout << "\n--- " << nombre << " ---" << endl;
        cout << "Color:     " << color          << endl;
        cout << "Área:      " << calcularArea()      << endl;
        cout << "Perímetro: " << calcularPerimetro() << endl;
    }

    virtual ~Figura() {}
};

// ---- Círculo ----
class Circulo : public Figura {
    double radio;
    const double PI = 3.14159265;

public:
    Circulo(string color, double r)
        : Figura("Círculo", color), radio(r) {}

    double calcularArea()      override { return PI * radio * radio; }
    double calcularPerimetro() override { return 2 * PI * radio; }

    void mostrarInfo() override {
        Figura::mostrarInfo();
        cout << "Radio:     " << radio << endl;
    }
};

// ---- Rectángulo ----
class Rectangulo : public Figura {
    double base, altura;

public:
    Rectangulo(string color, double b, double h)
        : Figura("Rectángulo", color), base(b), altura(h) {}

    double calcularArea()      override { return base * altura; }
    double calcularPerimetro() override { return 2 * (base + altura); }

    void mostrarInfo() override {
        Figura::mostrarInfo();
        cout << "Base:      " << base   << endl;
        cout << "Altura:    " << altura << endl;
    }
};

// ---- Triángulo ----
class Triangulo : public Figura {
    double a, b, c; // lados

public:
    Triangulo(string color, double a, double b, double c)
        : Figura("Triángulo", color), a(a), b(b), c(c) {}

    double calcularArea() override {
        // Fórmula de Herón
        double s = (a + b + c) / 2;
        return sqrt(s * (s-a) * (s-b) * (s-c));
    }

    double calcularPerimetro() override { return a + b + c; }
};

int main() {
    cout << "=== FIGURAS GEOMÉTRICAS — POO ===" << endl;

    // Polimorfismo: arreglo de punteros a la clase base
    Figura* figuras[3];
    figuras[0] = new Circulo("Rojo", 5.0);
    figuras[1] = new Rectangulo("Azul", 8.0, 4.0);
    figuras[2] = new Triangulo("Verde", 3.0, 4.0, 5.0);

    for (int i = 0; i < 3; i++) {
        figuras[i]->mostrarInfo();
        delete figuras[i];
    }

    return 0;
}

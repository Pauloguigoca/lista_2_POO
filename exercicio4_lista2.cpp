#include <iostream>
#include <vector>
#include <string>

using namespace std;

class ElementoGrafico {
public:
    virtual ~ElementoGrafico() = default;

    virtual void exibir() const = 0;
    virtual void deslocar(int dx, int dy) = 0;
    virtual float calcularArea() const = 0;
    virtual float calcularPerimetro() const = 0;

    virtual ElementoGrafico* copiar() const = 0;
};


class FormaCircular : public ElementoGrafico {
    int cx, cy;
    float r;

public:
    FormaCircular(int x, int y, float raio)
        : cx(x), cy(y), r(raio) {
        if (r <= 0)
            cout << "Aviso: raio invalido\n";
    }

    ~FormaCircular() {
        cout << "FormaCircular removida\n";
    }

    void exibir() const override {
        cout << "Circulo em (" << cx << "," << cy
             << ") raio=" << r << endl;
    }

    void deslocar(int dx, int dy) override {
        cx += dx;
        cy += dy;
    }

    float calcularArea() const override {
        return 3.14f * r * r;
    }

    float calcularPerimetro() const override {
        return 2 * 3.14f * r;
    }

    ElementoGrafico* copiar() const override {
        return new FormaCircular(*this);
    }
};

class FormaRetangular : public ElementoGrafico {
    int px, py;
    float w, h;

public:
    FormaRetangular(int x, int y, float largura, float altura)
        : px(x), py(y), w(largura), h(altura) {
        if (w <= 0 || h <= 0)
            cout << "Aviso: dimensoes invalidas\n";
    }

    ~FormaRetangular() {
        cout << "FormaRetangular removida\n";
    }

    void exibir() const override {
        cout << "Retangulo em (" << px << "," << py
             << ") largura=" << w
             << " altura=" << h << endl;
    }

    void deslocar(int dx, int dy) override {
        px += dx;
        py += dy;
    }

    float calcularArea() const override {
        return w * h;
    }

    float calcularPerimetro() const override {
        return 2 * (w + h);
    }

    ElementoGrafico* copiar() const override {
        return new FormaRetangular(*this);
    }
};

class FormaPoligonal : public ElementoGrafico {
    vector<pair<int,int>> pontos;

public:
    FormaPoligonal(const vector<pair<int,int>>& pts)
        : pontos(pts) {
        if (pontos.size() < 3)
            cout << "Aviso: poligono invalido\n";
    }

    ~FormaPoligonal() {
        cout << "FormaPoligonal removida\n";
    }

    void exibir() const override {
        cout << "Poligono com "
             << pontos.size()
             << " vertices\n";
    }

    void deslocar(int dx, int dy) override {
        for (auto& p : pontos) {
            p.first += dx;
            p.second += dy;
        }
    }

    float calcularArea() const override {
        return 0; // nao implementado
    }

    float calcularPerimetro() const override {
        return 0; // nao implementado
    }

    ElementoGrafico* copiar() const override {
        return new FormaPoligonal(*this);
    }
};

class Operacao {
public:
    virtual ~Operacao() = default;
    virtual void executar(ElementoGrafico& e) = 0;
};

class OperacaoEscala : public Operacao {
    float escala;

public:
    OperacaoEscala(float e) : escala(e) {
        if (e <= 0)
            cout << "Aviso: escala invalida\n";
    }

    void executar(ElementoGrafico&) override {
        cout << "Aplicando escala generica\n";
    }
};

class OperacaoRotacao : public Operacao {
    int angulo;

public:
    OperacaoRotacao(int a) : angulo(a) {}

    void executar(ElementoGrafico&) override {
        cout << "Aplicando rotacao de "
             << angulo << " graus\n";
    }
};

class MotorRender {
    vector<ElementoGrafico*> objetos;

public:
    void inserir(ElementoGrafico* e) {
        objetos.push_back(e);
    }

    void desenharCena() const {
        cout << "\nDesenhando cena:\n";
        for (const auto& e : objetos)
            e->exibir();
    }
};

int main() {
    FormaCircular f1(5, 5, 4);
    FormaRetangular f2(0, 0, 12, 8);
    FormaPoligonal f3({{0,0},{6,0},{6,6}});

    MotorRender motor;
    motor.inserir(&f1);
    motor.inserir(&f2);
    motor.inserir(&f3);

    motor.desenharCena();

    OperacaoRotacao rot(30);
    OperacaoEscala esc(1.5f);

    rot.executar(f1);
    esc.executar(f2);

    return 0;
}

#include <iostream>
#include <string>
#include <vector>
#include <memory>

using namespace std;

class UnidadeAutonoma {
protected:
    int codigo;
    string localAtual;
    double nivelEnergia;
    string trajeto;

public:
    UnidadeAutonoma(int c, string l, double n)
        : codigo(c), localAtual(l), nivelEnergia(n) {}

    virtual ~UnidadeAutonoma() = default;

    int id() const { return codigo; }
    double bateria() const { return nivelEnergia; }

    void atualizarBateria(double v) {
        nivelEnergia = v < 0 ? 0 : (v > 100 ? 100 : v);
    }

    void atualizarLocal(const string& l) {
        localAtual = l;
    }

    virtual double gastoPorKm() const = 0;
    virtual bool haObstaculo() const { return false; }
    virtual void recarregar() = 0;

    virtual void definirRota(const string& destino) {
        trajeto = localAtual + " -> " + destino;
        cout << "Veiculo " << codigo << " rota definida: " << trajeto << endl;
    }

    virtual void deslocar() {
        if (trajeto.empty()) {
            cout << "Veiculo " << codigo << " sem rota definida\n";
            return;
        }

        if (haObstaculo()) {
            cout << "Veiculo " << codigo << " obstaculo detectado\n";
            return;
        }

        double distancia = 10.0;
        atualizarBateria(nivelEnergia - gastoPorKm() * distancia);
        atualizarLocal(trajeto);

        cout << "Veiculo " << codigo
             << " chegou a " << localAtual
             << " | bateria: " << nivelEnergia << "%\n";
    }

    virtual string resumo() const {
        return "ID=" + to_string(codigo) +
               " LOCAL=" + localAtual +
               " BATERIA=" + to_string((int)nivelEnergia) + "%";
    }
};

class MetodoRecarga {
public:
    virtual ~MetodoRecarga() = default;
    virtual void executar(UnidadeAutonoma& u) = 0;
};

class RecargaTotal : public MetodoRecarga {
public:
    void executar(UnidadeAutonoma& u) override {
        u.atualizarBateria(100);
        cout << "Recarga completa realizada\n";
    }
};

class RecargaParcial : public MetodoRecarga {
public:
    void executar(UnidadeAutonoma& u) override {
        u.atualizarBateria(u.bateria() + 60);
        cout << "Recarga parcial realizada\n";
    }
};

class VeiculoLeve : public UnidadeAutonoma {
    int ocupantes;
    unique_ptr<MetodoRecarga> recarga;

public:
    VeiculoLeve(int c, string l, double n, int o, unique_ptr<MetodoRecarga> r)
        : UnidadeAutonoma(c, l, n), ocupantes(o), recarga(move(r)) {}

    double gastoPorKm() const override { return 0.8; }

    void deslocar() override {
        if (bateria() < 20) recarga->executar(*this);
        UnidadeAutonoma::deslocar();
    }

    void recarregar() override {
        recarga->executar(*this);
    }

    string resumo() const override {
        return "Carro | " + UnidadeAutonoma::resumo();
    }
};

class VeiculoPesado : public UnidadeAutonoma {
    double cargaMax;
    int qtdEixos;
    unique_ptr<MetodoRecarga> recarga;

public:
    VeiculoPesado(int c, string l, double n, double carga, int e, unique_ptr<MetodoRecarga> r)
        : UnidadeAutonoma(c, l, n),
          cargaMax(carga), qtdEixos(e), recarga(move(r)) {}

    double gastoPorKm() const override { return 2.0; }

    void definirRota(const string& destino) override {
        string rotaFinal = destino;
        if (destino.find("restricao") != string::npos)
            rotaFinal += "_alternativa";

        UnidadeAutonoma::definirRota(rotaFinal);
    }

    void deslocar() override {
        if (bateria() < 25) recarga->executar(*this);
        UnidadeAutonoma::deslocar();
    }

    void recarregar() override {
        recarga->executar(*this);
    }

    string resumo() const override {
        return "Caminhao | " + UnidadeAutonoma::resumo();
    }
};

class TransporteColetivo : public UnidadeAutonoma {
    int capacidade;
    bool acessivel;
    vector<string> pontos;
    unique_ptr<MetodoRecarga> recarga;

public:
    TransporteColetivo(int c, string l, double n, int cap, bool ac,
                       vector<string> p, unique_ptr<MetodoRecarga> r)
        : UnidadeAutonoma(c, l, n),
          capacidade(cap), acessivel(ac),
          pontos(p), recarga(move(r)) {}

    double gastoPorKm() const override { return 1.5; }

    void definirRota(const string& destino) override {
        string rotaFinal = destino;
        for (const auto& p : pontos)
            if (rotaFinal.find(p) == string::npos)
                rotaFinal += " +" + p;

        UnidadeAutonoma::definirRota(rotaFinal);
    }

    void deslocar() override {
        if (bateria() < 30) recarga->executar(*this);
        UnidadeAutonoma::deslocar();
    }

    void recarregar() override {
        recarga->executar(*this);
    }

    string resumo() const override {
        return "Onibus | " + UnidadeAutonoma::resumo();
    }
};

class CentralControle {
    vector<unique_ptr<UnidadeAutonoma>> veiculos;

public:
    void registrar(unique_ptr<UnidadeAutonoma> u) {
        veiculos.push_back(move(u));
    }

    void distribuirRotas(const vector<string>& destinos) {
        for (size_t i = 0; i < veiculos.size(); i++) {
            if (i < destinos.size())
                veiculos[i]->definirRota(destinos[i]);
            else
                veiculos[i]->definirRota("central");
        }
    }

    void executarOperacao() {
        for (auto& v : veiculos)
            v->deslocar();
    }

    void emitirRelatorios() const {
        cout << "\nSTATUS DA FROTA\n";
        for (const auto& v : veiculos)
            cout << v->resumo() << endl;
    }
};

int main() {
    CentralControle sistema;

    sistema.registrar(make_unique<VeiculoLeve>(
        1, "BaseA", 70, 4, make_unique<RecargaTotal>()));

    sistema.registrar(make_unique<VeiculoPesado>(
        2, "BaseB", 55, 15000, 4, make_unique<RecargaParcial>()));

    sistema.registrar(make_unique<TransporteColetivo>(
        3, "BaseC", 45, 50, true,
        vector<string>{"P1", "P2"}, make_unique<RecargaTotal>()));

    vector<string> destinos = {
        "TerminalX",
        "rota_com_restricao",
        "TerminalY"
    };

    sistema.distribuirRotas(destinos);
    sistema.emitirRelatorios();
    sistema.executarOperacao();
    sistema.emitirRelatorios();

    return 0;
}

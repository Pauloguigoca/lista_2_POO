#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <iomanip>
#include <sstream>

using namespace std;

class Empregado {
protected:
    int codigo;
    string nomeCompleto;
    string identificacao;

public:
    Empregado(int c, string n, string id)
        : codigo(c), nomeCompleto(n), identificacao(id) {}

    virtual ~Empregado() = default;

    virtual double valorReceber() const = 0;
    virtual string imprimirResumo() const = 0;
};

class EmpregadoMensal : public Empregado {
private:
    double salarioFixo;
    double bonusProd;

public:
    EmpregadoMensal(int c, string n, string id, double salario, double prod)
        : Empregado(c, n, id),
          salarioFixo(salario < 0 ? 0 : salario),
          bonusProd(prod < 0 ? 0 : (prod > 100 ? 100 : prod)) {}

    double valorReceber() const override {
        return salarioFixo * (1 + bonusProd / 100.0);
    }

    string imprimirResumo() const override {
        ostringstream os;
        os << fixed << setprecision(2);
        os << "[ASSALARIADO]\n";
        os << "Codigo: " << codigo << " | Nome: " << nomeCompleto << "\n";
        os << "Salario base: R$ " << salarioFixo << "\n";
        os << "Bonus produtividade: " << bonusProd << "%\n";
        os << "Total: R$ " << valorReceber() << "\n";
        return os.str();
    }
};

class EmpregadoHorista : public Empregado {
private:
    double precoHora;
    double cargaSemanal;
    double adicionalProd;

    static constexpr double LIMITE = 44.0;
    static constexpr double SEMANAS = 4.0;

public:
    EmpregadoHorista(int c, string n, string id, double vHora, double horas, double prod)
        : Empregado(c, n, id),
          precoHora(vHora < 0 ? 0 : vHora),
          cargaSemanal(horas < 0 ? 0 : horas),
          adicionalProd(prod < 0 ? 0 : (prod > 100 ? 100 : prod)) {}

    double valorReceber() const override {
        double horasNormais = min(cargaSemanal, LIMITE);
        double horasExtra = cargaSemanal > LIMITE ? cargaSemanal - LIMITE : 0;

        double semanal = horasNormais * precoHora +
                         horasExtra * precoHora * 1.5;

        double mensal = semanal * SEMANAS;
        return mensal * (1 + adicionalProd / 100.0);
    }

    string imprimirResumo() const override {
        ostringstream os;
        os << fixed << setprecision(2);
        os << "[HORISTA]\n";
        os << "Codigo: " << codigo << " | Nome: " << nomeCompleto << "\n";
        os << "Valor/hora: R$ " << precoHora << "\n";
        os << "Horas semanais: " << cargaSemanal << "\n";
        os << "Produtividade: " << adicionalProd << "%\n";
        os << "Total estimado: R$ " << valorReceber() << "\n";
        return os.str();
    }
};

class EmpregadoComissao : public Empregado {
private:
    double salarioBase;
    double taxaComissao;
    double faturamento;
    double limiteComissao;
    double bonusProd;

public:
    EmpregadoComissao(int c, string n, string id,
                      double base, double taxa, double vendas,
                      double teto, double prod)
        : Empregado(c, n, id),
          salarioBase(base < 0 ? 0 : base),
          taxaComissao(taxa < 0 ? 0 : (taxa > 100 ? 100 : taxa)),
          faturamento(vendas < 0 ? 0 : vendas),
          limiteComissao(teto < 0 ? 0 : teto),
          bonusProd(prod < 0 ? 0 : (prod > 100 ? 100 : prod)) {}

    double valorReceber() const override {
        double comissao = faturamento * (taxaComissao / 100.0);
        if (comissao > limiteComissao) comissao = limiteComissao;

        double subtotal = salarioBase + comissao;
        return subtotal * (1 + bonusProd / 100.0);
    }

    string imprimirResumo() const override {
        ostringstream os;
        os << fixed << setprecision(2);
        os << "[COMISSIONADO]\n";
        os << "Codigo: " << codigo << " | Nome: " << nomeCompleto << "\n";
        os << "Salario base: R$ " << salarioBase << "\n";
        os << "Vendas: R$ " << faturamento << "\n";
        os << "Comissao: " << taxaComissao << "% (teto R$ " << limiteComissao << ")\n";
        os << "Produtividade: " << bonusProd << "%\n";
        os << "Total: R$ " << valorReceber() << "\n";
        return os.str();
    }
};

void executarFolha(const vector<unique_ptr<Empregado>>& lista) {
    cout << "\nFOLHA DE PAGAMENTO\n";
    for (const auto& e : lista) {
        cout << e->imprimirResumo() << endl;
    }
}

int main() {
    vector<unique_ptr<Empregado>> funcionarios;

    funcionarios.emplace_back(
        make_unique<EmpregadoMensal>(1, "Ana Silva", "CPF 111.111.111-11", 3500, 5)
    );

    funcionarios.emplace_back(
        make_unique<EmpregadoHorista>(2, "Bruno Costa", "CPF 222.222.222-22", 25, 48, 0)
    );

    funcionarios.emplace_back(
        make_unique<EmpregadoComissao>(3, "Carla Souza", "CPF 333.333.333-33",
                                       1200, 10, 30000, 2500, 2)
    );

    executarFolha(funcionarios);

    double total = 0;
    for (const auto& f : funcionarios) {
        total += f->valorReceber();
    }

    cout << fixed << setprecision(2);
    cout << "TOTAL GERAL DA FOLHA: R$ " << total << endl;

    return 0;
}
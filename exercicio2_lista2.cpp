#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <sstream>
#include <iomanip>

using namespace std;

string minusculo(string texto) {
    transform(texto.begin(), texto.end(), texto.begin(),
              [](unsigned char c){ return tolower(c); });
    return texto;
}

class Conteudo {
protected:
    string nome;
    int anoLancamento;
    double tempo; // minutos

public:
    Conteudo(string n, int a, double t)
        : nome(n), anoLancamento(a), tempo(t) {}

    virtual ~Conteudo() = default;

    string getNome() const { return nome; }

    virtual void executar() {
        cout << "Iniciando conteudo: " << nome << endl;
        tocar();
    }

    virtual void tocar() = 0;
    virtual string detalhes() const = 0;
    virtual bool atendeFiltro(const string& chave) const = 0;
};

class Audio : public Conteudo {
private:
    string interprete;
    int qualidade;

public:
    Audio(string n, int a, double t, string i, int q)
        : Conteudo(n, a, t), interprete(i), qualidade(q) {}

    void tocar() override {
        cout << "Tocando musica: " << nome
             << " - " << interprete
             << " (" << tempo << " min)\n";
    }

    string detalhes() const override {
        ostringstream os;
        os << fixed << setprecision(2);
        os << "[MUSICA]\n";
        os << "Titulo: " << nome << "\n";
        os << "Artista: " << interprete << "\n";
        os << "Ano: " << anoLancamento << "\n";
        os << "Duracao: " << tempo << " min\n";
        os << "Bitrate: " << qualidade << " kbps\n";
        return os.str();
    }

    bool atendeFiltro(const string& chave) const override {
        string f = minusculo(chave);
        if (minusculo(nome).find(f) != string::npos) return true;
        if (minusculo(interprete).find(f) != string::npos) return true;
        return to_string(qualidade).find(f) != string::npos;
    }
};

class Filme : public Conteudo {
private:
    string tamanhoTela;
    string formato;

public:
    Filme(string n, int a, double t, string r, string f)
        : Conteudo(n, a, t), tamanhoTela(r), formato(f) {}

    void tocar() override {
        cout << " Reproduzindo video: " << nome
             << " (" << tamanhoTela << ")\n";
    }

    string detalhes() const override {
        ostringstream os;
        os << "[VIDEO]\n";
        os << "Titulo: " << nome << "\n";
        os << "Resolucao: " << tamanhoTela << "\n";
        os << "Codec: " << formato << "\n";
        os << "Ano: " << anoLancamento
           << " | Duracao: " << tempo << " min\n";
        return os.str();
    }

    bool atendeFiltro(const string& chave) const override {
        string f = minusculo(chave);
        return minusculo(nome).find(f) != string::npos ||
               minusculo(tamanhoTela).find(f) != string::npos ||
               minusculo(formato).find(f) != string::npos;
    }
};


class ProgramaPodcast : public Conteudo {
private:
    string apresentador;
    vector<string> participantes;

public:
    ProgramaPodcast(string n, int a, double t,
                     string ap, vector<string> p)
        : Conteudo(n, a, t),
          apresentador(ap),
          participantes(p) {}

    void tocar() override {
        cout << " Podcast: " << nome
             << " | Host: " << apresentador << endl;
    }

    string detalhes() const override {
        ostringstream os;
        os << "[PODCAST]\n";
        os << "Titulo: " << nome << "\n";
        os << "Apresentador: " << apresentador << "\n";
        os << "Convidados: ";
        for (size_t i = 0; i < participantes.size(); i++) {
            os << participantes[i];
            if (i + 1 < participantes.size()) os << ", ";
        }
        os << "\nAno: " << anoLancamento
           << " | Duracao: " << tempo << " min\n";
        return os.str();
    }

    bool atendeFiltro(const string& chave) const override {
        string f = minusculo(chave);
        if (minusculo(nome).find(f) != string::npos) return true;
        if (minusculo(apresentador).find(f) != string::npos) return true;

        for (const auto& p : participantes)
            if (minusculo(p).find(f) != string::npos)
                return true;

        return false;
    }
};


class BibliotecaMidia {
private:
    vector<unique_ptr<Conteudo>> acervo;

public:
    void inserir(unique_ptr<Conteudo> c) {
        acervo.push_back(move(c));
    }

    void mostrarTitulos() const {
        cout << "Conteudos disponiveis:\n";
        for (const auto& c : acervo)
            cout << " - " << c->getNome() << endl;
    }

    void executarPorNome(const string& nome) {
        for (const auto& c : acervo) {
            if (minusculo(c->getNome()) == minusculo(nome)) {
                c->executar();
                return;
            }
        }
        cout << "Conteudo nao encontrado.\n";
    }

    void pesquisar(const string& termo) const {
        cout << "\nBusca por: '" << termo << "'\n";
        for (const auto& c : acervo) {
            if (c->atendeFiltro(termo))
                cout << c->detalhes() << endl;
        }
    }

    void executarTudo() {
        for (const auto& c : acervo)
            c->executar();
    }
};


int main() {
    BibliotecaMidia sistema;

    sistema.inserir(make_unique<Audio>(
        "Dia de Sol", 2020, 3.5, "Banda Sol", 320));

    sistema.inserir(make_unique<Filme>(
        "Documentario Mar", 2018, 52, "1920x1080", "H.264"));

    sistema.inserir(make_unique<ProgramaPodcast>(
        "TechCast #12", 2024, 78, "Joao Pereira",
        vector<string>{"Ana", "Roberto"}));

    sistema.inserir(make_unique<Audio>(
        "Noite Fria", 2019, 4.2, "Cantora Lua", 256));

    sistema.inserir(make_unique<Filme>(
        "Curta Animado", 2021, 12, "1280x720", "VP9"));

    sistema.mostrarTitulos();
    cout << endl;

    sistema.executarPorNome("Noite Fria");
    sistema.pesquisar("joao");
    sistema.pesquisar("1920x1080");

    cout << "\nExecutando todos:\n";
    sistema.executarTudo();

    return 0;
}

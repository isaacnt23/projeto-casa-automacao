#include <iostream>
#include <string>
#include <vector>

using namespace std;

class AtuadorLinha {
private:
    string tag;
    string area;

protected:
    double limitarPercentual(double percentual) const {
        if (percentual < 0.0) return 0.0;
        if (percentual > 100.0) return 100.0;
        return percentual;
    }

public:
    AtuadorLinha(string novaTag, string novaArea)
        : tag(novaTag), area(novaArea) {}

    virtual ~AtuadorLinha() = default;

    string getTag() const { return tag; }
    string getArea() const { return area; }

    virtual void aplicarReferenciaPercentual(double percentual) = 0;
    virtual void exibirResumo() const = 0;
};

// ================= MOTOR =================
class MotorEsteira : public AtuadorLinha {
private:
    double frequenciaHz;

public:
    // Construtor
    MotorEsteira(string tag, string area)
        : AtuadorLinha(tag, area), frequenciaHz(0.0) {}

    // Converte 0–100% para 0–60 Hz
    void aplicarReferenciaPercentual(double percentual) override {
        percentual = limitarPercentual(percentual);
        frequenciaHz = (percentual / 100.0) * 60.0;
    }

    void exibirResumo() const override {
        cout << "Motor | Tag: " << getTag()
             << " | Area: " << getArea()
             << " | Frequencia: " << frequenciaHz << " Hz" << endl;
    }
};

// ================= VALVULA =================
class ValvulaDosagem : public AtuadorLinha {
private:
    double aberturaPercentual;

public:
    // Construtor
    ValvulaDosagem(string tag, string area)
        : AtuadorLinha(tag, area), aberturaPercentual(0.0) {}

    void aplicarReferenciaPercentual(double percentual) override {
        aberturaPercentual = limitarPercentual(percentual);
    }

    void exibirResumo() const override {
        cout << "Valvula | Tag: " << getTag()
             << " | Area: " << getArea()
             << " | Abertura: " << aberturaPercentual << " %" << endl;
    }
};

int main() {
    // Criando objetos
    MotorEsteira motor("M1", "Envase");
    ValvulaDosagem valvula("V1", "Envase");

    // Vetor polimórfico
    vector<AtuadorLinha*> atuadores;
    atuadores.push_back(&motor);
    atuadores.push_back(&valvula);

    // Aplicando mesma referência
    for (auto a : atuadores) {
        a->aplicarReferenciaPercentual(50);
    }

    // Exibindo resultados
    for (auto a : atuadores) {
        a->exibirResumo();
    }

    return 0;
}
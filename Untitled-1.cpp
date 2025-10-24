#include <iostream>
#include <string>
using namespace std;

// Classe Cliente
class Cliente {
private:
    string nome;
    string cpf;

public:
    // Construtor que inicializa o nome e o CPF
    Cliente(string nome, string cpf) {
        this->nome = nome;
        this->cpf = cpf;
    }

    // Métodos getters (acesso aos atributos privados)
    string getNome() const {
        return nome;
    }

    string getCPF() const {
        return cpf;
    }
};

// Classe ContaBancaria
class ContaBancaria {
private:
    int numero;
    double saldo;
    Cliente titular; // composiç?o (objeto Cliente dentro da conta)

public:
    // Construtor com saldo opcional (padr?o 0)
    ContaBancaria(int numero, Cliente titular, double saldo = 0.0)
        : numero(numero), titular(titular), saldo(saldo) {}

    // Método para depositar um valor
    void depositar(double valor) {
        if (valor > 0) {
            saldo += valor;
            cout << "Depósito de R$" << valor << " realizado com sucesso na conta " << numero << ".\n";
        } else {
            cout << "Valor de depósito inválido.\n";
        }
    }

    // Método para sacar um valor (com verificaç?o de saldo)
    void sacar(double valor) {
        if (valor <= 0) {
            cout << "Valor de saque inválido.\n";
        } else if (valor > saldo) {
            cout << "Saldo insuficiente para saque na conta " << numero << ".\n";
        } else {
            saldo -= valor;
            cout << "Saque de R$" << valor << " realizado com sucesso na conta " << numero << ".\n";
        }
    }

    // Método para transferir valor para uma conta destino
    void transferir(double valor, ContaBancaria &destino) {
        if (valor <= 0) {
            cout << "Valor de transferência inválido.\n";
        } else if (valor > saldo) {
            cout << "Saldo insuficiente para transferir da conta " << numero << ".\n";
        } else {
            saldo -= valor;
            destino.depositar(valor);
            cout << "Transferência de R$" << valor << " da conta " << numero
                 << " para conta " << destino.numero << " concluída.\n";
        }
    }

    // Sobrecarga: método para transferir valor dividido entre duas contas destino
    void transferir(double valor, ContaBancaria &destino1, ContaBancaria &destino2) {
        double metade = valor / 2.0;
        if (valor <= 0) {
            cout << "Valor de transferência inválido.\n";
        } else if (valor > saldo) {
            cout << "Saldo insuficiente para transferir da conta " << numero << ".\n";
        } else {
            saldo -= valor;
            destino1.depositar(metade);
            destino2.depositar(metade);
            cout << "Transferência de R$" << valor << " dividida entre as contas "
                 << destino1.numero << " e " << destino2.numero << " concluída.\n";
        }
    }

    // Exibe o saldo atual da conta
    void exibirSaldo() const {
        cout << "Conta " << numero << " - Titular: " << titular.getNome()
             << " - Saldo atual: R$" << saldo << endl;
    }

    // Exibe as informaç?es completas da conta
    void exibirInformacoes() const {
        cout << "\n";
        cout << "Número da conta: " << numero << endl;
        cout << "Titular: " << titular.getNome() << endl;
        cout << "CPF: " << titular.getCPF() << endl;
        cout << "Saldo: R$" << saldo << endl;
        cout << "\n";
    }
};

// Funç?o principal
int main() {
    // Criaç?o dos clientes
    Cliente cliente1("Ana", "111.111.111-11");
    Cliente cliente2("Bruno", "222.222.222-22");
    Cliente cliente3("Carla", "333.333.333-33");

    // Criaç?o das contas bancárias com saldos iniciais
    ContaBancaria conta1(1001, cliente1, 1000.0);
    ContaBancaria conta2(1002, cliente2);
    ContaBancaria conta3(1003, cliente3);

    // Exibe o saldo inicial da conta de Ana
    conta1.exibirSaldo();

    // Ana transfere R$200 para Bruno
    conta1.transferir(200.0, conta2);

    // Ana transfere R$300 divididos entre Bruno e Carla
    conta1.transferir(300.0, conta2, conta3);

    // Exibiç?o dos saldos finais
    cout << endl;
    conta1.exibirInformacoes();
    conta2.exibirInformacoes();
    conta3.exibirInformacoes();

    return 0;
}

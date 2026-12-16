#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

class IOperacoesCarrinho {
public:
    virtual ~IOperacoesCarrinho() = default;

    virtual bool adicionarItem(const std::string& nome, double preco, int qtd) = 0;
    virtual bool removerItem(const std::string& nome) = 0;
    virtual double consultarTotal() = 0;
    virtual void exibirCarrinho() const = 0;
};

class IDesconto {
public:
    virtual ~IDesconto() = default;

    virtual void aplicarDesconto() = 0;
};

class Carrinho : public IOperacoesCarrinho {
private:
    std::string codigo;
    std::string cliente;
    double total;
    std::vector<std::string> itens;
    std::vector<std::string> historico;

protected:
    void setTotal(double novoTotal) {
        total = (novoTotal < 0.0) ? 0.0 : novoTotal;
    }

    double getTotalRaw() const {
        return total;
    }

    std::vector<std::string>& getItensRef() {
        return itens;
    }

    const std::vector<std::string>& getItensRef() const {
        return itens;
    }

    void registrarHistorico(const std::string& evento) {
        historico.push_back(evento);
    }

    static std::string formatarMoeda(double valor) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2) << valor;
        return "R$ " + oss.str();
    }

    static std::string serializarItem(const std::string& nome, double preco, int qtd) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2);
        oss << nome << " | Qtd: " << qtd << " | Unit: " << preco
            << " | Subtotal: " << (preco * qtd);
        return oss.str();
    }

    static bool parsearItem(const std::string& entrada, std::string& nomeOut, double& subtotalOut) {
        std::size_t sep1 = entrada.find(" | ");
        if (sep1 == std::string::npos) {
            return false;
        }
        nomeOut = entrada.substr(0, sep1);

        std::string chaveSub = "Subtotal: ";
        std::size_t posSub = entrada.find(chaveSub);
        if (posSub == std::string::npos) {
            return false;
        }

        try {
            subtotalOut = std::stod(entrada.substr(posSub + chaveSub.size()));
            return true;
        } catch (...) {
            return false;
        }
    }

    void imprimirCabecalhoBase(const std::string& tipo) const {
        std::cout << "\n--- " << tipo << " [" << codigo << "] | Cliente: " << cliente << " ---\n";
        if (itens.empty()) {
            std::cout << "  (Carrinho vazio)\n";
        } else {
            for (std::size_t i = 0; i < itens.size(); ++i) {
                std::cout << "  " << (i + 1) << ". " << itens[i] << "\n";
            }
        }
        std::cout << "  Total atual: " << formatarMoeda(total) << "\n";
    }

public:
    Carrinho(const std::string& codigo, const std::string& cliente)
        : codigo(codigo), cliente(cliente), total(0.0) {
        registrarHistorico("Carrinho criado (Codigo: " + codigo + ", Cliente: " + cliente + ")");
    }

    std::string getCodigo() const { return codigo; }
    std::string getCliente() const { return cliente; }
    const std::vector<std::string>& getHistorico() const { return historico; }

    bool adicionarItem(const std::string& nome, double preco, int qtd) override = 0;

    bool removerItem(const std::string& nome) override {
        if (nome.empty()) {
            registrarHistorico("Falha ao remover item: nome vazio.");
            return false;
        }

        for (auto it = itens.begin(); it != itens.end(); ++it) {
            std::string nomeItem;
            double subtotalItem = 0.0;
            if (parsearItem(*it, nomeItem, subtotalItem) && nomeItem == nome) {
                itens.erase(it);
                setTotal(total - subtotalItem);
                registrarHistorico("Removido item '" + nome + "' (-" + formatarMoeda(subtotalItem) +
                                   "). Novo total: " + formatarMoeda(total));
                return true;
            }
        }

        registrarHistorico("Falha ao remover item '" + nome + "': nao encontrado.");
        return false;
    }

    double consultarTotal() override {
        registrarHistorico("Consulta de total realizada: " + formatarMoeda(total));
        return total;
    }

    void exibirHistorico() const {
        std::cout << "\n=== Historico do Carrinho [" << codigo << "] (" << cliente << ") ===\n";
        if (historico.empty()) {
            std::cout << "  Nenhuma transacao registrada.\n";
            return;
        }
        for (std::size_t i = 0; i < historico.size(); ++i) {
            std::cout << "  [" << (i + 1) << "] " << historico[i] << "\n";
        }
    }
};

class CarrinhoComum : public Carrinho {
private:
    int limiteItens;

public:
    CarrinhoComum(const std::string& codigo, const std::string& cliente, int limiteItens = 10)
        : Carrinho(codigo, cliente), limiteItens(limiteItens > 0 ? limiteItens : 1) {
        registrarHistorico("Tipo: Carrinho Comum | Limite de itens: " + std::to_string(this->limiteItens));
    }

    int getLimiteItens() const { return limiteItens; }

    bool adicionarItem(const std::string& nome, double preco, int qtd) override {
        if (nome.empty() || preco <= 0.0 || qtd <= 0) {
            registrarHistorico("Falha ao adicionar item no Carrinho Comum: dados invalidos.");
            return false;
        }

        if (static_cast<int>(getItensRef().size()) + 1 > limiteItens) {
            registrarHistorico("Falha ao adicionar '" + nome + "': limite de " +
                               std::to_string(limiteItens) + " item(ns) atingido.");
            return false;
        }

        getItensRef().push_back(serializarItem(nome, preco, qtd));
        setTotal(getTotalRaw() + (preco * qtd));
        registrarHistorico("Adicionado '" + nome + "' (x" + std::to_string(qtd) + ") no Carrinho Comum. Total: " +
                           formatarMoeda(getTotalRaw()));
        return true;
    }

    void exibirCarrinho() const override {
        imprimirCabecalhoBase("Carrinho Comum");
        std::cout << "  Limite de itens: " << getItensRef().size() << "/" << limiteItens
                  << " | Desconto: Nao aplicavel\n";
    }
};

class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto;

public:
    CarrinhoPremium(const std::string& codigo, const std::string& cliente, double taxaDesconto = 0.10)
        : Carrinho(codigo, cliente),
          taxaDesconto((taxaDesconto > 0.0 && taxaDesconto < 1.0) ? taxaDesconto : 0.10) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << (this->taxaDesconto * 100.0) << "%";
        registrarHistorico("Tipo: Carrinho Premium | Taxa de desconto: " + oss.str());
    }

    double getTaxaDesconto() const { return taxaDesconto; }

    bool adicionarItem(const std::string& nome, double preco, int qtd) override {
        if (nome.empty() || preco <= 0.0 || qtd <= 0) {
            registrarHistorico("Falha ao adicionar item no Carrinho Premium: dados invalidos.");
            return false;
        }

        getItensRef().push_back(serializarItem(nome, preco, qtd));
        setTotal(getTotalRaw() + (preco * qtd));
        registrarHistorico("Adicionado '" + nome + "' (x" + std::to_string(qtd) + ") no Carrinho Premium. Total: " +
                           formatarMoeda(getTotalRaw()));
        return true;
    }

    void aplicarDesconto() override {
        double atual = getTotalRaw();
        if (atual <= 0.0) {
            registrarHistorico("Tentativa de aplicar desconto ignorada: total zerado.");
            std::cout << "Total atual e R$ 0.00; nenhum desconto aplicado.\n";
            return;
        }

        double valorDesconto = atual * taxaDesconto;
        setTotal(atual - valorDesconto);
        registrarHistorico("Desconto aplicado (-" + formatarMoeda(valorDesconto) +
                           "). Novo total: " + formatarMoeda(getTotalRaw()));
        std::cout << "Desconto de " << formatarMoeda(valorDesconto)
                  << " aplicado! Novo total: " << formatarMoeda(getTotalRaw()) << "\n";
    }

    void exibirCarrinho() const override {
        imprimirCabecalhoBase("Carrinho Premium");
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << (taxaDesconto * 100.0) << "%";
        std::cout << "  Limite de itens: Ilimitado | Taxa de desconto: " << oss.str() << "\n";
    }
};

void limparBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int lerInteiro(const std::string& prompt) {
    int valor;
    while (true) {
        std::cout << prompt;
        if (std::cin >> valor) {
            limparBuffer();
            return valor;
        }
        std::cout << "Entrada invalida. Digite um numero inteiro.\n";
        limparBuffer();
    }
}

double lerDouble(const std::string& prompt) {
    double valor;
    while (true) {
        std::cout << prompt;
        if (std::cin >> valor) {
            limparBuffer();
            return valor;
        }
        std::cout << "Entrada invalida. Digite um valor numerico.\n";
        limparBuffer();
    }
}

std::string lerLinha(const std::string& prompt) {
    std::string linha;
    std::cout << prompt;
    std::getline(std::cin, linha);
    return linha;
}

int selecionarCarrinho(const std::vector<std::unique_ptr<Carrinho>>& carrinhos) {
    if (carrinhos.empty()) {
        std::cout << "Nenhum carrinho cadastrado ainda.\n";
        return -1;
    }

    std::cout << "\nCarrinhos disponiveis:\n";
    for (std::size_t i = 0; i < carrinhos.size(); ++i) {
        std::string tipo = dynamic_cast<IDesconto*>(carrinhos[i].get()) ? "Premium" : "Comum";
        std::cout << "  [" << i << "] Codigo: " << carrinhos[i]->getCodigo()
                  << " | Cliente: " << carrinhos[i]->getCliente()
                  << " (" << tipo << ")\n";
    }

    int idx = lerInteiro("Escolha o indice do carrinho: ");
    if (idx < 0 || idx >= static_cast<int>(carrinhos.size())) {
        std::cout << "Indice invalido.\n";
        return -1;
    }
    return idx;
}

int main() {
    std::vector<std::unique_ptr<Carrinho>> carrinhos;
    int opcao = -1;

    do {
        std::cout << "\n================ LOJA VIRTUAL - CARRINHO DE COMPRAS ================\n";
        std::cout << "1. Cadastrar Carrinho Comum\n";
        std::cout << "2. Cadastrar Carrinho Premium\n";
        std::cout << "3. Adicionar produto a um carrinho\n";
        std::cout << "4. Remover produto de um carrinho\n";
        std::cout << "5. Consultar total de um carrinho\n";
        std::cout << "6. Aplicar desconto (Carrinho Premium)\n";
        std::cout << "7. Exibir carrinho\n";
        std::cout << "8. Exibir historico de transacoes de um carrinho\n";
        std::cout << "0. Sair\n";
        opcao = lerInteiro("Opcao: ");

        switch (opcao) {
            case 1: {
                std::string codigo = lerLinha("Codigo do carrinho: ");
                std::string cliente = lerLinha("Nome do cliente: ");
                int limite = lerInteiro("Limite maximo de itens: ");
                carrinhos.push_back(std::make_unique<CarrinhoComum>(codigo, cliente, limite));
                std::cout << "Carrinho Comum cadastrado com sucesso!\n";
                break;
            }
            case 2: {
                std::string codigo = lerLinha("Codigo do carrinho: ");
                std::string cliente = lerLinha("Nome do cliente: ");
                double pct = lerDouble("Percentual de desconto (ex.: 15 para 15%): ");
                carrinhos.push_back(std::make_unique<CarrinhoPremium>(codigo, cliente, pct / 100.0));
                std::cout << "Carrinho Premium cadastrado com sucesso!\n";
                break;
            }
            case 3: {
                int idx = selecionarCarrinho(carrinhos);
                if (idx != -1) {
                    IOperacoesCarrinho* op = carrinhos[idx].get();
                    std::string nome = lerLinha("Nome do produto: ");
                    double preco = lerDouble("Preco unitario: ");
                    int qtd = lerInteiro("Quantidade: ");
                    if (op->adicionarItem(nome, preco, qtd)) {
                        std::cout << "Item adicionado com sucesso!\n";
                    } else {
                        std::cout << "Nao foi possivel adicionar o item (verifique limite ou dados).\n";
                    }
                }
                break;
            }
            case 4: {
                int idx = selecionarCarrinho(carrinhos);
                if (idx != -1) {
                    IOperacoesCarrinho* op = carrinhos[idx].get();
                    std::string nome = lerLinha("Nome do produto a remover: ");
                    if (op->removerItem(nome)) {
                        std::cout << "Item removido com sucesso!\n";
                    } else {
                        std::cout << "Item nao encontrado no carrinho.\n";
                    }
                }
                break;
            }
            case 5: {
                int idx = selecionarCarrinho(carrinhos);
                if (idx != -1) {
                    IOperacoesCarrinho* op = carrinhos[idx].get();
                    double total = op->consultarTotal();
                    std::cout << "Total do carrinho: R$ " << std::fixed << std::setprecision(2)
                              << total << "\n";
                }
                break;
            }
            case 6: {
                int idx = selecionarCarrinho(carrinhos);
                if (idx != -1) {
                    if (auto* desc = dynamic_cast<IDesconto*>(carrinhos[idx].get())) {
                        desc->aplicarDesconto();
                    } else {
                        carrinhos[idx]->consultarTotal();
                        std::cout << "Operacao negada: este carrinho nao possui desconto (apenas Carrinho Premium).\n";
                    }
                }
                break;
            }
            case 7: {
                int idx = selecionarCarrinho(carrinhos);
                if (idx != -1) {
                    const IOperacoesCarrinho* op = carrinhos[idx].get();
                    op->exibirCarrinho();
                }
                break;
            }
            case 8: {
                int idx = selecionarCarrinho(carrinhos);
                if (idx != -1) {
                    carrinhos[idx]->exibirHistorico();
                }
                break;
            }
            case 0:
                std::cout << "Encerrando o sistema...\n";
                break;
            default:
                std::cout << "Opcao invalida.\n";
                break;
        }
    } while (opcao != 0);

    return 0;
}
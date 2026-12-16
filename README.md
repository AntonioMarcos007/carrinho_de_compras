# 🛒 Sistema de Carrinho de Compras (C++17 · POO e Interfaces)

Projeto acadêmico em **C++17** que modela um sistema de carrinho de compras para uma loja virtual utilizando **Programação Orientada a Objetos (POO)**, **herança**, **interfaces** (classes com métodos puramente virtuais) e **polimorfismo**, com menu interativo e registro completo do histórico de transações.

---

## 📐 Arquitetura e Modelo UML

O sistema segue o modelo orientado a objetos com separação entre contratos (interfaces), estado/comportamento base (classe abstrata) e especializações (classes concretas):

* **Interfaces (Contratos)**
  * `IOperacoesCarrinho`: define `adicionarItem(nome, preco, qtd)`, `removerItem(nome)`, `consultarTotal()` e `exibirCarrinho()`.
  * `IDesconto`: define `aplicarDesconto()`.
* **Classe Abstrata (`Carrinho`)**
  * Realiza `IOperacoesCarrinho` e concentra os atributos (`codigo`, `cliente`, `total`, `itens`, `historico`) e a lógica comum de remoção de itens, consulta de total e registro de transações.
* **Classes Concretas**
  * `CarrinhoComum`: herda de `Carrinho`, respeita um `limiteItens` ao adicionar produtos e não aplica desconto.
  * `CarrinhoPremium`: herda de `Carrinho` e realiza `IDesconto`, permitindo adicionar itens sem o limite do carrinho comum e aplicando `taxaDesconto` sobre o total.

---

## ✨ Funcionalidades

* Cadastro de **Carrinho Comum** (com código, cliente e limite máximo de itens) e **Carrinho Premium** (com código, cliente e percentual de desconto).
* Adição e remoção de produtos com atualização automática do valor total.
* Consulta do total atual do carrinho.
* Aplicação de desconto exclusiva para carrinhos que implementam `IDesconto` (verificada em tempo de execução via `dynamic_cast`).
* Exibição detalhada do carrinho e do **histórico de transações** (incluindo tentativas inválidas, como limite atingido ou item não encontrado).
* Menu interativo no terminal com tratamento básico de entradas inválidas.

---

## 🛠️ Como Compilar e Executar

### Pré-requisitos
* Compilador compatível com **C++17** (ex.: `g++` via MinGW/MSYS2 no Windows ou GCC no Linux/macOS) e, opcionalmente, `make`.

### Compilando diretamente com `g++`
```bash
g++ -std=c++17 -Wall -Wextra carrinho.cpp -o carrinho
./carrinho
```

### Usando o `Makefile`
```bash
make run
```
Para limpar os arquivos compilados:
```bash
make clean
```

---

## 🧪 Exemplo de Teste Rápido

Você pode testar o fluxo completo (criação de carrinhos, limite do comum, remoção, desconto no premium, consulta de total e histórico) redirecionando um arquivo de entrada:

```bash
./carrinho < teste.txt
```

---

## 📂 Estrutura do Projeto

```text
.
├── carrinho.cpp   # Interfaces, classes Carrinho, CarrinhoComum, CarrinhoPremium e menu
├── Makefile       # Automação de compilação e execução
└── README.md      # Documentação do projeto
```

---

## 👨‍💻 Autor

Desenvolvido por **Antonio Marcos Matos de Almeida** como atividade prática de Programação Orientada a Objetos em C++.
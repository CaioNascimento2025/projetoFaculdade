
#include "sistema.h"
#include <limits>
#include <cmath>

void entradaEstoque()
{
    int codigoBusca;
    int quantidadeEntrada;
    bool encontrado = false;
    int posicao = -1;

    codigoBusca = validarInteiro(
        exibirMenu,
        "Código do Produto: "
    );

    // Localizar produto
    for (int i = 0; i < totalProdutos; i++)
    {
        if (codigoBusca == codigo[i])
        {
            posicao = i;
            encontrado = true;
            break;
        }
    }

    if (posicao == -1)
    {
        cout << "Produto nao encontrado!" << endl;
        return;
    }

    if (encontrado && posicao >= 0)
    {
        quantidadeEntrada = validarInteiro(
            exibirMenu,
            "Quantidade recebida: "
        );

        if (quantidadeEntrada <= 0)
        {
            cout << "==================================" << endl;
            cout << "Quantidade invalida!" << endl;
            cout << "==================================" << endl;
            return;
        }

        // Verificar estouro antes de atualizar o estoque
        if (quantidadeEntrada >
            numeric_limits<int>::max() - quantidade[posicao])
        {
            cout << "==========================================" << endl;
            cout << "ERRO: Limite maximo de estoque ultrapassado!" << endl;
            cout << "==========================================" << endl;
            return;
        }

        quantidade[posicao] += quantidadeEntrada;

        cout << "==============================" << endl;
        cout << "Estoque atualizado!" << endl;
        cout << "==============================" << endl;
    }
}


void realizarVenda()
{
    int codigoBusca;
    int quantidadeVenda;
    int posicao = -1;

    string texto1 = "\n===== REGISTRAR VENDA =====\n";
    string texto2 = "Código do Produto";

    codigoBusca = validarInteiro(
        exibirMenu,
        texto1 + texto2
    );

    // Localizar produto
    for (int i = 0; i < totalProdutos; i++)
    {
        if (codigoBusca == codigo[i])
        {
            posicao = i;
            break;
        }
    }

    if (posicao == -1)
    {
        cout << "=========================================" << endl;
        cout << "Produto nao encontrado!" << endl;
        cout << "=========================================" << endl;
        return;
    }

    cout << "Produto: " << nome[posicao] << endl;
    cout << "Preco unitario: R$ "
         << fixed << setprecision(2) << preco[posicao] << endl;

    cout << "Estoque atual: "
         << quantidade[posicao] << endl;

    quantidadeVenda = validarInteiro(
        exibirMenu,
        "Quantidade Vendida"
    );

    // Validar quantidade
    if (quantidadeVenda <= 0)
    {
        cout << "======================================" << endl;
        cout << "Quantidade invalida!" << endl;
        cout << "======================================" << endl;
        return;
    }

    // Verificar estoque disponível
    if (quantidadeVenda <= quantidade[posicao])
    {
        // Verificar possível estouro no cálculo financeiro
        if (preco[posicao] >
            numeric_limits<double>::max() / quantidadeVenda)
        {
            cout << "Erro: valor da venda ultrapassa o limite permitido!" << endl;
            return;
        }

        double total = preco[posicao] * quantidadeVenda;

        if (!isfinite(total))
        {
            cout << "Erro: valor da venda invalido!" << endl;
            return;
        }

        // Atualizar estoque
        quantidade[posicao] -= quantidadeVenda;

        cout << endl << "===== VENDA REALIZADA =====" << endl;
        cout << "Produto: " << nome[posicao] << endl;
        cout << "Quantidade: " << quantidadeVenda << endl;

        cout << "Valor unitario: R$ "
             << fixed << setprecision(2)
             << preco[posicao] << endl;

        cout << "Total: R$ "
             << fixed << setprecision(2)
             << total << endl;

        cout << "Estoque restante: "
             << quantidade[posicao] << endl;
    }
    else
    {
        cout << "=========================================" << endl;
        cout << endl << "Venda nao realizada!" << endl;
        cout << "Quantidade insuficiente em estoque." << endl;
        cout << "==========================================" << endl;
    }
}

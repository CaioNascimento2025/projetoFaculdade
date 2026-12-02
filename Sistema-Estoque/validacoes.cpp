
#include "sistema.h"
#include <limits>
#include <charconv>
#include <string>
#include <cmath>
#include <stdexcept>

int validarInteiro(void (*funcao)(), string mensagem)
{
    int numero;
    string entrada;

    while (true)
    {
        if (mensagem == " ")
        {
            cout << endl;
            funcao();
        }
        else
        {
            cout << endl << mensagem << endl;
        }

        cout << "\nEscolha uma opcao: ";

        if (!getline(cin, entrada))
        {
            cin.clear();
            continue;
        }

        // Converter e verificar os limites do int
        auto resultado = from_chars(
            entrada.data(),
            entrada.data() + entrada.size(),
            numero
        );

        if (resultado.ec != errc{} ||
            resultado.ptr != entrada.data() + entrada.size())
        {
            cout << "===============================================" << endl;
            cout << "Numero invalido ou acima do limite permitido!" << endl;
            cout << "===============================================" << endl;
            continue;
        }

        if (numero < 0)
        {
            cout << "===============================================" << endl;
            cout << "Numero invalido!" << endl;
            cout << "===============================================" << endl;
            continue;
        }

        return numero;
    }
}


double validarDouble(void (*funcao)(), string mensagem)
{
    double numero;
    string entrada;

    while (true)
    {
        if (mensagem == " ")
        {
            cout << endl;
            funcao();
        }
        else
        {
            cout << endl << mensagem << endl;
        }

        cout << "Digite um valor decimal: ";

        if (!getline(cin, entrada))
        {
            cin.clear();
            continue;
        }

        try
        {
            size_t posicao;

            numero = stod(entrada, &posicao);

            // Verificar caracteres após o número
            if (posicao != entrada.size())
            {
                throw invalid_argument("Entrada invalida");
            }

            // Impedir infinito e NaN
            if (!isfinite(numero))
            {
                throw out_of_range("Valor fora do limite");
            }
        }
        catch (const exception&)
        {
            cout << "==============================================" << endl;
            cout << "Numero invalido ou fora do limite permitido!" << endl;
            cout << "==============================================" << endl;
            continue;
        }

        if (numero <= 0)
        {
            cout << "==============================================" << endl;
            cout << "O valor deve ser maior que zero!" << endl;
            cout << "==============================================" << endl;
            continue;
        }

        return numero;
    }
}

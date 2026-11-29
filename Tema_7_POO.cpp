
#include <iostream>
#include <string>

using namespace std;

class Celula
{
private:
    int nrPrizonieri = 0;

public:
    Celula()
    {
    }

    Celula(int nrPrizonieri)
    {
        this->nrPrizonieri = nrPrizonieri;
    }

    int getNrPrizonieri()
    {
        return this->nrPrizonieri;
    }
};

class Inchisoare
{
private:
    
    Celula* celule;
    int nrCelule;
    string denumire;

public:
    Inchisoare(int nrC, string den,
        int* nrPrizonieri)
    {
        this->nrCelule = nrC;
        this->denumire = den;

        this->celule = new Celula[nrC];

        for (int i = 0; i < nrC; i++)
        {
            this->celule[i] = Celula(nrPrizonieri[i]);
        }
    }

    Celula& operator[](int index)
    {
        if (index >= 0 && index < this->nrCelule)
        {
            return this->celule[index];
        }
        else
        {
            throw "Index-ul este in afara intervalului!";
        }
    }

    string getDenumire()
    {
        return this->denumire;
    }

    
    Inchisoare(const Inchisoare& i)
    {
        this->nrCelule = i.nrCelule;
        this->denumire = i.denumire;

        if (i.celule != nullptr)
        {
            this->celule = new Celula[i.nrCelule];

            for (int j = 0; j < i.nrCelule; j++)
            {
                this->celule[j] = i.celule[j];
            }
        }
        else
        {
            this->celule = nullptr;
        }
    }

    
    ~Inchisoare()
    {
        if (this->celule != nullptr)
        {
            delete[] this->celule;
        }
    }
};

int main()
{
    int* nrPrizonieri = new int[3] { 4, 6, 8 };

    Inchisoare i1(3, "Sediul Central", nrPrizonieri);

    cout << endl << "Numarul de prizonieri din prima celula a "
        << i1.getDenumire() << " este "
        << i1[0].getNrPrizonieri() << ".";

    delete[] nrPrizonieri;

    Inchisoare i2 = i1;

    cout << endl << "Numarul de prizonieri din a doua celula a "
        << i2.getDenumire() << " este "
        << i2[1].getNrPrizonieri() << ".";

    return 0;
}

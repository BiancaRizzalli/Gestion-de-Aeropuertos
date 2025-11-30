#ifndef AEROPUERTO_H
#define AEROPUERTO_H
#include <string.h>

using namespace std;

class aeropuerto
{
    public:
        aeropuerto();
        virtual ~aeropuerto(){};
        aeropuerto(string nombre, string pais, string ciudad);
        string getnombre() const;
        string getpais() const;
        string getciudad() const;

    protected:

    private:
        string nombre;
        string pais;
        string ciudad;
};

aeropuerto::aeropuerto()
{
    //ctor
}

aeropuerto::aeropuerto(string nombre, string pais, string ciudad)
{
    this->nombre=nombre;
    this->pais=pais;
    this->ciudad=ciudad;

}

string aeropuerto::getnombre() const
{
    return(nombre);
}

string aeropuerto::getpais() const
{
    return(pais);
}

string aeropuerto::getciudad() const
{
    return(ciudad);
}

#endif // AEROPUERTO_H

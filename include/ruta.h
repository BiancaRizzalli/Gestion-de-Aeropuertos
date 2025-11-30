#ifndef RUTA_H
#define RUTA_H
#include <cassert>
#include <string>

class ruta
{
    public:
        ruta();
        ruta(bool cabotaje,double distancia,map<string,int> aerolineas);
        virtual ~ruta();
        bool getcabotaje() const;
        double getdistancia() const;
        bool existeaerolinea(string aerolinea) const;
        int getasientos(string aerolinea) const;
        map<string,int> getaerolineas() const;

    private:
        bool cabotaje;
        double distancia;
        map<string,int> aerolineas;
};
ruta::ruta()
{
    //ctor
}

ruta::ruta(bool cabotaje,double distancia,map<string,int> aerolineas)
{
    this->cabotaje=cabotaje;
    this->distancia=distancia;
    this->aerolineas=aerolineas;
}

ruta::~ruta()
{
    //DESTRUCTOR
}

bool ruta::getcabotaje() const
{
    return cabotaje;
}

double ruta::getdistancia() const
{
    return distancia;
}

bool ruta::existeaerolinea(string aerolinea) const
{
    map<string,int>::const_iterator it=aerolineas.find(aerolinea);
    if(it!=aerolineas.end())
        return true;
    return false;
}

int ruta::getasientos(string aerolinea) const
{
    assert(existeaerolinea(aerolinea));
    return aerolineas.at(aerolinea);
}

map<string,int> ruta::getaerolineas() const
{
    return aerolineas;
}

#endif // RUTA_H

#ifndef RESERVA_H
#define RESERVA_H


class Reserva
{
    public:
        Reserva();
        Reserva(string origen, string destino, string aerolinea, int asientosreservados);
        string getOrigen() const;
        string getDestino() const;
        string getAerolinea() const;
        int getasientos() const;
        virtual ~Reserva();
        bool mismareserva(string origen, string destino, string aerolinea);
        bool operator == (const Reserva &otraReserva);
        bool operator < (const Reserva &otraReverva) const;

    private:
        string origen;
        string destino;
        string aerolinea;
        int asientosreservados;
};

Reserva::Reserva()
{
    //ctor
}

Reserva::Reserva(string origen, string destino, string aerolinea, int asientosreservados)
{
    this->origen=origen;
    this->destino=destino;
    this->aerolinea=aerolinea;
    this->asientosreservados=asientosreservados;
}

Reserva::~Reserva()
{
    //dtor
}

string Reserva::getOrigen() const
{
    return origen;
}

string Reserva::getDestino() const
{
    return destino;
}

string Reserva::getAerolinea() const
{
    return aerolinea;
}

int Reserva::getasientos() const
{
    return this->asientosreservados;
}

bool Reserva::operator < (const Reserva &otraReverva) const
{
    if(origen==otraReverva.origen)
        if(destino==otraReverva.destino)
            if(aerolinea<otraReverva.aerolinea)
                return true;
            else
                return false;
        else
            if(destino<otraReverva.destino)
                return true;
            else
                return false;
    else
        if(origen<otraReverva.origen)
            return true;
        else
            return false;
}
bool Reserva::operator == (const Reserva &otraReserva)
//Este operador solo compara origen,destino y aerolinea. No los asientos.
{
    if(origen==otraReserva.origen && destino==otraReserva.destino && aerolinea==otraReserva.aerolinea)
        return true;
    return false;
}

#endif // RESERVA_H

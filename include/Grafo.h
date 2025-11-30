#ifndef GRAFO_H_
#define GRAFO_H_

#include <iostream>
#include <list>
#include <map>
#include <cassert>

using namespace std;

template <typename C>
class Grafo
{
    public:
        Grafo();
        Grafo(const Grafo & otroGrafo);
        ~Grafo();
        Grafo & operator = (const Grafo & otroGrafo);

        bool esta_vacio() const;
        int devolver_longitud() const;
        bool existe_vertice(int vertice) const;
        bool existe_arco(int origen, int destino) const;
        const C & costo_arco(int origen, int destino) const; //pre: existe_arco(origen,destino)
        void devolver_vertices(list<int> & vertices) const;
        void devolver_adyacentes(int origen, map<int,C> & adyacentes) const;
        void agregar_vertice(int vertice);
        void eliminar_vertice(int vertice); //eliminar todos los arcos del vertice
        void modificar_costo_arco(int origen, int destino, const C & costo);//debe existir el arco entre vertices
        void agregar_arco(int origen, int destino, const C & costo); //deben existir los vertices, luego debe existir el arco
        void eliminar_arco(int origen, int destino);//luego no debe existir el arco entre esos vertices
        void vaciar();

    private:
        map<int, map<int, C> > elgrafo;
        int cantvertices;
};

template <typename C>
ostream & operator << (ostream & salida, const Grafo<C> & grafo)
{
    list<int> vertices;
    grafo.devolver_vertices(vertices);
    list<int>::iterator v=vertices.begin();
    while(v!=vertices.end()){
        salida << "    " << *v << "\n";
        map<int,C> adyacentes;
        grafo.devolver_adyacentes(*v,adyacentes);
        typename map<int,C>::const_iterator ady=adyacentes.begin();
        while(ady!=adyacentes.end()){
            salida << "    " << *v << "-> " << ady->first << " (" << ady->second << ")\n";
            ady++;
        }
        v++;
    }
	return salida;
}

/////////////////////////////
//          GRAFO          //
/////////////////////////////
template <typename C>
Grafo<C>::Grafo()
{
    cantvertices=0;
}

template <typename C>
Grafo<C>::Grafo(const Grafo & otroGrafo)
{
    cantvertices = otroGrafo.cantvertices;
    elgrafo = otroGrafo.elgrafo;
}

template <typename C>
Grafo<C>::~Grafo()
{
    vaciar();
}

template <typename C>
Grafo<C> & Grafo<C>::operator = (const Grafo & otroGrafo)
{
    elgrafo.vaciar();
    if(this!= &otroGrafo){
        cantvertices=otroGrafo.cantvertices;
        elgrafo=otroGrafo.elgrafo;
    }
    return *this;
}

template <typename C>
bool Grafo<C>::esta_vacio() const
{
    return (cantvertices==0);
}

template <typename C>
int Grafo<C>::devolver_longitud() const
{
    return cantvertices;
}

template <typename C>
bool Grafo<C>::existe_vertice(int vertice) const
{
    return !(elgrafo.find(vertice)==elgrafo.end());
}

template <typename C>
bool Grafo<C>::existe_arco(int origen, int destino) const
{
    typename map<int,map<int,C> >::const_iterator itg=elgrafo.find(origen);
    if(itg==elgrafo.end()){
        return false;
    }else{
        typename map<int,C>::const_iterator ita=elgrafo.at(origen).find(destino);
        if(ita==elgrafo.at(origen).end())
            return false;
        else
            return true;
    }
}

template <typename C>
const C & Grafo<C>::costo_arco(int origen, int destino) const
{
    typename map<int,map<int,C> >::const_iterator itg=elgrafo.find(origen);
    assert(itg!=elgrafo.end());
    typename map<int,C>::const_iterator ita=elgrafo.at(origen).find(destino);
    assert(ita!=elgrafo.at(origen).end());
    return(elgrafo.at(origen).at(destino));
}

template <typename C>
void Grafo<C>::devolver_vertices(list<int> & vertices) const
{
    typename map<int,map<int,C> >::const_iterator itg=elgrafo.begin();
    while(itg!=elgrafo.end()){
        vertices.push_back(itg->first);
        itg++;
    }
}

template <typename C>
void Grafo<C>::devolver_adyacentes(int origen, map<int,C> & adyacentes) const
{
    typename map<int,map<int,C> >::const_iterator itg=elgrafo.find(origen);
    if (itg == elgrafo.end()){
        cout << "El vertice "<< origen <<" no pertenece al grafo." << endl;
    } else {
        adyacentes=elgrafo.at(origen);
    }

}

template <typename C>
void Grafo<C>::agregar_vertice(int vertice)
{
    if(elgrafo.find(vertice)==elgrafo.end()){
        elgrafo[vertice]=map<int,C>();
        cantvertices++;
    }
}

template <typename C>
void Grafo<C>::eliminar_vertice(int vertice)
{
    if(elgrafo.find(vertice)!=elgrafo.end()){
        list<int> vertices;
        devolver_vertices(vertices);
        list<int>::iterator v=vertices.begin();
        while(v!=vertices.end()){
            if(*v!=vertice){
                eliminar_arco(*v,vertice);
            }
            v++;
        }
        elgrafo[vertice].clear();
        cantvertices--;
    }
}

template <typename C>
void Grafo<C>::modificar_costo_arco(int origen, int destino, const C & costo)
{
    typename map<int,map<int,C> >::iterator itg=elgrafo.find(origen);
    if(itg==elgrafo.end()){
        cout << "El vertice origen no pertenece al grafo." << endl;
    }else{
        typename map<int,C>::iterator ita=elgrafo[origen].find(destino);
        if(ita==elgrafo[origen].end()){
            cout << "El vertice destino no pertenece al grafo." << endl;
        }else{
            elgrafo[origen][destino]=costo;
        }
    }
}

template <typename C>
void Grafo<C>::agregar_arco(int origen, int destino, const C & costo)
{
    typename map<int,map<int,C> >::iterator itg=elgrafo.find(origen);
    if(itg==elgrafo.end()){
        cout << "El vertice origen no pertenece al grafo." << endl;
    }else{
        if(existe_vertice(destino)){
            typename map<int,C>::const_iterator ita=elgrafo[origen].find(destino);
            if(ita==elgrafo[origen].end()){
                elgrafo[origen][destino]=costo;
            }else{
                cout << "El arco entre los vertices ya existe." << endl;
            }
        }else{
            cout << "El vertice destino no pertenece al grafo." << endl;
        }
    }
}

template <typename C>
void Grafo<C>::eliminar_arco(int origen, int destino)
{
    if(existe_arco(origen,destino)){
        elgrafo[origen].erase(destino);
    }else{
        cout << "El vertice origen, el vertice destino o el arco entre ellos no existe.";
    }
}

template <typename C>
void Grafo<C>::vaciar()
{
    list<int> vertices;
	devolver_vertices(vertices);
	list<int>::iterator v = vertices.begin();
	while (v != vertices.end()){
	    elgrafo[*v].clear();
        v++;
	}
	elgrafo.clear();
	cantvertices=0;
}
/////////////////////////////


#endif /* GRAFO_H_ */

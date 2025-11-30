#include <iostream>
#include <fstream>
#include <map>
#include <aeropuerto.h>
#include <Grafo.h>
#include <ruta.h>
#include <Reserva.h>
#include <set>
#include <utility>

using namespace std;

void cargarRelaciones(string path, map<int,aeropuerto> & claveEntero, map<string,int>& claveNombre);
void cargarRutas(string path, map<int,aeropuerto> claveEntero, map<string,int>& claveNombre, Grafo<ruta> & vuelos);
void cargarVuelos(map<int,aeropuerto> claveEntero, map<string,int>& claveNombre, Grafo<ruta> & vuelos);
void cargarMapaDeAerolineas(map<string,int> & aerolineasDeRuta, string aerolineas);
void cargarReservas(string path,set<Reserva> & reservas);
void verificarVueloDirecto(map<int,aeropuerto> aeropuertos, Grafo<ruta> vuelos, set<Reserva> reservas);
void listar_aeropuertos(map<int,aeropuerto> claveEntero);
void listar_reservas(set<Reserva> reservas);
int mostrarMenu();
void administrador(map<int,aeropuerto>aeropuertos,set<Reserva>reservas,Grafo<ruta>vuelos);
void imprimirCaminos(list< pair<int,double> > caminos,map<int,aeropuerto> claveEntero,string aerolinea,ofstream & VueloEntreAeropuertos);
void buscarCaminos(Grafo<ruta> G,int origen,int destino,int marca[],list< pair<int,double> > & caminos,pair<int,double> & infoCamino,string aerolinea,set<Reserva> reservas,map<int,aeropuerto> claveEntero);
void vuelosDeOrigenADestino(Grafo<ruta> G,set<Reserva> reservas,map<int,aeropuerto> claveEntero);
void circuitoControlador(Grafo<ruta> vuelos,map<int,aeropuerto> aeropuertos);


int main()
{
    map<int,aeropuerto> claveEntero;//mapa de relaciones con clave por numero de vertice
    map<string,int> claveNombre;//mapa de relaciones con calve por nombre de aeropuerto y valor vertice
    set<Reserva> reservas;

    cargarRelaciones("datasets/Aeropuertos.txt",claveEntero,claveNombre);
    Grafo<ruta> vuelos;
    cargarVuelos(claveEntero,claveNombre,vuelos);
    cargarReservas("datasets/Reservas.txt",reservas);

    administrador(claveEntero, reservas, vuelos);

    return 0;
}

//-------------------------------------------------------------------------------------------------------------------
void cargarReservas(string path,set<Reserva> & reservas)
{
    ifstream origen(path.c_str());
    if (!origen.is_open())
        cout << "No se pudo abrir el archivo: " << path << endl;
    else {
        while (!origen.eof()) {
            string linea;
            getline(origen,linea);
            size_t primera_pos = linea.find(',');
            string nombre_aeropuerto_origen = linea.substr(0, primera_pos);

            size_t segunda_pos = linea.find(',', primera_pos + 1);
            string nombre_aeropuerto_destino = linea.substr(primera_pos + 1, segunda_pos - primera_pos - 1);

            size_t tercera_pos = linea.find(',', segunda_pos + 1);
            string aerolinea = linea.substr(segunda_pos + 1, tercera_pos - segunda_pos - 1);

            string asientos_reservados_texto = linea.substr(tercera_pos + 1);
            int asientos_reservados = atoi(asientos_reservados_texto.c_str());

            Reserva r(nombre_aeropuerto_origen,nombre_aeropuerto_destino,aerolinea,asientos_reservados);

            reservas.insert(r);
        }
    }
}

void cargarVuelos(map<int,aeropuerto> claveEntero, map<string,int>& claveNombre, Grafo<ruta> & vuelos)
{
    for(int i=1; i<=claveEntero.size(); i++){
        vuelos.agregar_vertice(i);
    }
    cargarRutas("datasets/Rutas.txt",claveEntero,claveNombre,vuelos);
}

void cargarRutas(string path, map<int,aeropuerto> claveEntero, map<string,int>& claveNombre, Grafo<ruta> & vuelos)
{
    ifstream origen(path.c_str());
    if (!origen.is_open())
        cout << "No se pudo abrir el archivo: " << path << endl;
    else {
        while (!origen.eof()) {
            string linea;
            getline(origen,linea);
            size_t primera_pos = linea.find(',');
            string nombre_aeropuerto_origen = linea.substr(0, primera_pos);

            size_t segunda_pos = linea.find(',', primera_pos + 1);
            string nombre_aeropuerto_destino = linea.substr(primera_pos + 1, segunda_pos - primera_pos - 1);

            size_t tercera_pos = linea.find(',', segunda_pos + 1);
            string distancia_texto = linea.substr(segunda_pos + 1, tercera_pos - segunda_pos - 1);
            double distancia = atof(distancia_texto.c_str());

            size_t cuarta_pos = linea.find(',', tercera_pos + 1);
            string cabotaje_texto = linea.substr(tercera_pos + 1, cuarta_pos - tercera_pos - 1);
            bool cabotaje;
            if(cabotaje_texto=="0")
                cabotaje=false;
            else
                cabotaje=true;

            string aerolineas = linea.substr(cuarta_pos + 1);

            map<string,int> aerolineasDeRuta;
            cargarMapaDeAerolineas(aerolineasDeRuta,aerolineas);
            ruta r(cabotaje,distancia,aerolineasDeRuta);
            int origen=claveNombre[nombre_aeropuerto_origen];
            int destino=claveNombre[nombre_aeropuerto_destino];
            vuelos.agregar_arco(origen,destino,r);
            vuelos.agregar_arco(destino,origen,r);
        }
    }
}

void cargarMapaDeAerolineas(map<string,int> & aerolineasDeRuta, string aerolineas)
{
    aerolineas = aerolineas.substr(1);
    size_t inicial = 0;
    size_t pos = 0;
    size_t pos_final = aerolineas.find('}');
    while ((pos != std::string::npos) && (pos + 1 < pos_final)) {
        pos = aerolineas.find(',', inicial);
        string dato_aerolinea = aerolineas.substr(inicial, pos - inicial);
        size_t pos_separador = dato_aerolinea.find('-');
        string aerolinea = dato_aerolinea.substr(0, pos_separador);
        string asientos_texto = dato_aerolinea.substr(pos_separador + 1);
        int asientos = atoi(asientos_texto.c_str());

        aerolineasDeRuta[aerolinea]=asientos;

        inicial = pos + 1;
    }
}

void cargarRelaciones(string path, map<int,aeropuerto> & claveEntero, map<string,int> & claveNombre)
{
    ifstream origen(path.c_str());
    if (!origen.is_open())
        cout << "No se pudo abrir el archivo: " << path << endl;
    else {
        int i=1;
        while (!origen.eof()) {
            string linea;
            getline(origen,linea);
            size_t primera_pos = linea.find(',');
            string nombre_aeropuerto = linea.substr(0, primera_pos);
            size_t segunda_pos = linea.find(',', primera_pos + 1);
            string nombre_ciudad = linea.substr(primera_pos + 1, segunda_pos - primera_pos - 1);
            string pais = linea.substr(segunda_pos + 1);

            aeropuerto a(nombre_aeropuerto,pais,nombre_ciudad) ;
            claveEntero[i]=a;
            claveNombre[a.getnombre()]=i;

            i++;
        }
    }
}
//-------------------------------------------------------------------------------------------------------------------

void administrador(map<int,aeropuerto> aeropuertos, set<Reserva> reservas, Grafo<ruta> vuelos)
{
    int o=1;
    while(o!=6){
        o=mostrarMenu();
        switch(o){
        case 1: listar_aeropuertos(aeropuertos);
        break;
        case 2: listar_reservas(reservas);
        break;
        case 3: verificarVueloDirecto(aeropuertos,vuelos,reservas);
        break;
        case 4: vuelosDeOrigenADestino(vuelos,reservas,aeropuertos);
        break;
        case 5: circuitoControlador(vuelos,aeropuertos);
        break;
        case 6: system("CLS");
        }
    }
}

int mostrarMenu()
{
    system("cls");
    cout << string(10, '\n');
    cout << "                                                        MENU" << endl;
    cout << "                                            1) Listar los aeropuertos" << endl;
    cout << "                                            2) Listar las reservas" << endl;
    cout << "                                            3) Verificar vuelo directo" << endl;
    cout << "                                            4) Obtener vuelos entre dos aeropuertos" << endl;
    cout << "                                            5) Circuito de controlador" << endl;
    cout << "                                            6) Salir" << endl;
    cout << endl;
    cout << "                                                        > ";
    int opcion;
    cin >> opcion;
    return opcion;
}

void imprimirNombreAeropuertos(map<int,aeropuerto> aeropuertos)
//esta funcion se hizo especificamente para el grafo original del TPE. Funciona correctamente con otros si la cantidad de vertices es divisible por 3.
{
    aeropuerto a;
    int cant=aeropuertos.size();
    cout<<endl;
    cout<<"                                                   Aeropuertos                                                          "<<endl;
    cout<<"________________________________________________________________________________________________________________________"<<endl<<endl;
    for(int i=1; i<=cant/3; i++)
    {
        cout<<"                ";
        cout<<i<<". "<<aeropuertos[i].getnombre();
        for(int j=1;j<=(27-aeropuertos[i].getnombre().size());j++) cout<<" ";
        cout<<(i+(cant/3))<<". " << aeropuertos[i+(cant/3)].getnombre();
        for(int j=1;j<=(27-aeropuertos[i+(cant/3)].getnombre().size());j++) cout<<" ";
        cout<<(i+2*(cant/3))<<". " << aeropuertos[i+2*(cant/3)].getnombre();
        cout<<endl;
    }
    cout<<"________________________________________________________________________________________________________________________"<<endl<<endl;
    cout<<endl;
}

int asientosReservados(string origen, string destino, string aerolinea, set<Reserva> reservas)
{
    Reserva r(origen,destino,aerolinea,0);
    set<Reserva>::const_iterator it=reservas.begin();
    while((it!=reservas.end()) && !(r==*it)){
        it++;}
    if(it==reservas.end())
        return 0;
    else
        return it->getasientos();
}

void verificarVueloDirecto(map<int,aeropuerto> aeropuertos, Grafo<ruta> vuelos, set<Reserva> reservas)
{
    system("CLS");
    imprimirNombreAeropuertos(aeropuertos);
    int origen;
    int destino;
    string aerolinea;
    cout << "    Para verificar un vuelo directo ingrese: "<< endl;
    cout << "    Aeropuerto origen:"<< endl;
    cout << "    > ";
    cin >> origen;
    cout << "    Aeropuerto destino:"<< endl;
    cout << "    > ";
    cin >> destino;
    cout << "    Aerolinea:"<< endl;
    cout << "    > ";
    cin>>ws;
    getline(cin,aerolinea);
    cout << endl;
    if(vuelos.existe_arco(origen,destino)){
        if(vuelos.costo_arco(origen,destino).existeaerolinea(aerolinea)){
            cout << "El vuelo directo entre " << aeropuertos[origen].getnombre() << " y " << aeropuertos[destino].getnombre() << " con la aerolinea " << aerolinea << " existe." << endl;
            cout << "Km: " << vuelos.costo_arco(origen,destino).getdistancia() << endl;
            int totales=vuelos.costo_arco(origen,destino).getasientos(aerolinea);
            int asientos=(totales)-(asientosReservados(aeropuertos[origen].getnombre(),aeropuertos[destino].getnombre(),aerolinea,reservas));
            cout << "Asientos disponibles: " << asientos << endl;

            ofstream VueloDirecto("Vuelo directo de "+aeropuertos[origen].getnombre()+" a "+aeropuertos[destino].getnombre()+" con "+aerolinea+ ".txt",ios::trunc);
            if (VueloDirecto.is_open())
            {
                VueloDirecto<<"Aeropuerto origen: "<< aeropuertos[origen].getnombre()<<"\n";
                VueloDirecto<<"Aeropuerto destino: "<< aeropuertos[destino].getnombre()<<"\n";
                VueloDirecto<<"Aerolinea: "<< aerolinea<<"\n";
                VueloDirecto<<"Km: "<< vuelos.costo_arco(origen,destino).getdistancia()<<"\n";
                VueloDirecto<<"Asientos disponibles "<< asientos;
                VueloDirecto.close();

            }
            else
                cout << "Error al crear el archivo"<<endl;;

        }
        else{
            cout<<"No existe vuelo de "<<aeropuertos[origen].getnombre() << " a " << aeropuertos[destino].getnombre() << " con la aerolinea " << aerolinea<<"."<<endl;
        }
    } else {
        cout<<"No existe vuelo de "<<aeropuertos[origen].getnombre() << " a " << aeropuertos[destino].getnombre() << " con la aerolinea " << aerolinea<<"."<<endl;
    }
    cout<<endl<<endl<<"                                        Presione ENTER para volver a MENU";
    cin.get();
}

void listar_aeropuertos(map<int,aeropuerto> claveEntero)
{
    system("cls");
    aeropuerto a;
    cout<<endl<<"                                                     AEROPUERTOS"<<endl<<endl;
    for(int i=1; i<=claveEntero.size(); i++)
    {
        a=claveEntero[i];
        cout<<i<<". "<<a.getnombre()<<", "<<a.getciudad()<<", "<<a.getpais()<<endl;
    }
    cout<<endl<<endl<<"                                        Presione ENTER para volver a MENU";

    cin.ignore();
    cin.get();
}

void listar_reservas(set<Reserva> reservas)
{
    system("cls");
    set<Reserva>::const_iterator it= reservas.begin();
    cout<<endl<<"                                                      RESERVAS"<<endl<<endl;
    int i=1;
    Reserva r;
    while(it!=reservas.end())
    {
        r= *it;
        cout<<i<<". "<<r.getasientos()<<" asientos reservados de "<<r.getAerolinea()<<" desde "<<r.getOrigen()<<" a "<<r.getDestino()<<endl;
        ++it;
        i++;
    }

    cout<<endl<<endl<<"                                        Presione ENTER para volver a MENU";
    cin.ignore();
    cin.get();
}

void imprimirCaminos(map<string, list< pair<int,double> > > caminosPorAerolinea,map<int,aeropuerto> claveEntero,int origen,int destino)
{
    ofstream VueloEntreAeropuertos("Vuelos disponibles entre "+claveEntero[origen].getnombre()+" y "+claveEntero[destino].getnombre()+".txt",ios::trunc);
    if(VueloEntreAeropuertos.is_open()){
        map<string, list< pair<int,double> > >::const_iterator itA=caminosPorAerolinea.begin();
        cout<<"Vuelos disponibles entre "<<claveEntero[origen].getnombre()<< " y "<< claveEntero[destino].getnombre()<<":"<<endl<<endl;
        VueloEntreAeropuertos<<"Vuelos disponibles entre "<<claveEntero[origen].getnombre()<<" y "<<claveEntero[destino].getnombre()<<":"<<"\n"<<"\n";
        while(itA!=caminosPorAerolinea.end()){
            cout<<"Por "<< itA->first << ": " << endl;
            VueloEntreAeropuertos<<"Por "<< itA->first<<":"<<"\n";
            list< pair<int,double> >::const_iterator it=caminosPorAerolinea[itA->first].begin();
            while(it!=caminosPorAerolinea[itA->first].end()){
                cout << "    Escalas: " << it->first << ", Km: " << it->second << endl;
                VueloEntreAeropuertos<<"    Escalas: "<< it->first;
                VueloEntreAeropuertos<<"    Km: "<< it->second<<"\n";
                it++;
            }
            itA++;
        }
        VueloEntreAeropuertos.close();
    } else
        cout << "No se pudo abrir el archivo" << endl;
}

void buscarCaminos(Grafo<ruta> G,int origen,int destino,int marca[],list< pair<int,double> > & caminos,pair<int,double> & infoCamino,string aerolinea,set<Reserva> reservas,map<int,aeropuerto> claveEntero)
{
    marca[origen]=1;
    infoCamino.first++;

    if(origen==destino){
        caminos.push_back(infoCamino);
    }else{
        map<int,ruta> adyacentes;
        G.devolver_adyacentes(origen,adyacentes);
        typename map<int,ruta>::const_iterator it=adyacentes.begin();

        while(it!=adyacentes.end()){
            map<string,int> aux=G.costo_arco(origen,it->first).getaerolineas();
            map<string,int>::const_iterator itAero=aux.find(aerolinea);

            if(itAero!=aux.end()){
                string apOrigen=claveEntero[origen].getnombre();
                string apAdyacente=claveEntero[it->first].getnombre();
                if((marca[it->first]==0) && ((itAero->second)-(asientosReservados(apOrigen,apAdyacente,aerolinea,reservas))>0)){
                    infoCamino.second+=G.costo_arco(origen,it->first).getdistancia();
                    buscarCaminos(G,it->first,destino,marca,caminos,infoCamino,aerolinea,reservas,claveEntero);
                    infoCamino.second-=G.costo_arco(origen,it->first).getdistancia();
                }
            }
            it++;
        }
    }
    infoCamino.first--;
    marca[origen]=0;
}

void encontrarAerolineas(Grafo<ruta> G,set<string> & aerolineasDisponibles,int origen)
{
    map<int,ruta> vuelosDirectos;
    map<string,int> aerolineasPorRuta;
    G.devolver_adyacentes(origen,vuelosDirectos);
    typename map<int,ruta>::const_iterator itMapaRutas=vuelosDirectos.begin();
    map<string,int>::const_iterator itMapaAerolineas;

    while(itMapaRutas!=vuelosDirectos.end()){
        aerolineasPorRuta=itMapaRutas->second.getaerolineas();
        itMapaAerolineas=aerolineasPorRuta.begin();
        while(itMapaAerolineas!=aerolineasPorRuta.end()){
            aerolineasDisponibles.insert(itMapaAerolineas->first);
            itMapaAerolineas++;
        }
        itMapaRutas++;
    }
}

void vuelosDeOrigenADestino(Grafo<ruta> G,set<Reserva> reservas,map<int,aeropuerto> claveEntero)
{
    system("cls");
    imprimirNombreAeropuertos(claveEntero);
    int origen,destino;
    string aerolinea;
    cout<<"    Para encontrar vuelos entre dos aeropuertos ingrese: "<<endl;
    cout << "    Aeropuerto origen:"<< endl;
    cout << "    > ";
    cin >> origen;
    cout << "    Aeropuerto destino:"<< endl;
    cout << "    > ";
    cin >> destino;
    cout<<endl;
    if(origen!=destino){
        system("cls");
        set<string> aerolineasDisponibles;
        encontrarAerolineas(G,aerolineasDisponibles,origen);

        set<string>::const_iterator itSet=aerolineasDisponibles.begin();
        if(itSet!=aerolineasDisponibles.end()){
            int n=G.devolver_longitud();
            int marca[n+1];
            double kmTotales=0;
            marca[0]=-1;
            for(int i=1;i<=n;i++){
                marca[i]=0;
            }
            map<string, list< pair<int,double> > > caminosPorAerolinea;
            while(itSet!=aerolineasDisponibles.end()){
                list< pair<int,double> >caminos;
                pair<int,double> infoCamino(-2,0);
                buscarCaminos(G,origen,destino,marca,caminos,infoCamino,*itSet,reservas,claveEntero);
                if(caminos.size()>0)
                    caminosPorAerolinea[*itSet]=caminos;
                itSet++;
            }
            if(caminosPorAerolinea.size()>0)
                imprimirCaminos(caminosPorAerolinea,claveEntero,origen,destino);
        }
    }
    cout<<endl<<endl<<"                                        Presione ENTER para volver a MENU";
    cin.ignore();
    cin.get();
}

bool CalcularSolucion(int estado[],int camino[],int i,int n)
{
    if(estado[0]==estado[i]){
        for(int j=0;j<=n;j++)
            camino[j]=estado[j];
        return true;
    }
    return false;
}

bool poda(int vertice,Grafo<ruta>vuelos,int estado[],int i, int n)
{
    if(estado[i]==estado[0] && n!=i)
        return true;
    map<int,ruta> adyacentes;
    vuelos.devolver_adyacentes(vertice,adyacentes);
    if(adyacentes.size()==0)
        return true;
    for(int j=1;j<i;j++)
        if(estado[i]==estado[j])
            return true;
    return false;
}

void hijo(int estado[],int estado1[],int i,int n,int verticeNuevo)
{
    for(int j=0;j<=n;j++)
        estado1[j]=estado[j];
    estado1[i]=verticeNuevo;
}

bool obtenerCircuito(Grafo<ruta> vuelos, int estado[],int camino[],int i,int n)
{
    if(i==n)
        return CalcularSolucion(estado,camino,i,n);
    else{
        map<int,ruta> adyacentes;
        vuelos.devolver_adyacentes(estado[i],adyacentes);
        typename map<int,ruta>::const_iterator it=adyacentes.begin();
        int estado1[n+1];
        i++;
        bool aux=false;
        while(it!=adyacentes.end() && !aux){
            hijo(estado,estado1,i,n,it->first);
            if(!poda(it->first,vuelos,estado1,i,n)){//poda verifica que el agregado no esta ya en el arreglo  y que tenga adyacentes
                aux=obtenerCircuito(vuelos,estado1,camino,i,n);
            }
            it++;
        }
        return aux;
    }

}

void circuitoControlador(Grafo<ruta> vuelos, map<int,aeropuerto> aeropuertos)
{
    system("CLS");
    imprimirNombreAeropuertos(aeropuertos);
    int n=vuelos.devolver_longitud();
    int camino[n+1];
    int estado[n+1];
    int origen;
    double kmr=0;
    for(int j=0;j<=n;j++)
        estado[j]=0;
    cout<<endl;
    cout << "    Para hacer un circuito controlador de vuelos, ingrese:"<<endl;
    cout << "    Aeropuerto de origen: ";
    cin >> origen;
    estado[0]=origen;
    if(obtenerCircuito(vuelos,estado,camino,0,n)){
        ofstream Circuito("Circuito comenzando de"+aeropuertos[origen].getnombre()+".txt",ios::trunc);
        if (Circuito.is_open())
        {
            Circuito<<"Circuito disponible comenzando con "<<origen<<"\n";
            cout <<endl;
            cout <<"    CIRCUITO DISPONIBLE:"<<endl;
            cout <<"        ";
            for(int i=0;i<n;i++){
                Circuito<<aeropuertos[camino[i]].getnombre() <<","<<"\n";
                cout << aeropuertos[camino[i]].getnombre() << ", ";
                kmr+=vuelos.costo_arco(camino[i],camino[i+1]).getdistancia();
            }
            cout << aeropuertos[camino[n]].getnombre() << "." << endl;
            cout <<endl;
            cout <<"    KILOMETROS RECORRIDOS:"<<endl;
            cout <<"        " << kmr << endl;
            cout <<endl;
            cout <<"    AEROPUERTOS VISITADOS:"<<endl;
            cout <<"        "<< n << endl;

            Circuito<<"     Km: "<<kmr<<"\n";
            Circuito<<"     Cantidad de aeropuertos visitados: "<<n<<"\n";
        }

    }else{
        cout <<endl;
        cout <<"    No hay circuito controlador disponible desde "<<aeropuertos[origen].getnombre()<<"." <<endl;
    }

    cout<<endl<<endl<<"                                        Presione ENTER para volver a MENU";
    cin.ignore();
    cin.get();
}

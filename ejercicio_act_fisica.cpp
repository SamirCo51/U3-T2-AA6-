#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <limits>

using namespace std;

//Funcion para validar las entradas que se hagan
int leerEntero(const string& m) {
    int v;
    while (true) {
        cout << m;
        cin >> v;
        if (cin.fail() || v < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida. Intente nuevamente.\n";
        } else return v;
    }
}

double calorias(int dist) { //Calculo de calorias quemadas 
    return (dist / 1000.0) * 1.036 * 70; //Formula para transformar distancia de metros a kilometros y con un peso promedio de 70kg calcula las calorias
}

double media(const vector<int>& v) { //Calculo de la media
    return v.empty() ? 0 : accumulate(v.begin(), v.end(), 0.0) / v.size();
}

double mediana(vector<int> v) { //Calculo de la mediana
    if (v.empty()) return 0;
    sort(v.begin(), v.end());
    return v.size() % 2 ? v[v.size()/2] :
        (v[v.size()/2 - 1] + v[v.size()/2]) / 2.0;
}

int moda(const vector<int>& v) { //Calculo de la moda
    int m = -1, maxf = 1;
    for (int x : v) {
        int f = count(v.begin(), v.end(), x);
        if (f > maxf) { maxf = f; m = x; }
    }
    return m;
}
//Funcion para mostrar los datos
void mostrar(const vector<int>& d, const vector<int>& p,
             const vector<int>& m, const vector<int>& dist) {
    cout << "\n---------------------------------------------------------\n";
    cout << "Idx\tDia\tPasos\tMin\tDist(m)\tCalorias\n";
    cout << "---------------------------------------------------------\n";
    for (size_t i = 0; i < d.size(); ++i)
        cout << i << "\t" << d[i] << "\t" << p[i] << "\t" 
             << m[i] << "\t" << dist[i] << "\t" 
             << calorias(dist[i]) << "\n"; 
}

//Funcion para insertar datos en una posicion especifica, con base al indice
void insertar(vector<int>& d, vector<int>& p,
              vector<int>& m, vector<int>& dist) {
    int idx = leerEntero("Indice donde insertar: ");
    if (idx < 0 || idx > d.size()) return;

    int dia = leerEntero("Dia: ");
    int pa = leerEntero("Pasos: ");
    int mi = leerEntero("Minutos: ");
    int di = leerEntero("Distancia (m): ");

    for (size_t i = idx; i < d.size(); ++i) d[i]++; //Esta es importante porque hacemos que se desplacen los dias siguientes al ingresado pprque si no se duplicarian los dias

    //Aqui se insertan los valores en las posiciones correspondientes
    d.insert(d.begin()+idx, dia);
    p.insert(p.begin()+idx, pa);
    m.insert(m.begin()+idx, mi);
    dist.insert(dist.begin()+idx, di);
}
//Funcion para modificar los datos en una posicion segun el indice
void modificar(vector<int>& d, vector<int>& p,
               vector<int>& m, vector<int>& dist) {
    if (d.empty()) return;
    mostrar(d,p,m,dist); //Mostrar los datos en el registro antes de modificarlos
    int idx = leerEntero("Indice a modificar: ");
    if (idx < 0 || idx >= d.size()) return;

    d[idx] = leerEntero("Nuevo dia: ");
    p[idx] = leerEntero("Nuevos pasos: ");
    m[idx] = leerEntero("Nuevos minutos: ");
    dist[idx] = leerEntero("Nueva distancia (m): ");
}

//Esta funcion busca un valor segun la opcion que se haya escogido
void buscar(const vector<int>& d, const vector<int>& p,
            const vector<int>& m, const vector<int>& dist) {
    int op = leerEntero(
        "\nBuscar por:\n"
        "1. Dia\n"
        "2. Pasos\n"
        "3. Minutos\n"
        "4. Distancia\n"
        "5. Calorias\n"
        "Seleccione: "
    );
    int v = leerEntero("Valor a buscar: ");

//Buscar los datos segun lo que se elija
    for (size_t i = 0; i < d.size(); ++i) {
        bool ok =
            (op==1 && d[i]==v) ||
            (op==2 && p[i]==v) ||
            (op==3 && m[i]==v) ||
            (op==4 && dist[i]==v) ||
            (op==5 && (int)calorias(dist[i])==v);

        if (ok) //Si se encuentra el valor se muestran los datos correspondientes
            cout << "Idx " << i << ": Dia " << d[i]
                 << ", Pasos " << p[i]
                 << ", Min " << m[i]
                 << ", Dist " << dist[i]
                 << ", Cal " << calorias(dist[i]) << "\n";
    }
}

 //Funcion para ordenar los registros segun la opcion que se elija
void ordenar(vector<int>& d, vector<int>& p,
             vector<int>& m, vector<int>& dist) {
    int c = leerEntero(
        "\nOrdenar por:\n"
        "1. Dia\n"
        "2. Pasos\n"
        "3. Minutos\n"
        "4. Distancia\n"
        "5. Calorias\n"
        "Seleccione: "
    );
    int o = leerEntero("1. Ascendente\n2. Descendente\nSeleccione: ");

//Ordenamiento con el metodo de la burbuja segun la opcion elegida
    for (size_t i = 0; i < d.size(); ++i)
        for (size_t j = 0; j+1 < d.size(); ++j) {
            double a,b;
            if (c==1){a=d[j];b=d[j+1];}
            else if (c==2){a=p[j];b=p[j+1];}
            else if (c==3){a=m[j];b=m[j+1];}
            else if (c==4){a=dist[j];b=dist[j+1];}
            else {a=calorias(dist[j]);b=calorias(dist[j+1]);}

            if ((o==1 && a>b) || (o==2 && a<b)) {
                swap(d[j],d[j+1]);
                swap(p[j],p[j+1]);
                swap(m[j],m[j+1]);
                swap(dist[j],dist[j+1]);
            }
        }
}

//Funcion para eliminar los registros segun el indice o el dia
void eliminar(vector<int>& d, vector<int>& p,
              vector<int>& m, vector<int>& dist) {
    int op = leerEntero(
        "\nEliminar por:\n"
        "1. Indice\n"
        "2. Dia\n"
        "Seleccione: "
    );
    int v = leerEntero("Valor: ");

//Eliminar los datos segun la opcion elegida
    for (int i = d.size()-1; i >= 0; --i)
        if ((op==1 && i==v) || (op==2 && d[i]==v)) {
            d.erase(d.begin()+i);
            p.erase(p.begin()+i);
            m.erase(m.begin()+i);
            dist.erase(dist.begin()+i);
        }
}

void analisis(const vector<int>& p, const vector<int>& m, //Funcion para el analisis estadistico, donde se llama a las funciones de media, mediana y moda
              const vector<int>& dist) {
    cout << "\n----- ANALISIS ESTADISTICO -----\n";
    cout << "Pasos   -> Media: " << media(p)
         << " Mediana: " << mediana(p)
         << " Moda: " << moda(p) << "\n";
    cout << "Minutos -> Media: " << media(m)
         << " Mediana: " << mediana(m)
         << " Moda: " << moda(m) << "\n";
    cout << "Dist    -> Media: " << media(dist)
         << " Mediana: " << mediana(dist)
         << " Moda: " << moda(dist) << "\n";

//Estos son los adcionales que se pidieron calcular, elegi intensidad y velocidad
    cout << "Intensidad (pasos/min): "
         << (media(m)==0 ? 0 : media(p)/media(m)) << "\n";
    cout << "Velocidad (m/min): "
         << (media(m)==0 ? 0 : media(dist)/media(m)) << "\n";
}

int main() {
    vector<int> d,p,m,dist;
    int op;

    do {
        cout << "\n========= MENU ACTIVIDAD FISICA =========\n";
        cout << "1. Ingresar nuevo dia\n";
        cout << "2. Insertar registro\n";
        cout << "3. Modificar registro\n";
        cout << "4. Buscar registro\n";
        cout << "5. Ordenar registros\n";
        cout << "6. Eliminar registro\n";
        cout << "7. Ver tabla\n";
        cout << "8. Analisis estadistico\n";
        cout << "0. Salir\n";
        cout << "========================================\n";

        op = leerEntero("Seleccione una opcion: ");

        if (op==1){
            d.push_back(leerEntero("Dia: "));
            p.push_back(leerEntero("Pasos: "));
            m.push_back(leerEntero("Minutos: "));
            dist.push_back(leerEntero("Distancia (m): "));
        }
        else if (op==2) insertar(d,p,m,dist);
        else if (op==3) modificar(d,p,m,dist);
        else if (op==4) buscar(d,p,m,dist);
        else if (op==5) ordenar(d,p,m,dist);
        else if (op==6) eliminar(d,p,m,dist);
        else if (op==7) mostrar(d,p,m,dist);
        else if (op==8) analisis(p,m,dist);

    } while (op != 0);

    return 0;
}

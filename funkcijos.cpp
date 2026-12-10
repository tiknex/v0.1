#include "funkcijos.h"

double vidurkis(vector<int>& nd, vector<int>& egz) {  //& nedaro kopijos
    double suma = 0; 
    for(int i=0; i < (int)nd.size(); i++){
        suma += nd[i];
    }
    for (int i = 0; i < (int)egz.size(); i++) {
        suma += egz[i];
    }
    return suma / (nd.size()+egz.size());
}

double mediana(vector<int>& nd, vector<int>& egz) {
    vector<int> visos_reiksmes;

    for (int i = 0; i < (int)nd.size(); i++) {
        visos_reiksmes.push_back(nd[i]);
    }
    for (int i = 0; i < (int)egz.size(); i++) {
        visos_reiksmes.push_back(egz[i]);
    }

    sort(visos_reiksmes.begin(), visos_reiksmes.end());

    int n = visos_reiksmes.size();

    if (n % 2 == 1) {
        return visos_reiksmes[n / 2];
    } else {
        return (visos_reiksmes[n/2 - 1] + visos_reiksmes[n/2]) / 2.0;
    }
}

void generuoti_faila(int studentu_kiekis, string failo_pavadinimas){
    ofstream failas(failo_pavadinimas);
    if(!failas){
        cout<<"Nepavyko sukurti failo"<<endl;
        return;
    }
    failas<<left<<setw(20)<<"Vardas"<<setw(20)<<"Pavarde";
    for(int j = 1; j <= 15; j++){
        failas<<setw(6)<<"ND" + to_string(j);
    }
    failas<<"Egz."<<"\n";
    
    failas<<string(135, '-')<<"\n";
    for(int i = 1; i<=studentu_kiekis; i++){
        failas <<left<<setw(20)<<"Vardas" + to_string(i)<<setw(20)<<"Pavarde" + to_string(i);
        for(int j = 0; j < 15; j++){
            failas<<setw(6)<<rand() % 10 + 1;
        }
        failas<<rand() % 10 + 1<<"\n";
    }
    failas.close();
}

bool yra_vargsiukas(Studentas& s){
    return vidurkis(s.nd_rezultatai, s.egz_rezultatai) < 5.0;
}

void strategija_3(list<Studentas>& studentai, list<Studentas>& vargsiukai){
    vargsiukai.clear();
    auto riba = stable_partition(studentai.begin(), studentai.end(),
                          [](Studentas& s){ return !yra_vargsiukas(s); });
    vargsiukai.splice(vargsiukai.end(), studentai, riba, studentai.end());
}

bool pagal_pazymi(Studentas& a, Studentas& b){
    return vidurkis(a.nd_rezultatai, a.egz_rezultatai) < vidurkis(b.nd_rezultatai, b.egz_rezultatai);
}

bool pagal_varda(Studentas& a, Studentas& b){
    return a.vardas < b.vardas;
}

bool pagal_pavarde(Studentas& a, Studentas& b){
    return a.pavarde < b.pavarde;
}

void rusiuoti(vector<Studentas>& studentai, int budas){
    if(budas == 1)      sort(studentai.begin(), studentai.end(), pagal_pazymi);
    else if(budas == 2) sort(studentai.begin(), studentai.end(), pagal_varda);
    else                sort(studentai.begin(), studentai.end(), pagal_pavarde);
}

void rusiuoti(list<Studentas>& studentai, int budas){
    if(budas == 1)      studentai.sort(pagal_pazymi);
    else if(budas == 2) studentai.sort(pagal_varda);
    else                studentai.sort(pagal_pavarde);
}
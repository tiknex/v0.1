#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
#include <iterator>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include "studentas.h"
using namespace std;

// ===== Paprastu funkciju deklaracijos (kunai - funkcijos.cpp) =====
double vidurkis(vector<int>& nd, vector<int>& egz);
double mediana(vector<int>& nd, vector<int>& egz);
void generuoti_faila(int studentu_kiekis, string failo_pavadinimas);
bool yra_vargsiukas(Studentas& s);
void strategija_3(list<Studentas>& studentai, list<Studentas>& vargsiukai);
bool pagal_pazymi(Studentas& a, Studentas& b);
bool pagal_varda(Studentas& a, Studentas& b);
bool pagal_pavarde(Studentas& a, Studentas& b);
// budas: 1 - pagal pazymi, 2 - pagal varda, 3 - pagal pavarde
void rusiuoti(vector<Studentas>& studentai, int budas);
void rusiuoti(list<Studentas>& studentai, int budas);

// ===== Sablonu funkcijos (turi likti .h faile) =====
template <typename Konteineris>
void nuskaityti_is_failo(Konteineris& studentai, string failo_pavadinimas){
    studentai.clear();
    ifstream failas(failo_pavadinimas);
    if(!failas){
        cout<<"Nepavyko atidaryti failo"<<endl;
        return;
    }

    string eilute;
    getline(failas, eilute);

    while(getline(failas, eilute)){
        stringstream ss(eilute);
        vector<string> zodziai;
        string t;
        while(ss >> t){
            zodziai.push_back(t);
        }

        if(zodziai.size() < 3) continue;

        Studentas A;
        A.vardas = zodziai[0];
        A.pavarde = zodziai[1];

        for(int i = 2; i < (int)zodziai.size() - 1; i++){
            A.nd_rezultatai.push_back(stoi(zodziai[i]));
        }
        A.egz_rezultatai.push_back(stoi(zodziai[zodziai.size() - 1]));

        studentai.push_back(A);
    }

    failas.close();
}

template <typename Konteineris>
void rasyti_i_faila_pagal_pavarde(Konteineris& studentai, string isvesties_failas){
    ofstream failas(isvesties_failas);
    if(!failas){
        cout<<"Nepavyko sukurti failo"<<endl;
        return;
    }
    failas<<left<<setw(15)<<"Pavarde"<<setw(15)<<"Vardas"<<setw(15)<<"Galutinis(vid.)"<<"/"<<"Galutinis(med.)"<<endl;
    failas<<string(70, '-')<<endl;
    failas<<fixed<<setprecision(2);

    for(auto& s : studentai){
        double rezultatas1 = vidurkis(s.nd_rezultatai, s.egz_rezultatai);
        double rezultatas2 = mediana(s.nd_rezultatai, s.egz_rezultatai);
        failas <<left<<setw(15)<<s.pavarde
               <<setw(15)<<s.vardas
               <<setw(15)<<rezultatas1
               <<rezultatas2
               <<endl;
    }

    failas.close();
    cout<<"Rezultatai issaugoti i faila: "<<isvesties_failas<<endl;
}

// 1 STRATEGIJA: studentai nukopijuojami i du naujus konteinerius.
// Bendrame "studentai" konteineryje jie lieka, todel kiekvienas studentas
// atmintyje laikomas du kartus (neefektyvu atminties atzvilgiu).
template <typename Konteineris>
void strategija_1(Konteineris& studentai, Konteineris& vargsiukai, Konteineris& kietiakiai){
    vargsiukai.clear();
    kietiakiai.clear();
    for(auto& s : studentai){
        if(yra_vargsiukas(s)){
            vargsiukai.push_back(s);
        } else {
            kietiakiai.push_back(s);
        }
    }
}

// 2 STRATEGIJA: naudojamas tik vienas naujas konteineris "vargsiukai".
// Vargsiukas perkeliamas i "vargsiukai" ir istrinamas is "studentai",
// todel "studentai" lieka tik kietiakiai.
// Su list tai greita, bet su vector kiekvienas erase() pastumia visus
// po jo esancius elementus, todel su dideliais failais tai labai leta.
template <typename Konteineris>
void strategija_2(Konteineris& studentai, Konteineris& vargsiukai){
    vargsiukai.clear();
    auto it = studentai.begin();
    while(it != studentai.end()){
        if(yra_vargsiukas(*it)){
            vargsiukai.push_back(*it);
            it = studentai.erase(it);   // erase grazina iteratoriu i kita elementa
        } else {
            ++it;
        }
    }
}

// 3 STRATEGIJA: 2 strategija, bet su efektyviais algoritmais.
// std::stable_partition sustato kietiakius i prieki, o vargsiukus i gala,
// tada visi vargsiukai perkeliami ir istrinami VIENU KARTU, o ne po viena.
template <typename Konteineris>
void strategija_3(Konteineris& studentai, Konteineris& vargsiukai){
    vargsiukai.clear();
    auto riba = stable_partition(studentai.begin(), studentai.end(),
                          [](Studentas& s){ return !yra_vargsiukas(s); });
    // move_iterator - studentai perkeliami, o ne kopijuojami (greiciau)
    vargsiukai.assign(make_move_iterator(riba), make_move_iterator(studentai.end()));
    studentai.erase(riba, studentai.end());
}

// Paleidzia pasirinkta strategija.
// Grazina konteineri, kuriame po padalinimo yra kietiakiai:
// 1 strategijoje - "kietiakiai", 2 ir 3 - pats "studentai".
template <typename Konteineris>
Konteineris& padalinti(int strategija, Konteineris& studentai, Konteineris& vargsiukai, Konteineris& kietiakiai){
    if(strategija == 1){
        strategija_1(studentai, vargsiukai, kietiakiai);
        return kietiakiai;
    }
    if(strategija == 2){
        strategija_2(studentai, vargsiukai);
    } else {
        strategija_3(studentai, vargsiukai);
    }
    return studentai;
}

template <typename Konteineris>
void rasyti_i_faila_pagal_pazymi(Konteineris& studentai, string isvesties_failas){
    ofstream failas(isvesties_failas);
    if(!failas){
        cout<<"Nepavyko sukurti failo"<<endl;
        return;
    }
    failas<<left<<setw(20)<<"Vardas"<<setw(20)<<"Pavarde"<<"Galutinis"<<"\n";
    failas<<string(50, '-')<<"\n";
    failas<<fixed<<setprecision(2);

    for(auto& s : studentai){
        double galutinis = vidurkis(s.nd_rezultatai, s.egz_rezultatai);
        failas<<left<<setw(20)<<s.vardas<<setw(20)<<s.pavarde<<galutinis<<"\n";
    }
    failas.close();
}
# Studentai v0.3.1

Programa nuskaito studentų duomenis, apskaičiuoja galutinį pažymį (vidurkį ir medianą) ir padalina studentus į dvi grupes:
- **vargsiukai**: galutinis < 5
- **kietiakiai**: galutinis >= 5


## Failų struktūra
| Failas | Paskirtis |
|---|---|
| `main.cpp` | meniu ir programos eiga |
| `studentas.h` | `Studentas` struktūra |
| `funkcijos.h` | funkcijų deklaracijos ir šablonų funkcijos |
| `funkcijos.cpp` | funkcijų realizacijos |


## Testavimo sistemos parametrai
| Komponentas | Parametrai |
|---|---|
| CPU | Intel Core i5-13420H |
| RAM | 16 GB |
| Diskas | SSD 500 GB |

## Spartos analizė (vidutiniai laikai, s)

### std::vector
| Įrašų sk. | Rūšiavimas | Išvedimas |
|---|---|---|---|---|
| 1 000 | 0.0047184 s | 0.0031009 s |
| 10 000 | 0.0471875 s | 0.0250519 s |
| 100 000 | 0.793795 s |  0.169972 s |
| 1 000 000 | 4.88503 s | 1.38594 s |
| 10 000 000 | 58.1961 s | 13.4894 s |

### std::list
| Įrašų sk. | Rūšiavimas | Išvedimas |
|---|---|---|---|---|
| 1 000 | 0.0015778 s | 0.0497471 s |
| 10 000 | 0.03145 s | 0.0172069 s |
| 100 000 | 0.554663 s | 0.175805 s |
| 1 000 000 | 1.88775 s | 1.43835 s | 
| 10 000 000 | 23.4267 s | 13.4648 s | 


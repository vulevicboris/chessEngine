#include <iostream>
#include <string>
#include <cmath>
#include <cctype>
#include "board.h"
#include "moveVali.h"


int main() {

    char tabla[8][8];
    bool potez = true;

    bool ckp = false;
    bool bkp = false;
    bool ct1p = false;
    bool ct2p = false;
    bool bt1p = false;
    bool bt2p = false;

    // Poslednji pesak koji je napredovao dva polja
    int epRed = -1;
    int epKolona = -1;

    postaviFigure(tabla);

    std::string pomeri;

    while (pomeri != "exit") {

        std::cout << "Unesite potez: " << std::endl;
        std::cin >> pomeri;

        if (pomeri == "exit") {
            break;
        }

        int pkt = -1;
        int kkt = -1;
        bool oRokoada = false;
        bool enPassant = false;

        if (pomeri.length() != 4) {
            std::cout << "Neispravan potez" << std::endl;
            continue;
        }

        if (pomeri[0] < 'a' || pomeri[0] > 'h' ||
            pomeri[1] < '1' || pomeri[1] > '8' ||
            pomeri[2] < 'a' || pomeri[2] > 'h' ||
            pomeri[3] < '1' || pomeri[3] > '8') {

            std::cout << "Neispravan potez" << std::endl;
            continue;
        }

        int pkolona = pomeri[0] - 'a';
        int pred = 8 - (pomeri[1] - '0');
        int kkolona = pomeri[2] - 'a';
        int kred = 8 - (pomeri[3] - '0');

        if (ispravanIgrac(tabla, pred, pkolona, potez) == false) {
            std::cout << "Neispravan potez" << std::endl;
            continue;
        }

        char staraFigura = tabla[pred][pkolona];
        char novaFigura = tabla[kred][kkolona];

        // EN PASSANT
        if (staraFigura == 'P' || staraFigura == 'p') {

            int smer = potez ? -1 : 1;
            char protivnickiPesak = potez ? 'p' : 'P';

            if (pred == epRed &&
                kkolona == epKolona &&
                std::abs(kkolona - pkolona) == 1 &&
                kred == pred + smer &&
                tabla[kred][kkolona] == '.' &&
                tabla[pred][kkolona] == protivnickiPesak) {

                enPassant = true;
            }
        }

        // ROKADA
        if ((staraFigura == 'K' || staraFigura == 'k') &&
            pred == kred &&
            std::abs(kkolona - pkolona) == 2) {

            if (rokada(tabla, pred, pkolona, kred, kkolona,
                       bkp, ckp, bt1p, bt2p, ct1p, ct2p) == false) {

                std::cout << "Neispravan potez" << std::endl;
                continue;
            }

            if (kkolona == 6) {
                oRokoada = true;
                pkt = 7;
                kkt = 5;
                pomeriFiguru(tabla, pred, 7, pred, 5);
            }
            else if (kkolona == 2) {
                oRokoada = true;
                pkt = 0;
                kkt = 3;
                pomeriFiguru(tabla, pred, 0, pred, 3);
            }
        }

        // OBICAN POTEZ
        else if (enPassant == false &&
                 ispravanPotez(tabla, pred, pkolona, kred, kkolona, potez) == false) {

            std::cout << "Neispravan potez" << std::endl;
            continue;
        }

        // Cuvamo pesaka koji se uzima en passant
        char pojedeniPesak = '.';

        if (enPassant) {
            pojedeniPesak = tabla[pred][kkolona];
        }

        pomeriFiguru(tabla, pred, pkolona, kred, kkolona);

        // Kod en passant uklanjamo protivnickog pesaka
        if (enPassant) {
            tabla[pred][kkolona] = '.';
        }

        // PROVERA SAHA
        if (jeSah(tabla, potez) == true) {

            std::cout << "Neispravan potez" << std::endl;

            tabla[pred][pkolona] = staraFigura;
            tabla[kred][kkolona] = novaFigura;

            if (enPassant) {
                tabla[pred][kkolona] = pojedeniPesak;
            }

            if (oRokoada) {
                pomeriFiguru(tabla, pred, kkt, pred, pkt);
            }

            continue;
        }

        // PROMOCIJA PESAKA
        if ((staraFigura == 'P' && kred == 0) ||
            (staraFigura == 'p' && kred == 7)) {

            char izbor;

            while (true) {
                std::cout << "Promocija (Q/R/B/N): ";
                std::cin >> izbor;

                izbor = std::toupper(
                    static_cast<unsigned char>(izbor)
                );

                if (izbor == 'Q' || izbor == 'R' ||
                    izbor == 'B' || izbor == 'N') {
                    break;
                }

                std::cout << "Neispravan izbor" << std::endl;
            }

            if (staraFigura == 'p') {
                izbor = std::tolower(
                    static_cast<unsigned char>(izbor)
                );
            }

            tabla[kred][kkolona] = izbor;
        }

        // PAMCENJE POMERANJA KRALJA I TOPOVA
        if (staraFigura == 'K') {
            bkp = true;
        }
        if (staraFigura == 'k') {
            ckp = true;
        }

        if (staraFigura == 'R' && pred == 7 && pkolona == 0) {
            bt1p = true;
        }
        if (staraFigura == 'R' && pred == 7 && pkolona == 7) {
            bt2p = true;
        }

        if (staraFigura == 'r' && pred == 0 && pkolona == 0) {
            ct1p = true;
        }
        if (staraFigura == 'r' && pred == 0 && pkolona == 7) {
            ct2p = true;
        }

        // Ako je top pojeden na pocetnom polju
        if (novaFigura == 'R' && kred == 7 && kkolona == 0) {
            bt1p = true;
        }
        if (novaFigura == 'R' && kred == 7 && kkolona == 7) {
            bt2p = true;
        }
        if (novaFigura == 'r' && kred == 0 && kkolona == 0) {
            ct1p = true;
        }
        if (novaFigura == 'r' && kred == 0 && kkolona == 7) {
            ct2p = true;
        }

        // PAMCENJE POSLEDNJEG DVOKORAKA PESAKA
        if ((staraFigura == 'P' || staraFigura == 'p') &&
            std::abs(kred - pred) == 2) {

            epRed = kred;
            epKolona = kkolona;
        }
        else {
            epRed = -1;
            epKolona = -1;
        }

        potez = !potez;


        if (jeSahMat(tabla, potez, epRed, epKolona, bkp, ckp, bt1p, bt2p, ct1p, ct2p)) {
            std::cout << "SAH MAT" << std::endl;
            ispisTable(tabla);
            break;
                     }
        if (jePat(tabla, potez, epRed, epKolona, bkp, ckp, bt1p, bt2p, ct1p, ct2p)) {
            std::cout << "PAT" << std::endl;
            ispisTable(tabla);
            break;
                       }
        if (jeSah(tabla, potez)) {
            std::cout << "SAH" << std::endl;
        }


        ispisTable(tabla);
    }

    return 0;
}

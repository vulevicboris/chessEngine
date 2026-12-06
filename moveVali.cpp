#include "moveVali.h"
#include "board.h"
#include <iostream>
#include <cctype>
#include <cmath>
#include <cstdlib>

bool postojiFigura(char tabla[8][8], int pred, int pkolona) {
    if (tabla[pred][pkolona] == '.') {
       return false;
    }
    else {
        return true;
    }

}

bool istaBoja(char tabla[8][8], int pred, int pkolona, int kred, int kkolona) {
    if (std::isupper(tabla[pred][pkolona]) && std::isupper(tabla[kred][kkolona])) {
        return true;
    }
    if (std::islower(tabla[pred][pkolona]) && std::islower(tabla[kred][kkolona])) {
        return true;
    }
        return false;
}

bool ispravanIgrac(char tabla[8][8], int pred, int pkolona, bool potez) {
    if (std::isupper(tabla[pred][pkolona]) && potez == true) {
        return true;
    }
    if (std::islower(tabla[pred][pkolona]) && potez == false) {
        return true;
    }
        return false;
}

bool ispravanPotezP(char tabla[8][8], int pred, int pkolona, int kred, int kkolona) {
    if (tabla[pred][pkolona] == 'P') {
        if (pred == 6 && tabla[pred-1][pkolona] == '.' && kred == pred - 2 && pkolona == kkolona && tabla[kred][kkolona] == '.') {
            return true;
        }
    if (kred == pred - 1 && pkolona == kkolona && tabla[kred][kkolona] == '.') {
        return true;
    }
        if (kred == pred - 1 && std::abs(kkolona - pkolona) == 1 && tabla[kred][kkolona] != '.' && istaBoja(tabla, pred, pkolona, kred, kkolona) == false) {
return true;
        }
    }
    if (tabla[pred][pkolona] == 'p') {
        if (pred == 1 && tabla[pred+1][pkolona] == '.' && kred == pred + 2 && pkolona == kkolona && tabla[kred][kkolona] == '.') {
            return true;
        }
        if (kred == pred + 1 && pkolona == kkolona && tabla[kred][kkolona] == '.') {
            return true;
        }
        if (kred == pred + 1 && std::abs(kkolona - pkolona) == 1 && tabla[kred][kkolona] != '.' && istaBoja(tabla, pred, pkolona, kred, kkolona) == false) {
            return true;
        }
    }
    return false;
}

bool ispravanPotezN(char tabla[8][8], int pred, int pkolona, int kred, int kkolona) {
    if (std::abs(pred - kred) == 1 && std::abs(pkolona - kkolona) == 2) {
        return true;
    }
    if (std::abs(pred - kred) == 2 && std::abs(pkolona - kkolona) == 1) {
        return true;
    }
    return false;
}

bool ispravanPotezR(char tabla[8][8], int pred, int pkolona, int kred, int kkolona) {
    if ((pred == kred || pkolona == kkolona) && (pred != kred || pkolona != kkolona)) {
        if (pred > kred && pkolona == kkolona) {
            for (int i = pred - 1; i > kred; i--) {
                if (tabla[i][pkolona] != '.') {
            return false;
            }
            }
            return true;
        }
        if (pred < kred && pkolona == kkolona) {
            for (int i = pred + 1; i < kred; i++) {
                if (tabla[i][pkolona] != '.') {
                    return false;
                }
            }
            return true;
        }
        if (pred == kred && pkolona > kkolona) {
            for (int i = pkolona - 1; i > kkolona; i--) {
                if (tabla[pred][i] != '.') {
                    return false;
                }
            }
            return true;
        }
        if (pred == kred && pkolona < kkolona) {
            for (int i = pkolona + 1; i < kkolona; i++) {
                if (tabla[pred][i] != '.') {
                    return false;
                }
            }
            return true;
        }
    }
    return false;
}
bool ispravanPotezB(char tabla[8][8], int pred, int pkolona, int kred, int kkolona) {
    if (pred != kred) {
        if (std::abs(pred - kred) == std::abs(pkolona - kkolona)) {
            if (pred > kred && pkolona < kkolona) {
                for (int i = pred - 1, j = pkolona + 1; i > kred; i--, j++) {
                    if (tabla[i][j] != '.') {
                        return false;
                    }
                }
                return true;
            }
            if (pred > kred && pkolona > kkolona) {
                for (int i = pred - 1, j = pkolona - 1; i > kred; i--, j--) {
                    if (tabla[i][j] != '.') {
                        return false;
                    }
                }
                return true;
            }
            if (pred < kred && pkolona < kkolona) {
                for (int i = pred + 1, j = pkolona + 1; i < kred; i++, j++) {
                    if (tabla[i][j] != '.') {
                        return false;
                    }
                }
                return true;
            }
            if (pred < kred && pkolona > kkolona) {
                for (int i = pred + 1, j = pkolona - 1; i < kred; i++, j--) {
                    if (tabla[i][j] != '.') {
                        return false;
                    }
                }
                return true;
            }
        }
    }
    return false;
}
bool ispravanPotezQ(char tabla[8][8], int pred, int pkolona, int kred, int kkolona) {
    if ((ispravanPotezB(tabla, pred, pkolona, kred, kkolona) || ispravanPotezR(tabla, pred, pkolona, kred, kkolona)) == true) {
        return true;
    }
    return false;
}
bool ispravanPotezK(char tabla[8][8], int pred, int pkolona, int kred, int kkolona) {
    if (pred != kred || pkolona != kkolona) {
        if (std::abs(pred - kred) <= 1 && std::abs(pkolona - kkolona) <= 1) {
return true;
        }
    }
    return false;
}
bool jeSah(char tabla[8][8], bool potez) { //proverava da li je kralj u sahu
    int kraljred = -1;
    int kraljkolona = -1;
    if ( potez == true) { //provera za belog kralja
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (tabla[i][j] == 'K') {
                kraljred = i;
                kraljkolona = j;
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (std::islower(tabla[i][j])) {
                if (tabla[i][j] == 'r') {
                    if (ispravanPotezR(tabla, i, j, kraljred, kraljkolona) == true) {
                        return true;
                    }
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (std::islower(tabla[i][j])) {
                if (tabla[i][j] == 'b') {
                    if (ispravanPotezB(tabla, i, j, kraljred, kraljkolona) == true) {
                        return true;
                    }
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (std::islower(tabla[i][j])) {
                if (tabla[i][j] == 'q') {
                    if (ispravanPotezQ(tabla, i, j, kraljred, kraljkolona) == true) {
                        return true;
                    }
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (std::islower(tabla[i][j])) {
                if (tabla[i][j] == 'n') {
                    if (ispravanPotezN(tabla, i, j, kraljred, kraljkolona) == true) {
                        return true;
                    }
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (tabla[i][j] == 'p') {
                if (kraljred == i + 1 && std::abs(kraljkolona - j) == 1) {
                    return true;
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (std::islower(tabla[i][j])) {
                if (tabla[i][j] == 'k') {
                    if (ispravanPotezK(tabla, i, j, kraljred, kraljkolona) == true) {
                        return true;
                    }
                }
            }
        }
    }
    }
    if (potez == false) { //provera za crnog kralja
     for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (tabla[i][j] == 'k') {
                kraljred = i;
                kraljkolona = j;
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (std::isupper(tabla[i][j])) {
                if (tabla[i][j] == 'R') {
                    if (ispravanPotezR(tabla, i, j, kraljred, kraljkolona) == true) {
                        return true;
                    }
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (std::isupper(tabla[i][j])) {
                if (tabla[i][j] == 'B') {
                    if (ispravanPotezB(tabla, i, j, kraljred, kraljkolona) == true) {
                        return true;
                    }
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (std::isupper(tabla[i][j])) {
                if (tabla[i][j] == 'Q') {
                    if (ispravanPotezQ(tabla, i, j, kraljred, kraljkolona) == true) {
                        return true;
                    }
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (std::isupper(tabla[i][j])) {
                if (tabla[i][j] == 'N') {
                    if (ispravanPotezN(tabla, i, j, kraljred, kraljkolona) == true) {
                        return true;
                    }
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (tabla[i][j] == 'P') {
                if (kraljred == i - 1 && std::abs(kraljkolona - j) == 1) {
                    return true;
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (std::isupper(tabla[i][j])) {
                if (tabla[i][j] == 'K') {
                    if (ispravanPotezK(tabla, i, j, kraljred, kraljkolona) == true) {
                        return true;
                    }
                }
            }
        }
    }
    }

    return false;
}

bool ispravanPotez(char tabla[8][8], int pred, int pkolona, int kred, int kkolona, bool potez) {
    if (postojiFigura(tabla, pred, pkolona) == false) {
            return false;
        }
        if (istaBoja(tabla, pred, pkolona, kred, kkolona) == true) {
            return false;
        }
        if (ispravanIgrac(tabla, pred, pkolona, potez) == false) {
            return false;;
        }
        if (tabla[pred][pkolona] == 'P' || tabla[pred][pkolona] == 'p') {
            if (ispravanPotezP(tabla, pred, pkolona, kred, kkolona) == false) {
                return false;
            }
        }
        if (tabla[pred][pkolona] == 'N' || tabla[pred][pkolona] == 'n') {
            if (ispravanPotezN(tabla, pred, pkolona, kred, kkolona) == false) {
                return false;;
            }
        }
        if (tabla[pred][pkolona] == 'R' || tabla[pred][pkolona] == 'r') {
            if (ispravanPotezR(tabla, pred, pkolona, kred, kkolona) == false) {
                return false;
            }
        }
        if (tabla[pred][pkolona] == 'B' || tabla[pred][pkolona] == 'b') {
            if (ispravanPotezB(tabla, pred, pkolona, kred, kkolona) == false) {
                return false;
            }
        }
        if (tabla[pred][pkolona] == 'Q' || tabla[pred][pkolona] == 'q') {
            if (ispravanPotezQ(tabla, pred, pkolona, kred, kkolona) == false) {
                return false;
            }
        }
        if (tabla[pred][pkolona] == 'K' || tabla[pred][pkolona] == 'k') {
            if (ispravanPotezK(tabla, pred, pkolona, kred, kkolona) == false) {
                return false;
            }
        }
    if (tabla[kred][kkolona] == 'k' || tabla[kred][kkolona] == 'K') {
        return false;
    }
    return true;
}

bool bezbedanPotez(char tabla[8][8], bool potez,
                  int pred, int pkolona,
                  int kred, int kkolona,
                  bool enPassant) {

    char kopija[8][8];

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            kopija[i][j] = tabla[i][j];
        }
    }

    pomeriFiguru(kopija, pred, pkolona, kred, kkolona);

    if (enPassant) {
        kopija[pred][kkolona] = '.';
    }

    return jeSah(kopija, potez) == false;
}


bool imaLegalnihPoteza(char tabla[8][8], bool potez, int epRed, int epKolona, bool bkp, bool ckp, bool bt1p, bool bt2p, bool ct1p, bool ct2p) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {

            for (int k = 0; k < 8; k++) {
                for (int l = 0; l < 8; l++) {
                    // Obicni potezi
                    if (ispravanPotez(tabla, i, j, k, l, potez)) {
                        if (bezbedanPotez(tabla, potez,
                                         i, j, k, l, false)) {
                            return true;
                        }
                    }
                    // En passant
                    char figura = tabla[i][j];
                    if ((potez && figura == 'P') ||
                        (!potez && figura == 'p')) {

                        int smer = potez ? -1 : 1;
                        char protivnickiPesak = potez ? 'p' : 'P';

                        if (i == epRed &&
                            l == epKolona &&
                            std::abs(l - j) == 1 &&
                            k == i + smer &&
                            tabla[k][l] == '.' &&
                            tabla[i][l] == protivnickiPesak) {
                            if (bezbedanPotez(tabla, potez,
                                             i, j, k, l, true)) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    // Provera rokade
    // Rokada ne moze da izbavi kralja koji je vec u sahu.
    if (jeSah(tabla, potez) == false) {
        int red = potez ? 7 : 0;
        char kralj = potez ? 'K' : 'k';

        if (tabla[red][4] == kralj) {
            if (rokada(tabla, red, 4, red, 6,
                       bkp, ckp, bt1p, bt2p, ct1p, ct2p)) {
                return true;
            }

            if (rokada(tabla, red, 4, red, 2,
                       bkp, ckp, bt1p, bt2p, ct1p, ct2p)) {
                return true;
            }
        }
    }
    return false;
}


bool jeSahMat(char tabla[8][8], bool potez, int epRed, int epKolona, bool bkp, bool ckp, bool bt1p, bool bt2p, bool ct1p, bool ct2p) {
    if (jeSah(tabla, potez) == false) {
        return false;
    }
    return !imaLegalnihPoteza(tabla, potez, epRed, epKolona, bkp, ckp, bt1p, bt2p, ct1p, ct2p);
}

bool jePat(char tabla[8][8], bool potez, int epRed, int epKolona, bool bkp, bool ckp, bool bt1p, bool bt2p, bool ct1p, bool ct2p) {
    if (jeSah(tabla, potez) == true) {
        return false;
    }
    return !imaLegalnihPoteza(tabla, potez, epRed, epKolona, bkp, ckp, bt1p, bt2p, ct1p, ct2p);
}

bool rokada(char tabla[8][8], int pred, int pkolona, int kred, int kkolona, bool bkp, bool ckp, bool bt1p, bool bt2p, bool ct1p, bool ct2p) {
    //provera za bele
    if (pred == 7 && pkolona == 4 && kred == 7 && kkolona == 6) {
        if (bkp == false && bt2p == false && tabla[7][7] == 'R') {
            if (tabla[7][5] == '.' && tabla[7][6] == '.') {
                if (jeSah(tabla, true) == false) {
                    tabla[7][4] = '.';
                    tabla[7][5] = 'K';

                    bool sah = jeSah(tabla, true);

                    tabla[7][4] = 'K';
                    tabla[7][5] = '.';

                    if (sah == true) {
                        return false;
                    }
                    tabla[7][4] = '.';
                    tabla[7][6] = 'K';

                    bool sah2 = jeSah(tabla, true);

                    tabla[7][4] = 'K';
                    tabla[7][6] = '.';

                    if (sah2 == true) {
                        return false;
                    }
                    return true;
                }
            }
        }
    }
    if (pred == 7 && pkolona == 4 && kred == 7 && kkolona == 2) {
        if (bkp == false && bt1p == false && tabla[7][0] == 'R') {
            if (tabla[7][1] == '.' && tabla[7][2] == '.' && tabla[7][3] == '.') {
                if (jeSah(tabla, true) == false) {
                    tabla[7][4] = '.';
                    tabla[7][3] = 'K';

                    bool sah = jeSah(tabla, true);

                    tabla[7][4] = 'K';
                    tabla[7][3] = '.';

                    if (sah == true) {
                        return false;
                    }
                    tabla[7][4] = '.';
                    tabla[7][2] = 'K';

                    bool sah2 = jeSah(tabla, true);

                    tabla[7][4] = 'K';
                    tabla[7][2] = '.';

                    if (sah2 == true) {
                        return false;
                    }
                    return true;
                }
            }
        }
    }
    //provera za crne
    if (pred == 0 && pkolona == 4 && kred == 0 && kkolona == 6) {
        if (ckp == false && ct2p == false && tabla[0][7] == 'r') {
            if (tabla[0][5] == '.' && tabla[0][6] == '.') {
                if (jeSah(tabla, false) == false) {
                    tabla[0][4] = '.';
                    tabla[0][5] = 'k';

                    bool sah = jeSah(tabla, false);

                    tabla[0][4] = 'k';
                    tabla[0][5] = '.';

                    if (sah == true) {
                        return false;
                    }
                    tabla[0][4] = '.';
                    tabla[0][6] = 'k';

                    bool sah2 = jeSah(tabla, false);

                    tabla[0][4] = 'k';
                    tabla[0][6] = '.';

                    if (sah2 == true) {
                        return false;
                    }
                    return true;
                }
            }
        }
    }
    if (pred == 0 && pkolona == 4 && kred == 0 && kkolona == 2) {
        if (ckp == false && ct1p == false && tabla[0][0] == 'r') {
            if (tabla[0][1] == '.' && tabla[0][2] == '.' && tabla[0][3] == '.') {
                if (jeSah(tabla, false) == false) {
                    tabla[0][4] = '.';
                    tabla[0][3] = 'k';

                    bool sah = jeSah(tabla, false);

                    tabla[0][4] = 'k';
                    tabla[0][3] = '.';

                    if (sah == true) {
                        return false;
                    }
                    tabla[0][4] = '.';
                    tabla[0][2] = 'k';

                    bool sah2 = jeSah(tabla, false);

                    tabla[0][4] = 'k';
                    tabla[0][2] = '.';

                    if (sah2 == true) {
                        return false;
                    }
                    return true;
                }
            }
        }
    }
    return false;
}
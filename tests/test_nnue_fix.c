/**
 * Test du module NNUE public : aucun reseau ne se charge et l'evaluation
 * retombe sur l'evaluation classique (HCE), que l'option NNUE soit active ou non.
 */
#include <stdio.h>
#include <string.h>
#include "chess_engine.h"
#include "magic.h"
#include "nnue.h"

static int echecs = 0;

static void verifie(const char *label, Position *pos) {
    evaluation_set_nnue(0);
    int hce = evaluate(pos);
    evaluation_set_nnue(1);
    int avec_option = evaluate(pos);
    printf("%-28s | HCE: %+5d cp | option NNUE active: %+5d cp\n", label, hce, avec_option);
    if (hce != avec_option) {
        printf("ERREUR: l'evaluation ne retombe pas sur l'evaluation classique\n");
        echecs++;
    }
}

int main(void) {
    printf("=== Test module NNUE (version publique) ===\n\n");
    init_bitboards();
    init_zobrist();
    init_magic();
    nnue_init();

    if (nnue_load("reseau_inexistant")) {
        printf("ERREUR: nnue_load a accepte un fichier\n");
        echecs++;
    }
    if (nnue_is_loaded()) {
        printf("ERREUR: nnue_is_loaded() devrait etre faux\n");
        echecs++;
    }
    if (strcmp(nnue_format_name(), "NONE") != 0) {
        printf("ERREUR: format inattendu %s\n", nnue_format_name());
        echecs++;
    }

    Position pos1;
    set_starting_position(&pos1);
    verifie("Position initiale", &pos1);

    Position pos2;
    set_fen(&pos2, "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1");
    verifie("Kiwipete", &pos2);

    Position pos3;
    set_fen(&pos3, "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1");
    verifie("Finale", &pos3);

    printf("\n=== %s ===\n", echecs ? "ECHEC" : "OK");
    return echecs ? 1 : 0;
}

/**
 * nnue.c - Module NNUE, version publique.
 *
 * Le reseau NNUE et son format ne sont pas publies (savoir-faire).
 * Ce fichier garde l'interface appelee par le reste du moteur ; aucun
 * reseau ne peut etre charge et le moteur bascule sur l'evaluation
 * classique (HCE).
 */

#include "nnue.h"
#include <stdio.h>
#include <string.h>

void nnue_init(void) {
}

bool nnue_is_loaded(void) {
    return false;
}

bool nnue_load(const char *path) {
    fprintf(stderr, "NNUE non disponible dans la version publique (%s ignore) : evaluation classique.\n",
            (path && path[0]) ? path : "-");
    return false;
}

bool nnue_save(const char *path) {
    (void)path;
    return false;
}

const char *nnue_format_name(void) {
    return "NONE";
}

int nnue_evaluate(const Position *pos) {
    (void)pos;
    return 0;
}

int nnue_forward_fast(const NNUEAccumulator acc[2], int stm) {
    (void)acc; (void)stm;
    return 0;
}

int nnue_feature_index(Color king_color, Square king_sq, Color piece_color,
                       Piece piece_type, Square piece_sq) {
    (void)king_color; (void)king_sq; (void)piece_color; (void)piece_type; (void)piece_sq;
    return -1;
}

void nnue_compute_side(NNUEAccumulator *acc, const Position *pos, Color side) {
    (void)pos; (void)side;
    if (acc) memset(acc, 0, sizeof(*acc));
}

void nnue_update_move(NNUEAccumulator next_acc[2], const NNUEAccumulator current_acc[2],
                      const Position *pos_after_move, Move move, Piece moved_piece,
                      Piece captured_piece, Color side_that_moved) {
    (void)pos_after_move; (void)move; (void)moved_piece; (void)captured_piece; (void)side_that_moved;
    if (next_acc != current_acc)
        memcpy(next_acc, current_acc, 2 * sizeof(NNUEAccumulator));
}

int nnue_bucket_of(const Position *pos) {
    (void)pos;
    return 0;
}

void nnue_update_accumulator(NNUEAccumulator *acc, const Position *pos, Move move) {
    (void)pos; (void)move;
    if (acc) memset(acc, 0, sizeof(*acc));
}

void nnue_train_generate(const char *output_path, int num_positions) {
    (void)output_path; (void)num_positions;
}

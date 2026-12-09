#ifndef NNUE_H
#define NNUE_H

#include "chess_engine.h"

/*
 * Module NNUE - version publique.
 *
 * Le reseau NNUE et son format ne sont pas publies. L'interface ci-dessous
 * est conservee pour que le reste du moteur compile a l'identique, mais
 * aucun reseau ne peut etre charge : nnue_load() refuse toujours,
 * nnue_is_loaded() reste faux et le moteur utilise l'evaluation classique (HCE).
 */

/* Accumulateur opaque (contenu non publie). */
typedef struct {
    int32_t opaque;
} NNUEAccumulator;

/* Initialisation du module (sans effet dans la version publique). */
void nnue_init(void);

/* Un reseau est-il charge ? Toujours faux dans la version publique. */
bool nnue_is_loaded(void);

/* Chargement / sauvegarde : non disponibles dans la version publique. */
bool nnue_load(const char *path);
bool nnue_save(const char *path);

/* Nom du format charge : toujours "NONE" dans la version publique. */
const char *nnue_format_name(void);

/* Evaluation : renvoie 0 (le moteur ne l'appelle pas sans reseau charge). */
int nnue_evaluate(const Position *pos);
int nnue_forward_fast(const NNUEAccumulator acc[2], int stm);

/* Fonctions d'accumulateur : sans effet dans la version publique. */
int nnue_feature_index(Color king_color, Square king_sq, Color piece_color, Piece piece_type, Square piece_sq);
void nnue_compute_side(NNUEAccumulator *acc, const Position *pos, Color side);
void nnue_update_move(NNUEAccumulator next_acc[2], const NNUEAccumulator current_acc[2],
                      const Position *pos_after_move, Move move, Piece moved_piece,
                      Piece captured_piece, Color side_that_moved);
int nnue_bucket_of(const Position *pos);
void nnue_update_accumulator(NNUEAccumulator *acc, const Position *pos, Move move);
void nnue_train_generate(const char *output_path, int num_positions);

#endif // NNUE_H

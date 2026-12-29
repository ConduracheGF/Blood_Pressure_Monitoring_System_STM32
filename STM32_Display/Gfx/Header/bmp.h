/*
 * bmp.h
 *
 *  Created on: 13 Oct 2026
 *      Author: Condurache Gabriel
 */

#ifndef HEADER_BMP_H_
#define HEADER_BMP_H_

#include <stdint.h>
#include <stdbool.h>

/*
 * BMP_NORMAL = Functionare normala a fisierului
 * BMP_ERROR_OPEN = Fisierul nu s-a putut deschide
 * BMP_ERROR_FORMAT = Formatul fisierului nu este BMP pe 24 biti necomprimat
 * BMP_ERROR_SIZE = Dimensiunea pozei nu incape pe ecran
 * BMP_ERROR_READ = Eroare la citirea fisierului
 * BMP_IN_PROGRESS = Poza se deseneaza in pasi, pe etape
 */
typedef enum {
	BMP_NORMAL,
	BMP_ERROR_OPEN,
	BMP_ERROR_FORMAT,
	BMP_ERROR_SIZE,
	BMP_ERROR_READ,
	BMP_IN_PROGRESS
} BmpStatus_t;

/*
 * TRANSITION_NONE = in ordinea din fisier (de jos in sus), fara cautari in fisier
 * TRANSITION_WIPE_DOWN = de sus in jos
 * TRANSITION_WIPE_UP = de jos in sus
 * TRANSITION_OPEN_CENTER = din mijloc spre marginile de sus si de jos
 * TRANSITION_CLOSE_EDGES = de la margini spre mijloc
 * TRANSITION_BLINDS = jaluzele multe pe ecran care cand se strang compun imaginea
 */
typedef enum {
	TRANSITION_NONE,
	TRANSITION_WIPE_DOWN,
	TRANSITION_WIPE_UP,
	TRANSITION_OPEN_CENTER,
	TRANSITION_CLOSE_EDGES,
	TRANSITION_BLINDS,
	TRANSITION_COUNT
} Transition_t;

BmpStatus_t BMP_Begin(const char *name, uint16_t x, uint16_t y, Transition_t transition);
BmpStatus_t BMP_Step();
void BMP_Abort();
BmpStatus_t BMP_Draw_File(const char *name, uint16_t x, uint16_t y);

#endif /* HEADER_BMP_H_ */

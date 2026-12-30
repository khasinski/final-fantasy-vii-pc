#ifndef RETAIL_SNOW_MENU_TEXTS_H
#define RETAIL_SNOW_MENU_TEXTS_H

#include "../snobo/region.h"

// The texts of the menus. The characters are the ones of g_SnowGlyphs: those below '0' are large digits, words and
// signs. In the European releases '(', ')', '*' and '+' put an accent on the letter before them, and '#' is "100" in
// all of them.
#if defined(RETAIL_PAL_DE)
#define TEXT_BEST "BESTER"
#define TEXT_AGAIN "WEITER"
#define TEXT_EXIT "BEENDEN"
#define TEXT_OPTION "OPTION"
#define TEXT_CONTINUE "WEITER"
#define TEXT_RETRY "WIEDERH."
#define TEXT_OFF "AUS"
#define TEXT_BOARD "BOARD"
#define TEXT_SLEIGH "SCHLITTEN"
#define TEXT_SNOW "SCHNEE"
#define TEXT_CHECKED "RASTER"
#define TEXT_GHOST "GEIST"
#define TEXT_SURFACE "OBERFLA+CHE"
#define TEXT_TECHNIQUE "TECHNIK"
#define TEXT_TIME "ZEIT"
#define TEXT_BALLOON "BALLON"
#define TEXT_TOTAL "GESAMT"
#define TEXT_RANKS {"1.", "2.", "3.", "4.", "5."}
#define TEXT_RECORD "REKORD, RUNDE A"
#define TEXT_SPEED "    \x1D"
#elif defined(RETAIL_PAL_FR)
#define TEXT_BEST "MEILLEUR"
#define TEXT_AGAIN "CONTINUER"
#define TEXT_EXIT "QUITTER"
#define TEXT_OPTION "OPTION"
#define TEXT_CONTINUE "CONTINUER"
#define TEXT_RETRY "RE(ESSAYER"
#define TEXT_OFF "DE(SACTIVE("
#define TEXT_BOARD "SURF"
#define TEXT_SLEIGH "TRAI*NEAU"
#define TEXT_SNOW "NEIGE"
#define TEXT_CHECKED "DAMIER"
#define TEXT_GHOST "FANTO*ME"
#define TEXT_SURFACE "SURFACE"
#define TEXT_TECHNIQUE "TECHNIQUE"
#define TEXT_TIME "TEMPS"
#define TEXT_BALLOON "BALLON"
#define TEXT_TOTAL "TOTAL"
#define TEXT_RANKS {"1ER.", "2E)M.", "3E)M.", "4E)M.", "5E)M."}
#define TEXT_RECORD "COURSE A RE(SULTAT"
#define TEXT_SPEED "$     \x1D"
#elif defined(SNOW_SPANISH)
#define TEXT_BEST "MA(XIMA"
#define TEXT_AGAIN "CONTINUAR"
#define TEXT_EXIT "SALIR"
#define TEXT_OPTION "OPCIO(N"
#define TEXT_CONTINUE "CONTINUAR"
#define TEXT_RETRY "REINTENTAR"
#define TEXT_OFF "FUERA"
#define TEXT_BOARD "DEL"
#define TEXT_SLEIGH "TRINEO"
#define TEXT_SNOW "NIEVE"
#define TEXT_CHECKED "DAMERO"
// The Spanish release has these two the wrong way round: "surface" opens the ghosts and "ghost" the look of the course.
#define TEXT_GHOST "SUPERFICIE"
#define TEXT_SURFACE "FANTASMA"
#define TEXT_TECHNIQUE "TE(CNICA"
#define TEXT_TIME "TIEMPO"
#define TEXT_BALLOON "GLOBO"
#define TEXT_TOTAL "TOTAL"
#define TEXT_RANKS {"1RO.", "2DO.", "3RO.", "4TO.", "5TO."}
#define TEXT_RECORD "REGISTRO RUTA A"
#define TEXT_SPEED "$     \x1D"
#else
#define TEXT_BEST "BEST"
#define TEXT_AGAIN "TRY AGAIN"
#define TEXT_EXIT "EXIT"
#define TEXT_OPTION "OPTION"
#define TEXT_CONTINUE "CONTINUE"
#define TEXT_RETRY "RETRY"
#define TEXT_OFF "OFF"
#define TEXT_BOARD "BOARD"
#define TEXT_SLEIGH "SLEIGH"
#define TEXT_SNOW "SNOW"
#define TEXT_CHECKED "CHECKED"
#define TEXT_GHOST "GHOST"
#define TEXT_SURFACE "SURFACE"
#define TEXT_TECHNIQUE "TECHNIQUE"
#define TEXT_TIME "TIME"
#define TEXT_BALLOON "BALLOON"
#define TEXT_TOTAL "TOTAL"
#define TEXT_RANKS {"1ST.", "2ND.", "3RD.", "4TH.", "5TH."}
#define TEXT_RECORD "COURSE A RECORD"
#ifdef SNOW_PAL
#define TEXT_SPEED "$     \x1D"
#else
#define TEXT_SPEED "$    \x1D"
#endif
#endif

// The label of the best time in a run is a picture, or the word of the score in the translated releases.
#ifdef SNOW_TRANSLATED
#define TEXT_BEST_TIME TEXT_BEST
#else
#define TEXT_BEST_TIME "\x1E"
#endif

#endif

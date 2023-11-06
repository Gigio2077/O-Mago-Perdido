#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

typedef struct Mapa
{
    struct Mapa* superior;
    struct Mapa* inferior;
    struct Mapa* esquerdo;
    struct Mapa* direito;

} MAPA;

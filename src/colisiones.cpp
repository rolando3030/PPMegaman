#include "colisiones.h"
#include <cmath> // Para sqrt()

// Implementación de la colisión circular
bool ColisionCircular(const Circulo& c1, const Circulo& c2)
{
    float distancia = glm::distance(c1.centerPosition, c2.centerPosition);
    return distancia <= (c1.radio + c2.radio);
}

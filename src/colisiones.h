#ifndef COLISIONES_H
#define COLISIONES_H

#include <glm/vec2.hpp> // Para usar glm::vec2

// Estructura para representar un círculo
struct Circulo {
    double radio;                // Radio del círculo
    glm::vec2 centerPosition;    // Posición del centro del círculo
};

// Funciones de colisión
bool ColisionCircular(const Circulo& c1, const Circulo& c2); // Para colisiones circulares

#endif

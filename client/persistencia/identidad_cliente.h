#ifndef IDENTIDAD_CLIENTE_H
#define IDENTIDAD_CLIENTE_H

#include <cstdint>

// Administra la identidad local del cliente mediante un ID persistido en disco.
// Si el archivo no existe, se genera un nuevo ID aleatorio mayor a 0 y se almacena.
// Si el archivo existe pero no se puede leer o es inválido, lanza std::runtime_error.
class IdentidadCliente {
public:
    // Obtiene el ID persistido en disco o genera y guarda uno nuevo si el archivo no existe.
    // Garantiza que el ID devuelto sea estrictamente mayor a 0. Lanza std::runtime_error si
    // el archivo existe pero está corrupto/ilegible o si falla la escritura.
    static uint32_t obtener_o_crear();

private:
    static uint32_t leer_id();
    static void guardar_id(uint32_t id);
    static uint32_t generar_id_aleatorio();
};

#endif  // IDENTIDAD_CLIENTE_H

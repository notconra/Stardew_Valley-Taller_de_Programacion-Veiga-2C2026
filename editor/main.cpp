#include <QApplication>
#include <QFile>
#include <QMessageBox>
#include <QString>
#include <exception>

#include "ui/ventana_principal_editor.h"

int main(int cantidad_argumentos, char* argumentos[]) {
    QApplication aplicacion(cantidad_argumentos, argumentos);

    {
        QFile archivo_estilos("Assets/ui/estilos_editor.qss");
        if (archivo_estilos.open(QIODevice::ReadOnly | QIODevice::Text)) {
            aplicacion.setStyleSheet(QString::fromUtf8(archivo_estilos.readAll()));
        }
    }

    try {
        VentanaPrincipalEditor ventana;
        ventana.show();
        return aplicacion.exec();
    } catch (const std::exception& error) {
        QMessageBox::critical(
            nullptr,
            "Error al iniciar el editor",
            QString::fromStdString(error.what()));
        return 1;
    }
}

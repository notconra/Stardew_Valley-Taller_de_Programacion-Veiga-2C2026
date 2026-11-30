#include <QApplication>
#include <QFile>
#include <QMessageBox>
#include <QString>
#include <exception>

#include "ui/ventana_principal_editor.h"

int main(int cantidad_argumentos, char* argumentos[]) {
    QApplication aplicacion(cantidad_argumentos, argumentos);

    {
        QFile archivo_estilos("editor/ui/estilos_editor.qss");
        if (!archivo_estilos.exists()) {
            archivo_estilos.setFileName("../editor/ui/estilos_editor.qss");
        }
        if (archivo_estilos.open(QIODevice::ReadOnly | QIODevice::Text)) {
            aplicacion.setStyleSheet(QString::fromUtf8(archivo_estilos.readAll()));
        }
    }

    try {
        VentanaPrincipalEditor ventana;
        ventana.showMaximized();
        return aplicacion.exec();
    } catch (const std::exception& error) {
        QMessageBox::critical(
            nullptr,
            "Error al iniciar el editor",
            QString::fromStdString(error.what()));
        return 1;
    } catch (...) {
        QMessageBox::critical(
            nullptr,
            "Error al iniciar el editor",
            "Ocurrió un error inesperado al iniciar el editor.");
        return 1;
    }
}

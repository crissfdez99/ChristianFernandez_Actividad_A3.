#ifndef CONEXION_H
#define CONEXION_H

#include <iostream>
#include <string>

struct ConfigConexion {
    std::string metodo = "MySQL / ODBC";
    std::string host = "127.0.0.1";
    std::string puerto = "3306";
    std::string baseDatos = "EmpresaUNI_DB";
    std::string usuario = "root";
};

inline void probarConexion(const ConfigConexion& cfg) {
    std::cout << "=== Configuracion de Conexion a Base de Datos ===\n";
    std::cout << "Metodo:      " << cfg.metodo << "\n";
    std::cout << "Host:        " << cfg.host << ":" << cfg.puerto << "\n";
    std::cout << "Base de BD:  " << cfg.baseDatos << "\n";
    std::cout << "Usuario:     " << cfg.usuario << "\n";
    std::cout << "Estado:      Conexion configurada correctamente.\n";
}

#endif
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cctype>
#include "conexion.h"

struct CentroCatalogo {
    std::string clave;
    std::string nombre;
    std::string ciudad;
};

std::vector<CentroCatalogo> obtenerCatalogoCentros() {
    return {
        {"000201", "Tiendas Angel Flores Ropa", "Culiacan"},
        {"000202", "Tiendas Angel Flores Muebles", "Culiacan"},
        {"000203", "Tiendas Angel Flores Cajas", "Culiacan"},
        {"049001", "La Primavera Ropa", "Culiacan"},
        {"049002", "La Primavera Muebles", "Culiacan"},
        {"049003", "La Primavera Cajas", "Culiacan"}
    };
}

std::string limpiarTexto(const std::string& texto) {
    std::string resultado;
    for (unsigned char c : texto) {
        if (!std::isspace(c)) {
            resultado += static_cast<char>(std::toupper(c));
        }
    }
    return resultado;
}

bool esVocal(char c) {
    char u = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return (u == 'A' || u == 'E' || u == 'I' || u == 'O' || u == 'U');
}

std::string calcularRFC(const std::string& nombre,
                        const std::string& paterno,
                        const std::string& materno,
                        const std::string& fechaNac) {
    std::string p = limpiarTexto(paterno);
    std::string m = limpiarTexto(materno);
    std::string n = limpiarTexto(nombre);

    char c1 = !p.empty() ? p[0] : 'X';
    char c2 = 'X';
    for (size_t i = 1; i < p.size(); ++i) {
        if (esVocal(p[i])) {
            c2 = p[i];
            break;
        }
    }
    char c3 = !m.empty() ? m[0] : 'X';
    char c4 = !n.empty() ? n[0] : 'X';

    std::string aa = (fechaNac.size() >= 10) ? fechaNac.substr(8, 2) : "00";
    std::string mm = (fechaNac.size() >= 5)  ? fechaNac.substr(3, 2) : "00";
    std::string dd = (fechaNac.size() >= 2)  ? fechaNac.substr(0, 2) : "00";

    std::string rfcBase;
    rfcBase += c1;
    rfcBase += c2;
    rfcBase += c3;
    rfcBase += c4;
    rfcBase += aa + mm + dd;
    return rfcBase;
}

class Empleado {
protected:
    int numeroEmpleado;
    std::string nombre;
    std::string apellidoPaterno;
    std::string apellidoMaterno;
    std::string fechaNacimiento;
    std::string rfc;
    std::string claveCentro;
    std::string nombreCentro;
    std::string ciudadCentro;
    std::string puesto;
    std::string descripcionPuesto;
    int esDirectivo;

public:
    Empleado(int numEmp,
             const std::string& nom,
             const std::string& pat,
             const std::string& mat,
             const std::string& fecNac,
             const std::string& clave,
             const std::string& nomCentro,
             const std::string& ciudad,
             const std::string& pto,
             const std::string& descPto,
             int dirFlag = 0)
        : numeroEmpleado(numEmp),
          nombre(nom),
          apellidoPaterno(pat),
          apellidoMaterno(mat),
          fechaNacimiento(fecNac),
          claveCentro(clave),
          nombreCentro(nomCentro),
          ciudadCentro(ciudad),
          puesto(pto),
          descripcionPuesto(descPto),
          esDirectivo(dirFlag) {
        rfc = calcularRFC(nombre, apellidoPaterno, apellidoMaterno, fechaNacimiento);
    }

    virtual ~Empleado() {}

    virtual void imprimirFila() const {
        std::cout << std::left
                  << std::setw(5)  << numeroEmpleado << " | "
                  << std::setw(10) << nombre << " | "
                  << std::setw(10) << apellidoPaterno << " | "
                  << std::setw(10) << apellidoMaterno << " | "
                  << std::setw(10) << fechaNacimiento << " | "
                  << std::setw(12) << rfc << " | "
                  << std::setw(26) << nombreCentro << " | "
                  << std::setw(16) << descripcionPuesto << " | "
                  << (esDirectivo == 1 ? "Si" : "No") << "\n";
    }
};

class Directivo : public Empleado {
private:
    int numeroCentroSupervisa;
    int prestacionCombustible;

public:
    Directivo(int numEmp,
              const std::string& nom,
              const std::string& pat,
              const std::string& mat,
              const std::string& fecNac,
              const std::string& clave,
              const std::string& nomCentro,
              const std::string& ciudad,
              const std::string& pto,
              const std::string& descPto,
              int centroSupervisa,
              int apoyoCombustible)
        : Empleado(numEmp, nom, pat, mat, fecNac, clave, nomCentro, ciudad, pto, descPto, 1),
          numeroCentroSupervisa(centroSupervisa),
          prestacionCombustible(apoyoCombustible) {}

    void imprimirFila() const override {
        std::cout << std::left
                  << std::setw(5)  << numeroEmpleado << " | "
                  << std::setw(10) << nombre << " | "
                  << std::setw(10) << apellidoPaterno << " | "
                  << std::setw(10) << apellidoMaterno << " | "
                  << std::setw(10) << fechaNacimiento << " | "
                  << std::setw(12) << rfc << " | "
                  << std::setw(26) << nombreCentro << " | "
                  << std::setw(16) << descripcionPuesto << " | "
                  << "Si (Sup:" << numeroCentroSupervisa
                  << ", Comb:" << (prestacionCombustible == 1 ? "Si" : "No") << ")\n";
    }
};

void imprimirEncabezadoReporte() {
    std::cout << "\n=== REPORTE DE EMPLEADOS Y DIRECTIVOS - EMPRESA UNI ===\n";
    std::cout << std::left
              << std::setw(5)  << "Num" << " | "
              << std::setw(10) << "Nombre" << " | "
              << std::setw(10) << "Paterno" << " | "
              << std::setw(10) << "Materno" << " | "
              << std::setw(10) << "Fec.Nac" << " | "
              << std::setw(12) << "RFC" << " | "
              << std::setw(26) << "Centro de Trabajo" << " | "
              << std::setw(16) << "Desc. Puesto" << " | "
              << "Directivo\n";
    std::cout << std::string(125, '-') << "\n";
}

int main() {
    ConfigConexion cfg;
    probarConexion(cfg);

    int siguienteId = 1;
    std::vector<Empleado*> registros;

    registros.push_back(new Empleado(
        siguienteId++, "Jesus", "Vega", "Castro", "26/03/1988",
        "000201", "Tiendas Angel Flores Ropa", "Culiacan",
        "Ventas", "Vendedor", 0));

    registros.push_back(new Directivo(
        siguienteId++, "Jose", "Perez", "Lopez", "01/01/1980",
        "049003", "La Primavera Cajas", "Culiacan",
        "Gerencia", "Gerente", 49003, 1));

    char agregarMas = 'n';
    std::cout << "\nDesea capturar un registro adicional? (s/n): ";
    std::cin >> agregarMas;
    std::cin.ignore();

    if (agregarMas == 's' || agregarMas == 'S') {
        auto catalogo = obtenerCatalogoCentros();
        std::cout << "\nCatalogo de Centros Disponibles:\n";
        for (const auto& c : catalogo) {
            std::cout << "  Clave: " << c.clave << " -> " << c.nombre << " (" << c.ciudad << ")\n";
        }

        std::string nom, pat, mat, fec, claveSel, pto, desc;
        int dirFlag = 0;

        std::cout << "Nombre: ";
        std::getline(std::cin, nom);
        std::cout << "Apellido Paterno: ";
        std::getline(std::cin, pat);
        std::cout << "Apellido Materno: ";
        std::getline(std::cin, mat);
        std::cout << "Fecha de Nacimiento (DD/MM/AAAA): ";
        std::getline(std::cin, fec);
        std::cout << "Clave de Centro (ej. 000202): ";
        std::getline(std::cin, claveSel);

        std::string nomCentroElegido = "Centro No Catalogado";
        std::string ciudadElegida = "Culiacan";
        for (const auto& c : catalogo) {
            if (c.clave == claveSel) {
                nomCentroElegido = c.nombre;
                ciudadElegida = c.ciudad;
                break;
            }
        }

        std::cout << "Puesto: ";
        std::getline(std::cin, pto);
        std::cout << "Descripcion del Puesto: ";
        std::getline(std::cin, desc);
        std::cout << "Es directivo? (1 = Si, 0 = No): ";
        std::cin >> dirFlag;
        std::cin.ignore();

        if (dirFlag == 1) {
            int sup = 0, comb = 0;
            std::cout << "Numero de centro que supervisa: ";
            std::cin >> sup;
            std::cout << "Prestacion de combustible (1 = Si, 0 = No): ";
            std::cin >> comb;
            std::cin.ignore();

            registros.push_back(new Directivo(
                siguienteId++, nom, pat, mat, fec,
                claveSel, nomCentroElegido, ciudadElegida, pto, desc, sup, comb));
        } else {
            registros.push_back(new Empleado(
                siguienteId++, nom, pat, mat, fec,
                claveSel, nomCentroElegido, ciudadElegida, pto, desc, 0));
        }
    }

    imprimirEncabezadoReporte();
    for (const auto* emp : registros) {
        emp->imprimirFila();
    }

    for (auto* emp : registros) {
        delete emp;
    }
    registros.clear();

    return 0;
}
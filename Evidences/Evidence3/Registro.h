//Allison Charlize Arriaza Chachagua 
// A00844457

// =========================================== PARTE B===============================================

#ifndef Registro_h
#define Registro_h
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

struct Registro {
    string month;
    int day;
    int year;
    string time;
    string ip;
    string message;

    long long ipNum;
    int fecha;
    int hora;
};

// orden: IP, fecha, hora, mensaje
bool OrdenRegistro(Registro r1, Registro r2) {
    if (r1.ipNum != r2.ipNum) {
        return r1.ipNum < r2.ipNum;
    }
    if (r1.fecha != r2.fecha) {
        return r1.fecha < r2.fecha;
    }
    if (r1.hora != r2.hora) {
        return r1.hora < r2.hora;
    }
    return r1.message < r2.message;
}


string RegistroSalida(Registro r) {
    return r.month + " " + to_string(r.day) + " " + to_string(r.year) + " " + r.time + " " + r.ip + " " + r.message;
}

// ---------------------validaciones --------------

// mes en numeros
int numeroMes(string mes) {
    string meses[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    for (int i = 0; i < 12; i++) {
        if (meses[i] == mes) {
            return i + 1;

        }


    }
    return 0;
}

// true si el anno es bisiesto
bool annoBisiesto(int year) {
    if (year % 400 == 0) {
        return true;
    }

    if (year % 100 == 0) {
        return false;
    }

    return year % 4 == 0;
}

// dias que tiene cada mes
int DiaMes(int mes, int year) {
    int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && annoBisiesto(year)) {
        return 29;
    }
    return dias[mes - 1];
}

// si el texto no esta vacio y solo tiene numeros
bool validarNum(string texto) {
    if (texto == "") {
        return false;
    }
    for (int i = 0; i < texto.size(); i++) {
        if (texto[i] < '0' || texto[i] > '9') {
            return false;
        }
    }
    
    return true;
}

// convierte un texto de puros digitos a numero: "14" -> 14
int convertirNum(string texto) {
    int numero = 0;
    for (int i = 0; i < texto.size(); i++) {
        numero = numero * 10 + (texto[i] - '0');
    }

    return numero;
} 

// tiempo a segundos
bool validarHora(string t, int& segundos) {
    if (t.size() != 8 || t[2] != ':' || t[5] != ':') {
        return false;
    }

    string hh = t.substr(0, 2);
    string mm = t.substr(3, 2);
    string ss = t.substr(6, 2);

    if (validarNum(hh) == false || validarNum(mm) == false || validarNum(ss) == false) {
        return false;
    }

    int h = convertirNum(hh);
    int m = convertirNum(mm);
    int s = convertirNum(ss);
    if (h > 23 || m > 59 || s > 59) {
        return false;
    }
    segundos = h * 3600 + m * 60 + s;
    return true;
}


bool validarIP(string ip, long long& numero) {
    numero = 0;
    int cantNumeroIP = 0;
    string actual = "";
    ip = ip + ".";
    for (int i = 0; i < ip.size(); i++) {
        if (ip[i] == '.') {
            // termino un numero de la IP
            if (validarNum(actual) == false || actual.size() > 3) {
                return false;
            }
            int valor = convertirNum(actual);
            if (valor > 255) {
                return false;
            }
            numero = numero * 256 + valor;
            cantNumeroIP++;
            actual = "";
        } else {
            actual = actual + ip[i];
        }
    }
    return cantNumeroIP == 4;
}

// ---------- lectura del JSON ---------- (IA)

string searchCampo(string linea, string campo, bool& encontrado) {
    encontrado = false;
    string buscar = "\"" + campo + "\": ";
    int pos = linea.find(buscar);
    if (pos == -1) {
        return "";
    }
    // brincar el nombre del campo
    pos = pos + buscar.size();
    string valor = "";
    if (linea[pos] == '"') {
        // es texto: copiar hasta la siguiente comilla
        pos++;
        while (pos < linea.size() && linea[pos] != '"') {
            valor = valor + linea[pos];
            pos++;
        }
    } else {
        // es numero: copiar hasta la coma o la llave
        while (pos < linea.size() && linea[pos] != ',' && linea[pos] != '}') {
            valor = valor + linea[pos];
            pos++;
        }
    }
    encontrado = true;
    return valor;
}

// convierte una linea del JSON en Registro
// si algo esta mal regresa false y guarda el motivo
bool leerRegistro(string linea, Registro& r, string& motivo) {
    bool ok1, ok2, ok3, ok4, ok5, ok6;
    r.month = searchCampo(linea, "month", ok1);
    string dia = searchCampo(linea, "day", ok2);
    string anio = searchCampo(linea, "year", ok3);
    r.time = searchCampo(linea, "time", ok4);
    r.ip = searchCampo(linea, "ip", ok5);
    r.message = searchCampo(linea, "message", ok6);

    // campos faltantes
    if (!ok1) { motivo = "falta el campo month"; return false; }
    if (!ok2) { motivo = "falta el campo day"; return false; }
    if (!ok3) { motivo = "falta el campo year"; return false; }
    if (!ok4) { motivo = "falta el campo time"; return false; }
    if (!ok5) { motivo = "falta el campo ip"; return false; }
    if (!ok6) { motivo = "falta el campo message"; return false; }

    // mes
    int mes = numeroMes(r.month);
    if (mes == 0) {
        motivo = "mes inexistente (" + r.month + ")";
        return false;
    }
    // anio
    if (!validarNum(anio)) {
        motivo = "anio invalido (" + anio + ")";
        return false;
    }
    r.year = convertirNum(anio);
    // dia
    if (!validarNum(dia)) {
        motivo = "dia invalido (" + dia + ")";
        return false;
    }
    r.day = convertirNum(dia);
    if (r.day < 1 || r.day > DiaMes(mes, r.year)) {
        motivo = "dia imposible (" + r.month + " " + dia + " " + anio + ")";
        return false;
    }
    // hora
    if (!validarHora(r.time, r.hora)) {
        motivo = "hora invalida (" + r.time + ")";
        return false;
    }
    // ip
    if (!validarIP(r.ip, r.ipNum)) {
        motivo = "IP mal formada (" + r.ip + ")";
        return false;
    }
    // mensaje
    if (r.message == "") {
        motivo = "mensaje vacio";
        return false;
    }
    // fecha como numero para comparar: 2024 11 13 -> 20241113
    r.fecha = r.year * 10000 + mes * 100 + r.day;
    return true;
}

#endif
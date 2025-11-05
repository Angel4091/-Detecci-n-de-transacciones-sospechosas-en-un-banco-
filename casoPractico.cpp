#include <iostream>
#include <string>
#include <vector>
#include <unordered_map> 
#include <unordered_set> 
#include <sstream>
#include <iomanip> 

using namespace std;

struct Transaccion {
    string client_id; 
    string account_id; 
    double amount; 
    string day; 
};

int main() {
    
    vector<Transaccion> listaDeTransacciones = {
        {"cliente_123", "CTA-001", 150.75, "2025-11-05"},
        {"cliente_456", "CTA-002", 300.00, "2025-11-05"},
        {"cliente_123", "CTA-001", 80.00, "2025-11-05"},
        {"cliente_789", "CTA-003", 1200.00,"2025-11-05"},
        {"cliente_456", "CTA-002", 50.25, "2025-11-05"},
        {"cliente_123", "CTA-001", 150.75, "2025-11-05"}, 
        {"cliente_789", "CTA-003", 1200.00,"2025-11-05"}, 
        {"cliente_123", "CTA-001", 150.75, "2025-11-06"} 
    };

 
    unordered_set<string> transaccionesVistas;
    unordered_map<string, int> conteoPorCliente;

    cout << "Analizando transacciones..." << endl;
    cout << "---------------------------------" << endl;
    bool duplicadoEncontrado = false;

    
    for (const auto& t : listaDeTransacciones) {

        ostringstream oss;
        oss << t.account_id << "|" << fixed << setprecision(2) << t.amount << "|" << t.day;
        string claveTransaccion = oss.str();

        if (transaccionesVistas.count(claveTransaccion)) {
            
            cout << "[ALERTA] Transaccion duplicada detectada:" << endl;
            cout << " - Cliente: " << t.client_id << ", Cuenta: " << t.account_id
                 << ", Monto: " << t.amount << ", Dia: " << t.day << endl;
            duplicadoEncontrado = true;
        } else {
            
            transaccionesVistas.insert(claveTransaccion);
        }

        
        conteoPorCliente[t.client_id]++;
    }

    cout << "\n--- Resumen de Deteccion de Duplicados ---" << endl;
    if (!duplicadoEncontrado) {
        cout << "No se encontraron transacciones duplicadas." << endl;
    }

    cout << "\n--- Resumen de Conteo por Cliente ---" << endl;
 
    for (const auto& par : conteoPorCliente) {
        cout << "Cliente: " << left << setw(12) << par.first 
             << " -> Transacciones Totales: " << par.second << endl;
    }

    return 0;
}
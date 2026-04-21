#include <iostream>
#include <fstream>
#include <string>
#include<sstream>
#include "Sistema.hpp"
#include "Acao.hpp"
#include "Cliente.hpp"
#include "Metrica.hpp"

using namespace std;


Metrica stringParaMetrica(const string& str) {
    if (str == "RET") return RET;
    if (str == "AVGRET") return AVGRET;
    if (str == "STAB") return STAB;
    if (str == "CONS") return CONS;
    // Tratar erro ou valor padrão
    throw invalid_argument("Métrica inválida: " + str);
}

int main() {
    std::string linha;
    Sistema sistema;
    int w=0;
    bool w_definido = false;

    while (std::getline(std::cin, linha)) {
        std::stringstream ss(linha);
        char tipo;
        if (!(ss >> tipo)) continue;

        if (tipo == 'M') {
            if(!(ss >> w)){
                continue;
            }
            w_definido = true;
            string metrica;
            while(ss>>metrica){
                try {
                    Metrica m = stringParaMetrica(metrica);
                    if(m==RET){
                        sistema.set_ret(true);
                    } else if(m==AVGRET){
                        sistema.set_avgret(true);
                    } else if(m==STAB){
                        sistema.set_stab(true);
                    } else if(m==CONS){
                        sistema.set_cons(true);
                    }
                } catch (const invalid_argument& e) {
                    continue;
                }
            }
        } else if (tipo == 'A') {
            int id;
            if(!(ss >> id)){
                continue;
            }
            if(!w_definido){
                continue;
            }
                Acao acao = Acao(id, w);
                sistema.adicionar_acao(acao);
        } else if (tipo == 'U') {
            int id;
            if(!(ss >> id)){
                continue;
            }
            Cliente cliente = Cliente(id);
            sistema.adicionar_cliente(cliente);
        } else if (tipo == 'P') {
            int id_acao;
            double preco;
            if(!(ss >> id_acao >> preco)){
                continue;
            }
            try {
                sistema.buscar_acao(id_acao).adicionar_cotacao(preco);
            } catch (const std::runtime_error& e) {
                continue;
            }

        } else if (tipo == 'B') {
            int id_cliente;
            int id_acao;
            if(!(ss >> id_cliente >> id_acao)){
                continue;
            }
            try {
                sistema.buscar_cliente(id_cliente).adicionar_acao(id_acao);
            } catch (const std::runtime_error& e) {
                continue;
            }
        } else if (tipo == 'V') {
            int id_cliente;
            int id_acao;
            if(!(ss >> id_cliente >> id_acao)){
                continue;
            }
            try {
                sistema.buscar_cliente(id_cliente).remover_acao(id_acao);
            } catch (const std::runtime_error& e) {
                continue;
            }
        } else if (tipo == 'Q') {
            int id_consulta;
            int id_cliente;
            int n;
            int qnt_metricas;
            if(!(ss >> id_consulta >> id_cliente >> n >> qnt_metricas)){
                continue;
            }
            if (qnt_metricas <= 0 || n <= 0){
                continue;
            }
            Metrica* metricas = new Metrica[qnt_metricas];
            double* pesos = new double[qnt_metricas];
            string metrica;

            for(int i=0; i<qnt_metricas; i++){
                if(!(ss >> metrica >> pesos[i])){
                    qnt_metricas = i;
                    break;
                }
                try {
                    metricas[i] = stringParaMetrica(metrica);
                } catch (const invalid_argument&) {
                    qnt_metricas = i;
                    break;
                }
            } 
            if (qnt_metricas == 0) {
                delete[] metricas;
                delete[] pesos;
                continue;
            }
            try {
                sistema.ordenar_acoes_cliente(
                    sistema.buscar_cliente(id_cliente),
                    metricas, pesos, qnt_metricas, n, id_consulta
                );
            } catch (const std::runtime_error& e) {
                delete[] metricas;
                delete[] pesos;
                continue;
            }
        delete[] metricas;
        delete[] pesos;
        } else {
            //std::cout << "Entrada invalida\n";
        }
    }

    return 0;
}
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
    std::ifstream arquivo("dados.txt");
    std::string linha;

    if (!arquivo.is_open()) {
        std::cout << "Erro ao abrir o arquivo\n";
        return 1;
    }

    Sistema sistema;
    int w;

    while (std::getline(arquivo, linha)) {
        std::stringstream ss(linha);
        char tipo;
        ss >> tipo;

        if (tipo == 'M') {
            ss >> w;
            string metrica;
            while(ss>>metrica){
                if(stringParaMetrica(metrica)==RET){
                    sistema.set_ret(true);
                }else if(stringParaMetrica(metrica)==AVGRET){
                    sistema.set_avgret(true);
                }else if(stringParaMetrica(metrica)==STAB){
                    sistema.set_stab(true);
                }else if(stringParaMetrica(metrica)==CONS){
                    sistema.set_cons(true);
                }
            }
        } else if (tipo == 'A') {
            int id;
            ss >> id;
            Acao acao = Acao(id, w);
            sistema.adicionar_acao(acao);
        } else if (tipo == 'U') {
            int id;
            ss >> id;
            Cliente cliente = Cliente(id);
            sistema.adicionar_cliente(cliente);
        } else if (tipo == 'P') {
            int id_acao;
            double preco;
            ss >> id_acao;
            ss >> preco;
            sistema.buscar_acao
            (id_acao).adicionar_cotacao(preco);

        } else if (tipo == 'B') {
            int id_cliente;
            int id_acao;
            ss >> id_cliente;
            ss >> id_acao;
            sistema.buscar_cliente(id_cliente).adicionar_acao(id_acao);
        } else if (tipo == 'V') {
            int id_cliente;
            int id_acao;
            ss >> id_cliente;
            ss >> id_acao;
            sistema.buscar_cliente(id_cliente).remover_acao(id_acao);
        } else if (tipo == 'Q') {
            int id_consulta;
            ss >> id_consulta;
            int id_cliente;
            ss >> id_cliente;
            int n;
            ss >> n;
            int qnt_metricas;
            ss >> qnt_metricas;
            Metrica* metricas = new Metrica[qnt_metricas];
            double* pesos = new double[qnt_metricas];
            string metrica;

            for(int i=0; i<qnt_metricas; i++){
                ss >> metrica;
                metricas[i]= stringParaMetrica(metrica);
                ss >> pesos[i];
            }
        sistema.ordenar_acoes_cliente(sistema.buscar_cliente(id_cliente), metricas, pesos, qnt_metricas, n, id_consulta);
        
        } else {
            std::cout << "Entrada invalida\n";
        }
    }

    arquivo.close();
    return 0;
}
#ifndef SISTEMA_HPP
#define SISTEMA_HPP
#include "Acao.hpp"
#include "Cliente.hpp"
#include <string>
#include "Metrica.hpp"
class Sistema {
    private:
        Acao* acoes;
        Cliente* clientes;
        int quantidade_acoes;
        int quantidade_clientes;
        bool ret, avgret, stab, cons;
    public:
        Sistema();
        ~Sistema();

        void set_ret(bool b);
        void set_avgret(bool b);
        void set_stab(bool b);
        void set_cons(bool b);

        int get_qnt_clientes();
        int get_qnt_acoes();

        void merge(int* ids_acoes, double* valores, int inicio, int meio, int fim);
        void merge_sort(int* ids_acoes, double* valores, int inicio, int fim);

        int* ordenar_acoes_cliente(Cliente& cliente, Metrica* metricas, double* pesos, int qnt_metricas, int n, int id_consulta);
        int* ordenar_acoes_RET();
        int* ordenar_acoes_AVGRET();
        int* ordenar_acoes_STAB();
        int* ordenar_acoes_CONS();

        void adicionar_acao(Acao acao);
        void adicionar_cliente(Cliente cliente);

        Acao& buscar_acao(int id);
        Cliente& buscar_cliente(int id);
        
};

#endif
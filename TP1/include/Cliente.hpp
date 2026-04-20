#ifndef CLIENTE_HPP
#define CLIENTE_HPP
class Cliente {
    private: 
        int id;
        int* carteira;
        int tamanho;

    public: 
        Cliente();
        Cliente(int id);
        Cliente(const Cliente& outro);
        Cliente& operator=(const Cliente& outro);
        ~Cliente();

        int get_id()const;
        int get_tamanho()const;
        const int* get_carteira()const;
        
        void remover_acao(int id_acao);
        void adicionar_acao(int id_acao);
        int retornar_indice_acao(int id_acao)const;



};

#endif
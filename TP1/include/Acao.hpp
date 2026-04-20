#ifndef ACAO_HPP
#define ACAO_HPP
class Acao {
    private:
        int id;
        int tamanho;//após w cotações tamanho = capacidade
        int capacidade;//w
        double* cotacoes;

    public:
        Acao(int id, int w);
        Acao();
        Acao(const Acao& outra);
        Acao& operator=(const Acao& outra);
        ~Acao();
        
        int get_id()const;
        int get_tamanho()const;
        int get_capacidade()const;
        const double* get_cotacoes()const;

        void adicionar_cotacao(double preco);

        double calcular_RET();
        double calcular_AVGRET();
        double calcular_STAB();
        double calcular_CONS();
        double calcular_VOL();
};

#endif
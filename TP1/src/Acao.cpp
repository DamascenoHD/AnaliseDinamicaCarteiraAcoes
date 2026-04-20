#include "Acao.hpp"
#include <cmath>
Acao::Acao(int id, int w){
    this->id = id;
    this->capacidade = w;
    this->tamanho = 0; 
    this->cotacoes = new double[w];
    
}

Acao::Acao(){
    this->id = 0;
    this->capacidade = 1;
    this->tamanho = 0; 
    this->cotacoes = new double[1];
}

Acao::Acao(const Acao& outra) {
    id = outra.id;
    tamanho = outra.tamanho;
    capacidade = outra.capacidade;

    if (outra.cotacoes != nullptr) {
        cotacoes = new double[capacidade];
        for (int i = 0; i < tamanho; i++) {
            cotacoes[i] = outra.cotacoes[i];
        }
    } else {
        cotacoes = nullptr;
    }
}

Acao& Acao::operator=(const Acao& outra) {
    if (this == &outra) return *this;

    delete[] cotacoes;

    id = outra.id;
    tamanho = outra.tamanho;
    capacidade = outra.capacidade;

    if (outra.cotacoes != nullptr) {
        cotacoes = new double[capacidade];
        for (int i = 0; i < tamanho; i++) {
            cotacoes[i] = outra.cotacoes[i];
        }
    } else {
        cotacoes = nullptr;
    }

    return *this;
}
Acao::~Acao(){
    delete[] cotacoes;
}
int Acao::get_id()const{
    return id;
}
int Acao::get_tamanho()const{
    return tamanho;
}
int Acao::get_capacidade()const{
    return capacidade;
}

const double* Acao::get_cotacoes()const{
    return cotacoes;
}

void Acao::adicionar_cotacao(double preco){
    if(tamanho < capacidade){
        cotacoes[tamanho] = preco;
        tamanho++;
        return;
    }else{
        for(int i = 1; i<capacidade; i++){
            cotacoes[i-1] = cotacoes[i];
        }
        cotacoes[capacidade-1] = preco;
    }
}

double Acao::calcular_RET(){
    if(tamanho<2)
        return 0;
    else
        return cotacoes[tamanho-1]/cotacoes[0]-1;
}
double Acao::calcular_AVGRET(){
    if (tamanho < 2)
     return 0;
    double avgret = 0;
    for(int i=1; i<tamanho; i++){
        avgret += cotacoes[i]/cotacoes[i-1]-1;
    }
    return avgret/(tamanho-1);
}

double Acao::calcular_VOL(){
    if(tamanho<2)
        return 0;
    double r1 = 0;
    double r2 = calcular_AVGRET();
    double vol = 0;
    for(int i=1; i<tamanho; i++){
        r1 = cotacoes[i]/cotacoes[i-1]-1;
        vol += pow(r1-r2,2);
    }
    vol /= (tamanho-1);
    vol = sqrt(vol);
    return vol;
}

double Acao::calcular_STAB(){
    return 1.0/(1.0+calcular_VOL());
}
double Acao::calcular_CONS(){
    if(tamanho<2)
        return 0;
    double cons = 0;
    for(int i=1; i<tamanho; i++){
        if(cotacoes[i]/cotacoes[i-1]-1>0)
        cons++;
    }
    cons /= (tamanho-1);
    return cons;
}




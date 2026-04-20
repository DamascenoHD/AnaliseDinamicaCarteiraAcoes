#include "Cliente.hpp"

Cliente::Cliente(){
    this->id =0;
    this->tamanho = 0;
    this->carteira = nullptr;

}
Cliente::Cliente(int id){
    this->id = id;
    this->tamanho = 0;
    this->carteira = nullptr;

}

Cliente::Cliente(const Cliente& outro) {
    id = outro.id;
    tamanho = outro.tamanho;

    if (outro.carteira != nullptr && tamanho > 0) {
        carteira = new int[tamanho];
        for (int i = 0; i < tamanho; i++) {
            carteira[i] = outro.carteira[i];
        }
    } else {
        carteira = nullptr;
        tamanho = 0;
    }
}

Cliente& Cliente::operator=(const Cliente& outro) {
    if (this == &outro) return *this;

    delete[] carteira;

    id = outro.id;
    tamanho = outro.tamanho;

    if (outro.carteira != nullptr && tamanho > 0) {
        carteira = new int[tamanho];
        for (int i = 0; i < tamanho; i++) {
            carteira[i] = outro.carteira[i];
        }
    } else {
        carteira = nullptr;
        tamanho = 0;
    }

    return *this;
}
Cliente::~Cliente(){
    delete[] carteira;
}

int Cliente::get_id()const{
    return id;
}

int Cliente::get_tamanho()const{
    return tamanho;
}

const int* Cliente::get_carteira()const{
    return carteira;
}

int Cliente::retornar_indice_acao(int id_acao)const{
    for(int i=0; i<tamanho; i++){//O(n) no pior caso e O(1) no melhor
        if(carteira[i]==id_acao)
            return i;
    }
    return -1;
}

void Cliente::remover_acao(int id_acao){
    int i = retornar_indice_acao(id_acao);
    if(i==-1)
        return; //id inválido
    for(int j=i; j<tamanho-1; j++){
    carteira[j] = carteira[j+1];//preserva a ordem, O(n) no pior caso e O(1) no melhor
    }
    tamanho--;
}
    
void Cliente::adicionar_acao(int id_acao){
    int* nova_carteira = new int[tamanho+1];
    for(int i=0; i<tamanho; i++){
        nova_carteira[i] = carteira[i];
    }
    nova_carteira[tamanho] = id_acao;
    delete[] carteira;
    carteira = nova_carteira;
    tamanho++;
}

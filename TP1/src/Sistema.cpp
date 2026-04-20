#include "Sistema.hpp"
#include "Acao.hpp"
#include <string>
#include <iostream>
#include <iomanip>

using namespace std;
Sistema::Sistema(){
    this->acoes = nullptr;
    this->clientes = nullptr;
    this->quantidade_acoes = 0;
    this->quantidade_clientes = 0;
    this->avgret = false;
    this->ret = false;
    this->stab = false;
    this->cons = false;

}
Sistema::~Sistema(){
    delete[] acoes;
    delete[] clientes;
}

void Sistema::set_ret(bool b){
    ret = b;
}
void Sistema::set_avgret(bool b){
    avgret = b;
}
void Sistema::set_stab(bool b){
    stab = b;
}
void Sistema::set_cons(bool b){
    cons = b;
}

int Sistema::get_qnt_clientes(){
    return quantidade_clientes;
}
int Sistema::get_qnt_acoes(){
    return quantidade_acoes;
}

void Sistema::merge(int* ids_acoes, double* valores, int inicio,int meio, int fim){
    int n1 = meio - inicio +1;
    int n2 = fim - meio;

    int* esquerda = new int[n1];
    int* direita = new int[n2];

    for(int i=0; i<n1; i++)
        esquerda[i] = ids_acoes[inicio+i];
    for(int j = 0; j< n2; j++)
        direita[j] = ids_acoes[meio+1+j];

    int i=0, j=0, k=inicio;
    while((i<n1) && (j< n2)){
        if((valores[esquerda[i]]<valores[direita[j]])|| ((esquerda[i]>direita[j])&&valores[esquerda[i]]==valores[direita[j]])){
            ids_acoes[k] = esquerda[i];
            i++;
        }else{
            ids_acoes[k]=direita[j];
            j++;
        }
        k++;
        }
    
    while(i<n1){
        ids_acoes[k] = esquerda[i];
        i++;
        k++;
    }
    while(j<n2){
        ids_acoes[k] = direita[j];
        j++;
        k++;
    }

    delete[] esquerda;
    delete[] direita;
}

void Sistema::merge_sort(int* ids_acoes, double* valores, int inicio, int fim){
    if(inicio < fim){
        int meio = inicio + (fim - inicio)/2;
        merge_sort(ids_acoes, valores, inicio, meio);
        merge_sort(ids_acoes, valores, meio+1, fim);
        merge(ids_acoes, valores, inicio, meio, fim);
    }
}

int* Sistema::ordenar_acoes_AVGRET(){
    int* ordenar = new int[quantidade_acoes];
    double* valores = new double[quantidade_acoes];
    for(int i=0; i<quantidade_acoes; i++){
        ordenar[i] = i;
        valores[i] = acoes[i].calcular_AVGRET();
    }
    if(quantidade_acoes>0)//evita problema mas é bom tratar
        merge_sort(ordenar, valores, 0, quantidade_acoes-1);
    delete[] valores;
    return ordenar;
}

int* Sistema::ordenar_acoes_CONS(){
    int* ordenar = new int[quantidade_acoes];
    double* valores = new double[quantidade_acoes];
    for(int i=0; i<quantidade_acoes; i++){
        ordenar[i] = i;
        valores[i] = acoes[i].calcular_CONS();
    }
    if(quantidade_acoes>0)//evita problema mas é bom tratar
        merge_sort(ordenar, valores, 0, quantidade_acoes-1);
    delete[] valores;
    return ordenar;
}

int* Sistema::ordenar_acoes_RET(){
    int* ordenar = new int[quantidade_acoes];
    double* valores = new double[quantidade_acoes];
    for(int i=0; i<quantidade_acoes; i++){
        ordenar[i] = i;
        valores[i] = acoes[i].calcular_RET();
    }
    if(quantidade_acoes>0)//evita problema mas é bom tratar
        merge_sort(ordenar, valores, 0, quantidade_acoes-1);
    delete[] valores;
    return ordenar;
}

int* Sistema::ordenar_acoes_STAB(){
    int* ordenar = new int[quantidade_acoes];
    double* valores = new double[quantidade_acoes];
    for(int i=0; i<quantidade_acoes; i++){
        ordenar[i] = i;
        valores[i] = acoes[i].calcular_STAB();
    }
    if(quantidade_acoes>0)//evita problema mas é bom tratar
        merge_sort(ordenar, valores, 0, quantidade_acoes-1);
    delete[] valores;
    return ordenar;
}

int* Sistema::ordenar_acoes_cliente(Cliente& cliente, Metrica* metricas, double* pesos, int qnt_metricas, int n, int id_consulta){
    double* pontos = new double[quantidade_acoes];
    for(int i=0; i<quantidade_acoes; i++){
        pontos[i]=0;
    }
    for(int i=0; i<qnt_metricas; i++){
        int* acoes_ordenadas = nullptr;
        switch (metricas[i]){
        case RET:
            acoes_ordenadas = ordenar_acoes_RET();
            break;
        case AVGRET:
            acoes_ordenadas = ordenar_acoes_AVGRET();
            break;
        case CONS:
            acoes_ordenadas = ordenar_acoes_CONS();
            break;
        case STAB:
            acoes_ordenadas = ordenar_acoes_STAB();
            break;
        default:
            continue;
        }
        for(int j=0; j<quantidade_acoes; j++){
            int id = acoes_ordenadas[j];
            pontos[id] += (j+1)*pesos[i];
        }
        delete[] acoes_ordenadas;
    }
    int* copia_carteira = new int[cliente.get_tamanho()];
    for(int i=0; i<cliente.get_tamanho(); i++){
        copia_carteira[i] = cliente.get_carteira()[i];
    }
    int tamanho_carteira = cliente.get_tamanho();
    if(tamanho_carteira>0)
        merge_sort(copia_carteira, pontos, 0, tamanho_carteira-1);
    //imprimindo n melhores
    int limite = (n > tamanho_carteira) ? tamanho_carteira : n;
    int pos_melhor=0;
    for(int i = tamanho_carteira-1; i>(tamanho_carteira-1-limite); i--){
        cout <<fixed << setprecision(2)<< "R " << id_consulta << " " << "M " << pos_melhor << " " << copia_carteira[i] << " " << pontos[copia_carteira[i]] << endl;
        pos_melhor++;
        }
    //imprimindo n piores
    for(int i=0; i<limite; i++){
       cout <<fixed << setprecision(2)<< "R " << id_consulta << " " << "P " << i << " " << copia_carteira[i] << " " << pontos[copia_carteira[i]] << endl; 
    }
    delete[] pontos;
    return copia_carteira;    
}

void Sistema::adicionar_acao(Acao acao){
    Acao* novo_acoes = new Acao[quantidade_acoes+1];
    for(int i = 0; i<quantidade_acoes; i++){
        novo_acoes[i] = acoes[i];
    }
    novo_acoes[quantidade_acoes] = acao;
    delete[] acoes;
    acoes = novo_acoes;
    quantidade_acoes++;
}

void Sistema::adicionar_cliente(Cliente cliente){
    Cliente* novo_clientes = new Cliente[quantidade_clientes+1];
    for(int i=0; i<quantidade_clientes; i++){
        novo_clientes[i] = clientes[i];
    }
    novo_clientes[quantidade_clientes] = cliente;
    delete[] clientes;
    clientes = novo_clientes;
    quantidade_clientes++;
}
Acao& Sistema::buscar_acao(int id){
    for(int i=0; i<quantidade_acoes; i++){
        if(acoes[i].get_id()==id)
            return acoes[i];
    }
    throw std::runtime_error("Acao não encontrada");
}
Cliente& Sistema::buscar_cliente(int id){
    for(int i = 0; i < quantidade_clientes; i++){
        if(clientes[i].get_id() == id)
            return clientes[i];
    }
    throw std::runtime_error("Cliente não encontrado");
}

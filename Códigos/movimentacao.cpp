
enum DIRECAO{
	ESQUERDA,
	DIREITA,
	CIMA,
	BAIXO
};



// BASICAMENTE ESSA FUNCAO VERIFICA SE O LADO PARA QUAL ESTÁ ANDANDO TEM UMA PAREDE OU NAO, RETORNA FALSE, SE TEM , RETORNA TRUE SE NÃO;
bool can_move(char mapa[27][29], int x, int y, DIRECAO dir){
	
	if(dir == CIMA) return mapa[y-1][x] != '1';
	if(dir == BAIXO) return mapa[y+1][x] != '1';
	
	if(dir == ESQUERDA) 
		if(x == 0) return true;
		else return mapa[y][x-1] != '1';
	if(dir == DIREITA)
		if(x == 27) return true;
		else return mapa[y][x+1] != '1';
	
	return false;
	
}

// FUNCAO DE MOVER , TEM O OPERADOR DE REFERENCIA POIS MUDA A VARIAVEL DIRETAMENTE;
void move(int &x, int &y, DIRECAO dir){
	
	if (dir == CIMA)    y--;
    if (dir == BAIXO)   y++;
    
    if (dir == ESQUERDA) {
        if (x == 0) x = 27; // TÚNEL;
        else x--;
    }
    if (dir == DIREITA) {
        if (x == 27) x = 0; // TÚNEL;
        else x++;
    } 
	
	
}

// FANTASMAS

DIRECAO obter_oposta(DIRECAO dir){ // OBTEM A DIRECAO OPOSTA DO FANTASMA( A QUE ELE NAO PODE VOLTAR)
	
	if(dir == CIMA)  return BAIXO;
	if(dir == BAIXO) return CIMA;
	if(dir == ESQUERDA) return DIREITA;
	if(dir == DIREITA) return ESQUERDA;
	return CIMA;
}

void vagando_direcao(char mapa[27][29], int x, int y, DIRECAO &diratual){ // GUARDA TODAS AS OPCOES DE  POSSIBILIDADE DE ANDAR EM UMA "SACOLA", E DEPOIS SORTEIA APENAS AS DIRECOES QUE PODEM SER 'ANDADAS';
	DIRECAO opcoes[4];
	int quantidade = 0;
	DIRECAO oposta = obter_oposta(diratual);
	
	bool porta = (y == 10 && (x == 13 || x == 14));
	
	if(can_move(mapa,x,y, CIMA) && (CIMA != oposta)){ // VERIFICA SE PODE ANDAR E SE NÃO É A OPOSTA
	   opcoes[quantidade] =  CIMA;
	   quantidade++;	
	}
	if(can_move(mapa,x,y, BAIXO) && (BAIXO != oposta) && (!porta)){
	   opcoes[quantidade] =  BAIXO;
	   quantidade++;	
	}
	if(can_move(mapa,x,y, ESQUERDA) && (ESQUERDA != oposta)){
	   opcoes[quantidade] =  ESQUERDA;
	   quantidade++;	
	}
	if(can_move(mapa,x,y, DIREITA) && (DIREITA != oposta)){
	   opcoes[quantidade] =  DIREITA;
	   quantidade++;	
	}
	
	if(quantidade > 0){
		int sorteio = rand() % quantidade; // FAZ O SORTEIO PARA QUAL DIRECAO IR;
		diratual = opcoes[sorteio];
	}
	else{ // SE TIVER NUM BECO SEM SAIDA, A UNICA DIRECAO É A OPOSTA;
		diratual = oposta;
		
	}	
}

// FUNCAO DE DIRECAO PARA OS PERSEGUIDORES
void cacando_direcao(char mapa[27][29], int x, int y, DIRECAO &diratual, int xalvo, int yalvo){ 
	DIRECAO opcoes[4];
	int quantidade = 0;
	int distancia;
	int menor = 999999;
	DIRECAO dirproposta;
	DIRECAO oposta = obter_oposta(diratual); // NAO PODE VOLTAR PRA TRÁS
	
	bool porta = (y == 10 && (x == 13 || x == 14));
	
	if(can_move(mapa,x,y, CIMA) && (CIMA != oposta)){
	   opcoes[quantidade] =  CIMA;
	   quantidade++;	
	}
	if(can_move(mapa,x,y, BAIXO) && (BAIXO != oposta) && (!porta)){
	   opcoes[quantidade] =  BAIXO;
	   quantidade++;	
	}
	if(can_move(mapa,x,y, ESQUERDA) && (ESQUERDA != oposta)){
	   opcoes[quantidade] =  ESQUERDA;
	   quantidade++;	
	}
	if(can_move(mapa,x,y, DIREITA) && (DIREITA != oposta)){
	   opcoes[quantidade] =  DIREITA;
	   quantidade++;	
	}
	
	if(quantidade > 0){ // DE T0DAS AS POSICOES QUE O FANTASMA PODE IR , ELE CALCULA POR DISTANCIA EUCLIDIANA, A QUE TEM MENOR DISTANCIA ENTRE O FANTASMA E O PACMAN
		for(int i= 0; i < quantidade; i++){
			int proximox = x;
			int proximoy = y;
			
			if (opcoes[i] == CIMA) proximoy--;
            else if (opcoes[i] == BAIXO) proximoy++;
            else if (opcoes[i] == ESQUERDA) proximox--;
            else if (opcoes[i] == DIREITA) proximox++;
            
			distancia = (xalvo - proximox)*(xalvo - proximox) +(yalvo - proximoy)*(yalvo - proximoy);
			if(distancia < menor){
				dirproposta = opcoes[i];
				menor = distancia;
			}
		}
		diratual = dirproposta;
	}else{ // SE TIVER NUM BECO SEM SAIDA, A UNICA DIRECAO É A OPOSTA;
		diratual = oposta;
		
	}
	
}

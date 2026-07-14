#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include "movimentacao.h"
#include <time.h>
#include <optional>

char mapa[26][29] = { 
    "1111111111111111111111111111", // 0
    "1000000000000110000000000001", // 1
    "1011110111110110111110111101", // 2
    "1011110111110110111110111101", // 3
    "1000000000000000000000000001", // 4
    "1011110110111111110110111101", // 5
    "1011110110111111110110111101", // 6
    "1000000110000110000110000001", // 7
    "1111110111112112111110111111", // 8
    "1111110111112112111110111111", // 9
    "1111110112222222222110111111", // 10
    "1111110112111221112110111111", // 11
    "1111110112122222212110111111", // 12 
    "2222220222122222212220222222", // 13 tunel
    "1111110112111111112110111111", // 14 
    "1111110112222222222110111111", // 15 
    "1111110112111111112110111111", // 16 
    "1111110112111111112110111111", // 17 
    "1000000110000110000110000001", // 18 
    "1011110110111111110110111101", // 19
    "1011110110111111110110111101", // 20
    "1000000000000000000000000001", // 21
    "1011110111110110111110111101", // 22
    "1011110111110110111110111101", // 23
    "1000000000000110000000000001", // 24
    "1111111111111111111111111111"  // 25 
};

const char mapa_backup[26][29] = { 
    "1111111111111111111111111111", // 0
    "1000000000000110000000000001", // 1
    "1011110111110110111110111101", // 2
    "1011110111110110111110111101", // 3
    "1000000000000000000000000001", // 4
    "1011110110111111110110111101", // 5
    "1011110110111111110110111101", // 6
    "1000000110000110000110000001", // 7
    "1111110111112112111110111111", // 8
    "1111110111112112111110111111", // 9
    "1111110112222222222110111111", // 10
    "1111110112111221112110111111", // 11
    "1111110112122222212110111111", // 12 
    "2222220222122222212220222222", // 13 tunel
    "1111110112111111112110111111", // 14 
    "1111110112222222222110111111", // 15 
    "1111110112111111112110111111", // 16 
    "1111110112111111112110111111", // 17 
    "1000000110000110000110000001", // 18 
    "1011110110111111110110111101", // 19
    "1011110110111111110110111101", // 20
    "1000000000000000000000000001", // 21
    "1011110111110110111110111101", // 22
    "1011110111110110111110111101", // 23
    "1000000000000110000000000001", // 24
    "1111111111111111111111111111"  // 25 
};

// CONSTANTES 
const float TAMANHO_BLOCO = 24.f; 
const float ALTURA_BARRA = 48.f;
const float LARGURA_JOGO = 28 * TAMANHO_BLOCO;                  
const float ALTURA_JOGO  = 26 * TAMANHO_BLOCO + ALTURA_BARRA; 

const float LARGURA_TELA_NOVA = 1500.f; 
const float ALTURA_TELA_NOVA  = 720.f;

const float OFFSET_X = (LARGURA_TELA_NOVA - LARGURA_JOGO) / 2.f;  
const float OFFSET_Y = (ALTURA_TELA_NOVA - ALTURA_JOGO) / 2.f;

// POSICAO MADELINE E DIRECAO DE MOVIMENTO
struct Madeline {
    int posy = 15; 
    int posx = 13;
    int posx_ant, posy_ant;
    
    bool cima = false;
    bool baixo = false;
    bool esq = false;
    bool dir = false;
    bool olhaesquerda = false;
    bool framepasso = false;
    char dirAtual;
};
Madeline jogador;
Madeline jogador_backup;

// PONTUACAO 
int pontuacao = 0;

// PREPARAÇÃO PARA A TELA DE VITÓRIA / DERROTA
bool ganhoujogo = false;
bool perdeujogo = false;
int fadevitoria = 0;
bool morangofinalspawnado = false;

// TELA DE INICIO
bool entrounojogo = false;
int fadeinicio = 255;

// FANTASMAS
bool modoCACANDO = true;
enum estadofantasmas {
    SAINDO_DA_CASA,
    VAGANDO,
    CACANDO
};

struct Fantasmas {
    int posx, posy; 
    estadofantasmas estado; 
    DIRECAO direcaof;
    int atrasosaida;
    int posx_ant, posy_ant;
};

int main() {
    
    srand(time(NULL));

    sf::RenderWindow window(sf::VideoMode({(unsigned int)LARGURA_TELA_NOVA, (unsigned int)ALTURA_TELA_NOVA}), "PACMAN CELESTE", sf::Style::Titlebar | sf::Style::Close);
    
    // CARREGAMENTO DE FONTES E TEXTOS
    sf::Font fonte;
    if(!fonte.openFromFile("Renogare-Regular.otf")){
        std::cout << "Erro ao carregar a fonte\n";
        return 0;   
    }
    
    sf::Text textopontuacao{fonte};
    textopontuacao.setCharacterSize(22);
    textopontuacao.setFillColor(sf::Color::White);
    textopontuacao.setPosition({15.f, 12.f});
    textopontuacao.setStyle(sf::Text::Bold);

    // CARREGAMENTO DE ÁUDIO
    sf::Music musicajogo("soundtrackgame.mp3");
    musicajogo.setLooping(true);
    musicajogo.play();
    
    sf::Music musicaperdeu("perdeujogo.mp3");
    musicaperdeu.setLooping(true);
    
    sf::Music musicavitoria("musicavitoria.mp3");
    musicavitoria.setLooping(true);
    
    sf::Music musicaansiosa("tensao.mp3");
    musicaansiosa.setLooping(true);
    
    
    sf::SoundBuffer bufferMorango;
    if (!bufferMorango.loadFromFile("morangosoundd.mp3")) {
        std::cout << "Erro ao carregar o som do morango\n";
        return 0;
    }
    sf::Sound somMorango{bufferMorango};

    // CARREGAMENTO DE TEXTURAS E SPRITES (CENÁRIO E ITENS)

    // PAREDES
    sf::Texture texturaparede;
    if(!texturaparede.loadFromFile("parede6.png")){
        std::cout << "Erro ao carregar o sprite da parede\n";
        return 0;
    };
    sf::Sprite spriteparede{texturaparede};
    
    // FUNDO DO JOGO
    sf::Texture texturafundo;
    if(!texturafundo.loadFromFile("fundo2.jpg")){
        std::cout << "Erro ao carregar o sprite do fundo\n";
        return 0;
    }
    sf::Sprite spritefundo{texturafundo};
    spritefundo.setScale({ LARGURA_JOGO / (float)texturafundo.getSize().x, (26.f * TAMANHO_BLOCO) / (float)texturafundo.getSize().y});
    
    // MOLDURA
    sf::Texture texturamoldura;
    if(!texturamoldura.loadFromFile("fundomoldura.jpg")){
        std::cout << "Erro ao carregar o sprite da moldura\n";
        return 0;
    }
    sf::Sprite spritemoldura{texturamoldura};
    spritemoldura.setScale({LARGURA_TELA_NOVA / (float)texturamoldura.getSize().x, ALTURA_TELA_NOVA / (float)texturamoldura.getSize().y});
    
    // MORANGOS
    sf::Texture texturamorango;
    if(!texturamorango.loadFromFile("morango.png")){
        std::cout << "Erro ao carregar o sprite do morango\n";
        return 0;
    }
    sf::Sprite spritemorango{texturamorango};
    spritemorango.setScale({0.8f, 0.8f});
    
    sf::Texture texturamorangao;
	if(!texturamorangao.loadFromFile("morangao.png")){
		std::cout << "Erro ao carregar o sprite do morangao\n";
		return 0;
	}; 
	sf::Sprite spritemorangao{texturamorangao};
	spritemorangao.setScale({0.8f, 0.8f});


    // TELAS (INICIO, VITORIA, DERROTA)
    sf::Texture texturainicio, texturavitoria, texturaderrota;
    if(!texturainicio.loadFromFile("telainicial.png") || !texturavitoria.loadFromFile("vitoria.png") || !texturaderrota.loadFromFile("derrota.png")){
        std::cout << "Erro ao carregar os sprites das telas\n";
        return 0;
    }
    sf::Sprite spriteinicio{texturainicio};
    spriteinicio.setScale({LARGURA_TELA_NOVA / (float)texturainicio.getSize().x, ALTURA_TELA_NOVA / texturainicio.getSize().y});
    
    sf::Sprite spritevitoria{texturavitoria};
    spritevitoria.setScale({LARGURA_TELA_NOVA / (float)texturavitoria.getSize().x, ALTURA_TELA_NOVA / (float)texturavitoria.getSize().y});
    
    sf::Sprite spritederrota{texturaderrota};
    spritederrota.setScale({LARGURA_TELA_NOVA / (float)texturaderrota.getSize().x, ALTURA_TELA_NOVA / texturaderrota.getSize().y});

    // CARREGAMENTO E CONFIGURAÇÃO DA MADELINE
    sf::Image madesqimg, maddirimg, madstopdirimg, madstopesqimg;
    sf::Texture madesq, maddir, madstopdir, madstopesq;
    
    // NECESSITA COLOCAR EM IMAGEM PRIMEIRO PARA RETIRAR O FUNDO MAGENTA DO SPRITE
    if (!madesqimg.loadFromFile("madeline_walk0.bmp") || !maddirimg.loadFromFile("madeline_walk1.bmp") || 
        !madstopdirimg.loadFromFile("madeline_stop1.bmp") || !madstopesqimg.loadFromFile("madeline_stop0.bmp")) {
        return 1;
    }
    
    madesqimg.createMaskFromColor(sf::Color(0xff,0x00,0xdc));
    maddirimg.createMaskFromColor(sf::Color(0xff,0x00,0xdc));
    madstopdirimg.createMaskFromColor(sf::Color(0xff,0x00,0xdc));
    madstopesqimg.createMaskFromColor(sf::Color(0xff,0x00,0xdc));
    
    if (!madesq.loadFromImage(madesqimg) || !maddir.loadFromImage(maddirimg) || 
        !madstopdir.loadFromImage(madstopdirimg) || !madstopesq.loadFromImage(madstopesqimg)) {
        return 1;
    }
	
	// COMEÇA OLHANDO PARADA OLHANDO PARA A DIREITA
    sf::Sprite spritemadeline{madstopdir};

    // CARREGAMENTO E CONFIGURAÇÃO DOS FANTASMAS
    sf::Texture texturafantasma;
    if(!texturafantasma.loadFromFile("predator00.png")){
        std::cout << "Erro ao carregar o sprite do fantasma\n";
        return 0;
    }
    
    Fantasmas fantasmas[4];
    sf::Sprite spritesFantasmas[4] = {
        sf::Sprite(texturafantasma),
        sf::Sprite(texturafantasma),
        sf::Sprite(texturafantasma),
        sf::Sprite(texturafantasma)
    };
    
    spritesFantasmas[0].setColor(sf::Color::Red);     // PERSEGUIDOR
    spritesFantasmas[1].setColor(sf::Color::Blue);
    spritesFantasmas[2].setColor(sf::Color::Yellow);  // PERSEGUIDOR
    spritesFantasmas[3].setColor(sf::Color::Magenta);
    
    fantasmas[0].posx = 13; fantasmas[0].posy = 12;
    fantasmas[1].posx = 14; fantasmas[1].posy = 12;
    fantasmas[2].posx = 13; fantasmas[2].posy = 13;
    fantasmas[3].posx = 14; fantasmas[3].posy = 13;
    
    // CADA UM TEM UM TEMPO DE SAIDA DA CAIXA;
    for(int i = 0; i < 4; i++){
        fantasmas[i].estado = estadofantasmas::SAINDO_DA_CASA;
        fantasmas[i].atrasosaida = i * 4;
        fantasmas[i].direcaof = static_cast<DIRECAO>(rand() % 2);
    }

    // RELOGIOS
    sf::Clock clockmadeline;
    sf::Clock relogiofade;
    sf::Clock saidafantasmas;
    sf::Clock relogiocaca;
    
    // LOOP PRINCIPAL
    while(window.isOpen()){
        
        // CONTROLE DE ESTADOS GERAIS (VITORIA / FADES)
        if(pontuacao >= 208 && !morangofinalspawnado){
			morangofinalspawnado = true;
            
            mapa[12][13] = '3';
            
            musicajogo.stop();
            musicaansiosa.play();
        }
        
        // A TRANSPARENCIA DA IMAGEM DIMINUI A CADA 15 milisegundos   
        if(ganhoujogo || perdeujogo){
            if(relogiofade.getElapsedTime() > sf::milliseconds(15)){
                if(fadevitoria < 255){
                    fadevitoria += 3;
                    if(fadevitoria > 255) fadevitoria = 255;
                }
                relogiofade.restart();
            }
        }
        
        // AQUI A TRANSPARENCIA AUMENTA
        if(entrounojogo && fadeinicio > 0 ){
            if(relogiofade.getElapsedTime() > sf::milliseconds(15)){
                fadeinicio -= 3;
                if(fadeinicio < 0) fadeinicio = 0;
                relogiofade.restart();
            }
        }

        // EVENTOS
        while(const std::optional event = window.pollEvent()){
            
            if(event->is<sf::Event::Closed>()){
                window.close();
            }
            else if(perdeujogo || ganhoujogo){ // TENHO QUE JOGAR ISSO AQUI PRA CIMA, PRIMEIRO IF
				if(const auto* KeyPressedDerrota = event->getIf<sf::Event::KeyPressed>()){
					if(KeyPressedDerrota->scancode == sf::Keyboard::Scancode::Escape){
						window.close();
					}
					else if(KeyPressedDerrota->scancode == sf::Keyboard::Scancode::Enter){ // RESETA TODOS OS ESTADOS DO JOGO PARA O INICIAL;
						perdeujogo = false;
						ganhoujogo = false;
						morangofinalspawnado = false;
						musicaperdeu.stop();
						musicaansiosa.stop();
						musicavitoria.stop();
						fadevitoria = 0;
						pontuacao = 0;
						musicajogo.play();
						for(int i = 0; i < 26; i++)
							for(int j = 0 ; j < 28;j++)
								mapa[i][j] = mapa_backup[i][j];
							
						fantasmas[0].posx = 13; fantasmas[0].posy = 12;
						fantasmas[1].posx = 14; fantasmas[1].posy = 12;
						fantasmas[2].posx = 13; fantasmas[2].posy = 13;
						fantasmas[3].posx = 14; fantasmas[3].posy = 13;
						for(int i = 0; i < 4; i++){
							fantasmas[i].estado = estadofantasmas::SAINDO_DA_CASA;
							fantasmas[i].atrasosaida = i * 4;
							fantasmas[i].direcaof = static_cast<DIRECAO>(rand() % 2);
						}
						jogador = jogador_backup;
						clockmadeline.restart();
						relogiofade.restart();
						saidafantasmas.restart();
						relogiocaca.restart();
						relogiofade.restart();
					}
				}
			}
			else if(entrounojogo){
                if(const auto* KeyPressed = event->getIf<sf::Event::KeyPressed>()){
                    if(KeyPressed->scancode == sf::Keyboard::Scancode::Escape){
                        window.close();
                    }
                    else if(KeyPressed->scancode == sf::Keyboard::Scancode::Up){
                        jogador.cima = true;
                        jogador.esq = jogador.dir = jogador.baixo = false;
                    }
                    else if(KeyPressed->scancode == sf::Keyboard::Scancode::Down){
                        jogador.baixo = true;
                        jogador.esq = jogador.dir = jogador.cima= false;
                    }
                    else if(KeyPressed->scancode == sf::Keyboard::Scancode::Left){
                        jogador.esq = true;
                        jogador.dir = jogador.cima = jogador.baixo = false;
                    }
                    else if(KeyPressed->scancode == sf::Keyboard::Scancode::Right){
                        jogador.dir = true;
                        jogador.esq  = jogador.cima = jogador.baixo = false;
                    }
                }
            }
            else if(!entrounojogo){ // APERTE ENTER PARA COMEÇAR O JOGO
                if(const auto* KeyPressedInicio = event->getIf<sf::Event::KeyPressed>()){
                    if(KeyPressedInicio->scancode == sf::Keyboard::Scancode::Escape){
                        window.close();
                    }
                    else if(KeyPressedInicio->scancode == sf::Keyboard::Scancode::Enter) entrounojogo = true;   
                }
            }
        }
        
        // LOGICA MADELINE(PACMAN)
        if (clockmadeline.getElapsedTime() > sf::seconds(0.15) && entrounojogo && fadeinicio == 0) { 
            clockmadeline.restart();
            
            if(!ganhoujogo && !perdeujogo){
                // GUARDA A POSICAO ANTERIOR DA MADELINE
                jogador.posx_ant = jogador.posx;
                jogador.posy_ant = jogador.posy;
                
                // VERIFICA E GUARDA A POSIÇÃO QUE O USUARIO QUER ANDAR
                if (jogador.cima && can_move(mapa, jogador.posx, jogador.posy, CIMA))            jogador.dirAtual = 'C';
                else if (jogador.baixo && can_move(mapa, jogador.posx, jogador.posy, BAIXO))     jogador.dirAtual = 'B';
                else if (jogador.esq && can_move(mapa, jogador.posx, jogador.posy, ESQUERDA))    jogador.dirAtual = 'E';
                else if (jogador.dir && can_move(mapa, jogador.posx, jogador.posy, DIREITA))     jogador.dirAtual = 'D';

                // EFETUA O MOVIMENTO COM BASE NA DIREÇÃO SALVA
                if (jogador.dirAtual == 'C' && can_move(mapa, jogador.posx, jogador.posy, CIMA))         move(jogador.posx, jogador.posy, CIMA);
                else if (jogador.dirAtual == 'B' && can_move(mapa, jogador.posx, jogador.posy, BAIXO))   move(jogador.posx, jogador.posy, BAIXO);
                else if (jogador.dirAtual == 'E' && can_move(mapa, jogador.posx, jogador.posy, ESQUERDA)) move(jogador.posx, jogador.posy, ESQUERDA);
                else if (jogador.dirAtual == 'D' && can_move(mapa, jogador.posx, jogador.posy, DIREITA))  move(jogador.posx, jogador.posy, DIREITA);
                
                // ANIMACAO
                if(jogador.esq) jogador.olhaesquerda = true;
                if(jogador.dir) jogador.olhaesquerda = false;
                
                // ALTERNA ENTRE ANDAR E PARAR PARA DAR A SENSAÇÃO DE ESTAR SE MOVENDO
                if(jogador.cima || jogador.baixo || jogador.esq || jogador.dir){
                    jogador.framepasso = !jogador.framepasso; 
                    
                    if(jogador.olhaesquerda){
                        if(jogador.framepasso) spritemadeline.setTexture(madesq); 
                        else spritemadeline.setTexture(madstopesq);
                    }else{
                        if(jogador.framepasso) spritemadeline.setTexture(maddir);
                        else spritemadeline.setTexture(madstopdir);  
                    }
                }else{
                    if(jogador.olhaesquerda) spritemadeline.setTexture(madstopesq);
                    else spritemadeline.setTexture(madstopdir);
                }
                
                // PONTUACAO
                if(mapa[jogador.posy][jogador.posx] == '0'){ 
                    mapa[jogador.posy][jogador.posx] = '2';
                    somMorango.play();
                    pontuacao++;
                }else if ((jogador.posy == 12 && jogador.posx == 13) || (jogador.posy == 12 && jogador.posx == 14) || (jogador.posy == 13 && jogador.posx == 13) || (jogador.posy == 13 && jogador.posx == 14) && morangofinalspawnado) {
					
						mapa[12][13] = '2';
						ganhoujogo = true;
						musicaansiosa.stop();
						musicavitoria.play();
					
				}
            }
        }

        // LÓGICA FANTASMAS ( Eles andam um pouco mais devagar que a madeline, altera  dificuldade do jogo)
        if (saidafantasmas.getElapsedTime() > sf::seconds(0.20) && entrounojogo && fadeinicio == 0) {
            saidafantasmas.restart();
            
            if(!ganhoujogo && !perdeujogo){
                // Relogio para simular, semelhante ao pacman original, as ondas de caça dos fantasmas (7 segundos cacando, 5 vagando)
                if(modoCACANDO && relogiocaca.getElapsedTime() > sf::seconds(7.0)){
                    modoCACANDO = false;
                    relogiocaca.restart();    
                }else if(!modoCACANDO && relogiocaca.getElapsedTime () > sf::seconds(5.0)){
                    modoCACANDO = true;
                    relogiocaca.restart();
                }
                
                // GUARDA AS POSICOES ANTERIORES DOS FANTASMAS
                for(int i = 0; i < 4; i++){
                    fantasmas[i].posx_ant = fantasmas[i].posx;
                    fantasmas[i].posy_ant = fantasmas[i].posy;
                }   

                // LOGICA DE MOVIMENTO DOS FANTASMAS
                for(int i = 0; i < 4; i++){ // FORÇADAMENTE SAEM DA CAIXA
                    if (fantasmas[i].estado == SAINDO_DA_CASA){
                        if (fantasmas[i].atrasosaida > 0) {
                            fantasmas[i].atrasosaida--; 
                        } 
                        else {
                            if (fantasmas[i].posy > 10) {
                                move(fantasmas[i].posx, fantasmas[i].posy, CIMA);
                            }
                            else { // AO SAIR DA CASA, DOIS VIRAM PERSEGUIDORES
                                if(i == 0 || i == 2) fantasmas[i].estado = CACANDO;
                                else fantasmas[i].estado = VAGANDO;
                            }
                        }   
                    }
                    else if (fantasmas[i].estado == VAGANDO){
                        vagando_direcao(mapa, fantasmas[i].posx, fantasmas[i].posy, fantasmas[i].direcaof);
                        move(fantasmas[i].posx, fantasmas[i].posy, fantasmas[i].direcaof);
                    }
                    else if(fantasmas[i].estado == CACANDO){
                        if(modoCACANDO){
							if(i == 1){ // O FANTASMA 1 É MAIS "BURRO"
								int chanceErro  = rand() % 100; // 50 % DE CHANCE DE ERRAR O CAMINHO AO CAÇAR;
								if(chanceErro < 50) vagando_direcao(mapa, fantasmas[i].posx, fantasmas[i].posy, fantasmas[i].direcaof);
								else cacando_direcao(mapa, fantasmas[i].posx, fantasmas[i].posy, fantasmas[i].direcaof, jogador.posx, jogador.posy);
							}
							else cacando_direcao(mapa, fantasmas[i].posx, fantasmas[i].posy, fantasmas[i].direcaof, jogador.posx, jogador.posy);
						}
                        else vagando_direcao(mapa, fantasmas[i].posx, fantasmas[i].posy, fantasmas[i].direcaof);
                        move(fantasmas[i].posx, fantasmas[i].posy, fantasmas[i].direcaof);   
                    }
                }
            }
        }


        // COLISÃO
        if(!ganhoujogo && !perdeujogo){
            for (int i = 0; i < 4; i++) {
                // VERIFICAR SE ELES ESTÃO NA MESMA POSICAO
                bool mesma_posicao = (jogador.posx == fantasmas[i].posx && jogador.posy == fantasmas[i].posy);
                
                // VERIFICAR SE ELES SE ATRAVESSARAM
                bool trocaram_de_lugar = (jogador.posx == fantasmas[i].posx_ant && jogador.posy == fantasmas[i].posy_ant && jogador.posx_ant == fantasmas[i].posx && jogador.posy_ant == fantasmas[i].posy);

                if (mesma_posicao || trocaram_de_lugar) {
                    perdeujogo = true;
                    musicajogo.stop();
                    musicaansiosa.stop();
                    musicaperdeu.play();
                }
            }
        }
    
        // RENDERIZAÇÃO
        window.clear(sf::Color::Black);
        
        window.draw(spritemoldura); // TELA DE FUNDO
        
        // Fazendo a continuação da parede para o placar
        spriteparede.setColor(sf::Color(150, 150, 150));
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < 28; j++) {
                spriteparede.setPosition({j * TAMANHO_BLOCO + OFFSET_X, i * TAMANHO_BLOCO + OFFSET_Y});
                window.draw(spriteparede);
            }
        }
        
        // DESENHA O FUNDO DO JOGO, EMBAIXO DO PLACAR
        spritefundo.setPosition({0.f + OFFSET_X, ALTURA_BARRA + OFFSET_Y});
        window.draw(spritefundo);
        
        // Desenhar paredes e morangos
        spriteparede.setColor(sf::Color::White);
        for(int i = 0; i < 26; i++) { // linha
            for(int j = 0; j < 28; j++) {
                if(mapa[i][j] == '1') {
                     spriteparede.setPosition({j * TAMANHO_BLOCO + OFFSET_X, i * TAMANHO_BLOCO + ALTURA_BARRA + OFFSET_Y});
                     window.draw(spriteparede);
                }
				else if(mapa[i][j] == '0'){
					spritemorango.setPosition({(j * TAMANHO_BLOCO) + 3.0f + OFFSET_X, (i * TAMANHO_BLOCO) + 3.0f + ALTURA_BARRA + OFFSET_Y});
					window.draw(spritemorango);

				}else if (mapa[i][j] == '3') {
					spritemorangao.setPosition({(j * TAMANHO_BLOCO) + OFFSET_X, (i * TAMANHO_BLOCO) + ALTURA_BARRA + OFFSET_Y});
					window.draw(spritemorangao);
				}
			}
        }
        
         
        // DESENHA A MADELINE
        spritemadeline.setPosition({jogador.posx * TAMANHO_BLOCO + OFFSET_X, jogador.posy * TAMANHO_BLOCO + ALTURA_BARRA + OFFSET_Y});
        window.draw(spritemadeline);
        
        // DESENHA OS FANTASMAS 
        for (int i = 0; i < 4; i++) {
            spritesFantasmas[i].setPosition({fantasmas[i].posx * TAMANHO_BLOCO + OFFSET_X, fantasmas[i].posy * TAMANHO_BLOCO + ALTURA_BARRA + OFFSET_Y});
            window.draw(spritesFantasmas[i]);
        }
        
        // PLACAR TEXTO
        textopontuacao.setPosition({15.f + OFFSET_X, 10.f + OFFSET_Y});
        textopontuacao.setString("PONTUACAO: " + std::to_string(pontuacao));
        window.draw(textopontuacao);
        
        // TELA DE VITORIA
        if(ganhoujogo){
            spritevitoria.setColor(sf::Color(255, 255, 255, fadevitoria));
            spritevitoria.setPosition({0.f, 0.f});
            window.draw(spritevitoria);
        }
        
        // TELA DE DERROTA
        if(perdeujogo){
            spritederrota.setColor(sf::Color(255, 255, 255, fadevitoria));
            spritederrota.setPosition({0.f, 0.f});
            window.draw(spritederrota);
        }
        
        // TELA DE INICIO 
        if(!entrounojogo){
            spriteinicio.setPosition({0.f, 0.f});
            window.draw(spriteinicio);
        }
        if(entrounojogo && fadeinicio > 0){
            spriteinicio.setColor(sf::Color(255, 255, 255, fadeinicio));
            window.draw(spriteinicio);
        }
         
        window.display();
        
    } // FIM WHILE

    return 0;
}

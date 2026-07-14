#include "movimentacao.cpp"

bool can_move(char mapa[27][29], int x, int y, DIRECAO dir);
DIRECAO obter_oposta(DIRECAO dir);
void vagando_direcao(char mapa[27][29], int x, int y, DIRECAO &diratual);
void cacando_direcao(char mapa[27][29], int x, int y, DIRECAO &diratual, int xalvo, int yalvo);

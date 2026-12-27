#include <iostream>
#include <ostream>

#include "bitboard.h"
#include "types.h"
#include "position.h"
#include "attacks.h"
#include "movegen.h"

#define START_MOVE = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
#define KIWIPETE = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1"

void check(const Position& pos, Square sq, Color by, bool expected, const char* name)
{
    const bool result = isSquareAttacked(pos, sq, by);
    std::cout << (result == expected ? "OK   " : "BLAD ") << name
              << " -> " << result << " (oczekiwane " << expected << ")" << std::endl;
}

int main() {

    initAttacks();

    Position pos;

    pos.loadFen("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    check(pos, F3, WHITE, true,  "start: biale atakuja F3");
    check(pos, F3, BLACK, false, "start: czarne atakuja F3");
    check(pos, D3, WHITE, true,  "start: biale atakuja D3 (tylko piony)");
    check(pos, E4, WHITE, false, "start: biale atakuja E4");
    check(pos, F6, BLACK, true,  "start: czarne atakuja F6");
    check(pos, D6, BLACK, true,  "start: czarne atakuja D6 (tylko piony)");

    pos.loadFen("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1");
    check(pos, A6, WHITE, true,  "kiwipete: biale atakuja A6 (goniec E2)");
    check(pos, F6, WHITE, true,  "kiwipete: biale atakuja F6 (hetman F3)");
    check(pos, A2, BLACK, false, "kiwipete: czarne atakuja A2");
    check(pos, D1, WHITE, true,  "kiwipete: biale atakuja D1 (krol, wieza)");

    return 0;
}
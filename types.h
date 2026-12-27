#pragma once
#include <bit>
#include <cstdint>

using Bitboard = uint64_t;
using Move = uint16_t;

enum Color {WHITE, BLACK, BOTH};
enum PieceType {PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING};
enum Castling {SHORT_WHITE = 1, LONG_WHITE = 2, SHORT_BLACK = 4, LONG_BLACK = 8};

enum MoveFlags
    {
    MOVE = 0, TWO_SQUARE_ADVANCE = 1,
    CASTLE_SHORT = 2, CASTLE_LONG = 3,
    CAPTURE = 4, EN_PASSANT = 5,
    PROMOTION_KNIGHT = 8, PROMOTION_BISHOP = 9, PROMOTION_ROOK = 10, PROMOTION_QUEEN = 11,
    PROMOTION_KNIGHT_CAPTURE = 12, PROMOTION_BISHOP_CAPTURE = 13, PROMOTION_ROOK_CAPTURE = 14, PROMOTION_QUEEN_CAPTURE = 15
    };

constexpr Bitboard RANK_1 = 0xFFULL;
constexpr Bitboard RANK_2 = RANK_1 << 8;
constexpr Bitboard RANK_3 = RANK_1 << 16;
constexpr Bitboard RANK_4 = RANK_1 << 24;
constexpr Bitboard RANK_5 = RANK_1 << 32;
constexpr Bitboard RANK_6 = RANK_1 << 40;
constexpr Bitboard RANK_7 = RANK_1 << 48;
constexpr Bitboard RANK_8 = RANK_1 << 56;

constexpr Bitboard FILE_A = 0x0101010101010101ULL;
constexpr Bitboard FILE_B = FILE_A << 1;
constexpr Bitboard FILE_C = FILE_A << 2;
constexpr Bitboard FILE_D = FILE_A << 3;
constexpr Bitboard FILE_E = FILE_A << 4;
constexpr Bitboard FILE_F = FILE_A << 5;
constexpr Bitboard FILE_G = FILE_A << 6;
constexpr Bitboard FILE_H = FILE_A << 7;

constexpr Bitboard NOT_A_FILE = ~FILE_A;
constexpr Bitboard NOT_H_FILE = ~FILE_H;
constexpr Bitboard NOT_AB_FILE = ~(FILE_A | FILE_B);
constexpr Bitboard NOT_GH_FILE = ~(FILE_G | FILE_H);

constexpr Move SQUARE_MASK = 0x3F;

constexpr int ROOK_DIRECTIONS[4][2] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };
constexpr int BISHOP_DIRECTIONS[4][2] = {{1, 1}, {1, -1}, {-1, 1}, {-1, -1} };

static_assert(RANK_8 == 0xFF00000000000000ULL);
static_assert(FILE_H == 0x8080808080808080ULL, "FILE_H jest niepoprawnie zdefiniowanie");

enum Square
{   A1, B1, C1, D1, E1, F1, G1, H1,
    A2, B2, C2, D2, E2, F2, G2, H2,
    A3, B3, C3, D3, E3, F3, G3, H3,
    A4, B4, C4, D4, E4, F4, G4, H4,
    A5, B5, C5, D5, E5, F5, G5, H5,
    A6, B6, C6, D6, E6, F6, G6, H6,
    A7, B7, C7, D7, E7, F7, G7, H7,
    A8, B8, C8, D8, E8, F8, G8, H8,
    NO_SQUARE
};

constexpr Bitboard short_castle_white = (1ULL << F1) | (1ULL << G1);
constexpr Bitboard long_castle_white = (1ULL << B1) | (1ULL << C1) | (1ULL << D1);
constexpr Bitboard short_castle_black = (1ULL << F8) | (1ULL << G8);
constexpr Bitboard long_castle_black = (1ULL << B8) | (1ULL << C8) | (1ULL << D8);

[[nodiscard]] constexpr int rankOf(Square sq) noexcept { return sq / 8; }

[[nodiscard]] constexpr int fileOf(Square sq) noexcept { return sq % 8; }

[[nodiscard]] constexpr Square makeSquare(int file, int rank) noexcept { return Square(rank * 8 + file); }

constexpr void setBit(Bitboard& bb, Square sq) noexcept { bb |= 1ULL << sq; }

[[nodiscard]] constexpr bool getBit(Bitboard bb, Square sq) noexcept { return bb & (1ULL << sq); }

constexpr void popBit(Bitboard& bb, Square sq) noexcept { bb &= ~(1ULL << sq); }

[[nodiscard]] constexpr int popCount(Bitboard bb) noexcept { return std::popcount(bb); }

[[nodiscard]] constexpr Square lsb(Bitboard bb) noexcept { return Square(std::countr_zero(bb)); }

constexpr Square popLsb(Bitboard& bb)
{
    const Square sq = lsb(bb);
    bb &= bb - 1;
    return sq;
}

[[nodiscard]] constexpr Move makeMove(Square start, Square destination, MoveFlags type) noexcept { return static_cast<Move>(start | (destination << 6) | (type << 12)); }

[[nodiscard]] constexpr Square getFrom(Move mv) noexcept { return static_cast<Square>(mv & SQUARE_MASK); }
[[nodiscard]] constexpr Square getTo(Move mv) noexcept { return static_cast<Square>((mv >> 6) & SQUARE_MASK); }
[[nodiscard]] constexpr MoveFlags getFlag(Move mv) noexcept { return static_cast<MoveFlags>((mv >> 12) & SQUARE_MASK); }





